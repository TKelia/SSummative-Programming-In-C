#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAX_LANES_PER_INTERSECTION 4
#define MAX_INTERSECTIONS 2
#define LOG_FILE "traffic_log.txt"

typedef enum {
    RED = 0,
    YELLOW = 1,
    GREEN = 2
} SignalState;

typedef struct {
    int id;
    int vehicleCount;
    int greenDuration;   // seconds
    int yellowDuration;  // seconds
    int redDuration;     // seconds
    SignalState state;
    time_t stateStartTime;
    long totalWaitTime; // accumulated wait time for vehicles
} Lane;

typedef struct {
    int id;
    int laneCount;
    Lane *lanes; // dynamically allocated array
} Intersection;

typedef struct {
    int intersectionCount;
    Intersection *intersections; // dynamically allocated array
} TrafficSystem;

static TrafficSystem systemState;

void log_message(const char *message) {
    FILE *f = fopen(LOG_FILE, "a");
    if (!f) {
        fprintf(stderr, "[ERROR] Failed to open log file.\n");
        return;
    }
    time_t now = time(NULL);
    char *t = ctime(&now);
    if (t) {
        t[strcspn(t, "\n")] = '\0';
    }
    fprintf(f, "[%s] %s\n", t ? t : "unknown-time", message);
    fclose(f);
}

void log_cycle_summary() {
    char buffer[256];
    for (int i = 0; i < systemState.intersectionCount; ++i) {
        Intersection *inter = &systemState.intersections[i];
        for (int j = 0; j < inter->laneCount; ++j) {
            Lane *lane = &inter->lanes[j];
            snprintf(buffer, sizeof(buffer),
                     "Intersection %d Lane %d: vehicles=%d totalWaitTime=%ld state=%d",
                     inter->id, lane->id, lane->vehicleCount, lane->totalWaitTime, lane->state);
            log_message(buffer);
        }
    }
}

void free_system() {
    if (systemState.intersections) {
        for (int i = 0; i < systemState.intersectionCount; ++i) {
            free(systemState.intersections[i].lanes);
        }
        free(systemState.intersections);
    }
    systemState.intersections = NULL;
    systemState.intersectionCount = 0;
}

int init_system(int intersectionCount, int lanesPerIntersection) {
    free_system();

    if (intersectionCount <= 0 || intersectionCount > MAX_INTERSECTIONS) {
        fprintf(stderr, "[ERROR] Invalid intersection count.\n");
        return 0;
    }
    if (lanesPerIntersection <= 0 || lanesPerIntersection > MAX_LANES_PER_INTERSECTION) {
        fprintf(stderr, "[ERROR] Invalid lane count per intersection.\n");
        return 0;
    }

    systemState.intersectionCount = intersectionCount;
    systemState.intersections = (Intersection *)malloc(sizeof(Intersection) * intersectionCount);
    if (!systemState.intersections) {
        fprintf(stderr, "[ERROR] Memory allocation failed for intersections.\n");
        return 0;
    }

    for (int i = 0; i < intersectionCount; ++i) {
        systemState.intersections[i].id = i + 1;
        systemState.intersections[i].laneCount = lanesPerIntersection;
        systemState.intersections[i].lanes = (Lane *)malloc(sizeof(Lane) * lanesPerIntersection);
        if (!systemState.intersections[i].lanes) {
            fprintf(stderr, "[ERROR] Memory allocation failed for lanes.\n");
            systemState.intersectionCount = i; // so free_system cleans only initialized ones
            free_system();
            return 0;
        }
        for (int j = 0; j < lanesPerIntersection; ++j) {
            Lane *lane = &systemState.intersections[i].lanes[j];
            lane->id = j + 1;
            lane->vehicleCount = rand() % 10; // initial simulated traffic
            lane->greenDuration = 5;
            lane->yellowDuration = 2;
            lane->redDuration = 5;
            lane->state = RED;
            lane->stateStartTime = time(NULL);
            lane->totalWaitTime = 0;
        }
    }
    log_message("Traffic system initialized");
    return 1;
}

void adjust_signal_timings() {
    // Dynamic adjustment based on vehicleCount
    for (int i = 0; i < systemState.intersectionCount; ++i) {
        Intersection *inter = &systemState.intersections[i];
        for (int j = 0; j < inter->laneCount; ++j) {
            Lane *lane = &inter->lanes[j];
            if (lane->vehicleCount > 15) {
                lane->greenDuration = 10;
            } else if (lane->vehicleCount > 8) {
                lane->greenDuration = 7;
            } else {
                lane->greenDuration = 4;
            }
        }
    }
}

void simulate_vehicle_detection() {
    // Simulate vehicles arriving/leaving
    for (int i = 0; i < systemState.intersectionCount; ++i) {
        Intersection *inter = &systemState.intersections[i];
        for (int j = 0; j < inter->laneCount; ++j) {
            Lane *lane = &inter->lanes[j];
            int change = (rand() % 3) - 1; // -1, 0, 1
            lane->vehicleCount += change;
            if (lane->vehicleCount < 0) lane->vehicleCount = 0;
        }
    }
}

void update_signal_states() {
    time_t now = time(NULL);
    for (int i = 0; i < systemState.intersectionCount; ++i) {
        Intersection *inter = &systemState.intersections[i];

        // Simple rule: only one lane green at a time per intersection
        int greenCount = 0;
        for (int j = 0; j < inter->laneCount; ++j) {
            if (inter->lanes[j].state == GREEN) greenCount++;
        }
        if (greenCount > 1) {
            log_message("[ERROR] Invalid state detected: multiple green lights in one intersection.");
        }

        for (int j = 0; j < inter->laneCount; ++j) {
            Lane *lane = &inter->lanes[j];
            int elapsed = (int)difftime(now, lane->stateStartTime);
            switch (lane->state) {
                case GREEN:
                    if (elapsed >= lane->greenDuration) {
                        lane->state = YELLOW;
                        lane->stateStartTime = now;
                    }
                    break;
                case YELLOW:
                    if (elapsed >= lane->yellowDuration) {
                        lane->state = RED;
                        lane->stateStartTime = now;
                    }
                    break;
                case RED:
                    if (elapsed >= lane->redDuration) {
                        // Find next lane to turn green (round-robin)
                        int next = (j + 1) % inter->laneCount;
                        inter->lanes[next].state = GREEN;
                        inter->lanes[next].stateStartTime = now;
                        lane->stateStartTime = now;
                    }
                    break;
                default:
                    break;
            }

            if (lane->state != GREEN && lane->vehicleCount > 0) {
                lane->totalWaitTime += elapsed;
            }
        }
    }
}

void display_status() {
    printf("\n==== Current Traffic Status ====\n");
    for (int i = 0; i < systemState.intersectionCount; ++i) {
        Intersection *inter = &systemState.intersections[i];
        printf("Intersection %d:\n", inter->id);
        for (int j = 0; j < inter->laneCount; ++j) {
            Lane *lane = &inter->lanes[j];
            const char *stateStr = lane->state == RED ? "RED" :
                                   (lane->state == YELLOW ? "YELLOW" : "GREEN");
            printf("  Lane %d: State=%s Vehicles=%d Green=%ds\n",
                   lane->id, stateStr, lane->vehicleCount, lane->greenDuration);
        }
    }
}

void manual_override() {
    int interId, laneId, stateChoice;
    printf("Enter intersection ID (1-%d): ", systemState.intersectionCount);
    if (scanf("%d", &interId) != 1) {
        printf("Invalid input.\n");
        return;
    }
    if (interId < 1 || interId > systemState.intersectionCount) {
        printf("Invalid intersection ID.\n");
        return;
    }
    Intersection *inter = &systemState.intersections[interId - 1];

    printf("Enter lane ID (1-%d): ", inter->laneCount);
    if (scanf("%d", &laneId) != 1) {
        printf("Invalid input.\n");
        return;
    }
    if (laneId < 1 || laneId > inter->laneCount) {
        printf("Invalid lane ID.\n");
        return;
    }

    printf("Choose state: 0=RED, 1=YELLOW, 2=GREEN: ");
    if (scanf("%d", &stateChoice) != 1 || stateChoice < 0 || stateChoice > 2) {
        printf("Invalid state choice.\n");
        return;
    }

    Lane *lane = &inter->lanes[laneId - 1];
    lane->state = (SignalState)stateChoice;
    lane->stateStartTime = time(NULL);

    log_message("Manual override performed on intersection/lane");
}

void show_menu() {
    printf("\n===== Smart Traffic Control System =====\n");
    printf("1. Display current signal states\n");
    printf("2. Show recent traffic statistics (from log file)\n");
    printf("3. Manual override of lights (emergency mode)\n");
    printf("4. Run one simulation cycle\n");
    printf("0. Exit\n");
    printf("Choose an option: ");
}

void show_recent_logs() {
    FILE *f = fopen(LOG_FILE, "r");
    if (!f) {
        printf("No log file found yet.\n");
        return;
    }
    printf("\n--- Recent Log Entries ---\n");
    char line[256];
    int count = 0;
    while (fgets(line, sizeof(line), f) && count < 20) {
        printf("%s", line);
        count++;
    }
    fclose(f);
}

void run_simulation_cycle() {
    simulate_vehicle_detection();
    adjust_signal_timings();
    update_signal_states();
    log_cycle_summary();
}

int main() {
    srand((unsigned int)time(NULL));

    if (!init_system(2, 2)) {
        fprintf(stderr, "Failed to initialize traffic system.\n");
        return 1;
    }

    int choice;
    while (1) {
        show_menu();
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }
        switch (choice) {
            case 1:
                display_status();
                break;
            case 2:
                show_recent_logs();
                break;
            case 3:
                manual_override();
                break;
            case 4:
                run_simulation_cycle();
                printf("Simulation cycle completed.\n");
                break;
            case 0:
                printf("Exiting system.\n");
                free_system();
                return 0;
            default:
                printf("Unknown option.\n");
        }
        sleep(1);
    }

    free_system();
    return 0;
}
