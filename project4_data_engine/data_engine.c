#include <stdio.h>
#include <stdlib.h>

#define DATA_FILE "data_input.txt"
#define OUTPUT_FILE "data_output.txt"

typedef struct {
    int *values;
    size_t size;
} Dataset;

typedef void (*Operation)(Dataset *);

void load_dataset_from_stdin(Dataset *d) {
    size_t n;
    printf("Enter number of elements: ");
    if (scanf("%zu", &n) != 1 || n == 0) {
        printf("Invalid size.\n");
        return;
    }
    d->values = (int *)realloc(d->values, n * sizeof(int));
    if (!d->values) {
        printf("Memory allocation failed.\n");
        d->size = 0;
        return;
    }
    d->size = n;
    for (size_t i = 0; i < n; ++i) {
        printf("Value %zu: ", i + 1);
        if (scanf("%d", &d->values[i]) != 1) {
            printf("Invalid input.\n");
            d->size = 0;
            return;
        }
    }
}

void print_dataset(const Dataset *d) {
    if (d->size == 0) {
        printf("Dataset is empty.\n");
        return;
    }
    for (size_t i = 0; i < d->size; ++i) printf("%d ", d->values[i]);
    printf("\n");
}

void op_sum(Dataset *d) {
    long sum = 0;
    for (size_t i = 0; i < d->size; ++i) sum += d->values[i];
    printf("Sum: %ld\n", sum);
}

void op_average(Dataset *d) {
    if (d->size == 0) { printf("Empty dataset.\n"); return; }
    long sum = 0;
    for (size_t i = 0; i < d->size; ++i) sum += d->values[i];
    printf("Average: %.2f\n", (double)sum / d->size);
}

void op_max(Dataset *d) {
    if (d->size == 0) { printf("Empty dataset.\n"); return; }
    int max = d->values[0];
    for (size_t i = 1; i < d->size; ++i) if (d->values[i] > max) max = d->values[i];
    printf("Max: %d\n", max);
}

void op_min(Dataset *d) {
    if (d->size == 0) { printf("Empty dataset.\n"); return; }
    int min = d->values[0];
    for (size_t i = 1; i < d->size; ++i) if (d->values[i] < min) min = d->values[i];
    printf("Min: %d\n", min);
}

void op_sort_asc(Dataset *d) {
    for (size_t i = 0; i < d->size; ++i) {
        for (size_t j = i + 1; j < d->size; ++j) {
            if (d->values[j] < d->values[i]) {
                int tmp = d->values[i];
                d->values[i] = d->values[j];
                d->values[j] = tmp;
            }
        }
    }
    printf("Sorted ascending: ");
    print_dataset(d);
}

void op_sort_desc(Dataset *d) {
    for (size_t i = 0; i < d->size; ++i) {
        for (size_t j = i + 1; j < d->size; ++j) {
            if (d->values[j] > d->values[i]) {
                int tmp = d->values[i];
                d->values[i] = d->values[j];
                d->values[j] = tmp;
            }
        }
    }
    printf("Sorted descending: ");
    print_dataset(d);
}

void op_search(Dataset *d) {
    if (d->size == 0) { printf("Empty dataset.\n"); return; }
    int target;
    printf("Enter value to search: ");
    if (scanf("%d", &target) != 1) { printf("Invalid input.\n"); return; }
    for (size_t i = 0; i < d->size; ++i) {
        if (d->values[i] == target) {
            printf("Found at index %zu.\n", i);
            return;
        }
    }
    printf("Value not found.\n");
}

void load_from_file(Dataset *d) {
    FILE *f = fopen(DATA_FILE, "r");
    if (!f) {
        printf("Failed to open %s.\n", DATA_FILE);
        return;
    }
    size_t n;
    if (fscanf(f, "%zu", &n) != 1) {
        printf("Invalid file format.\n");
        fclose(f);
        return;
    }
    d->values = (int *)realloc(d->values, n * sizeof(int));
    if (!d->values) {
        printf("Memory allocation failed.\n");
        d->size = 0;
        fclose(f);
        return;
    }
    d->size = n;
    for (size_t i = 0; i < n; ++i) fscanf(f, "%d", &d->values[i]);
    fclose(f);
    printf("Loaded %zu values from %s.\n", n, DATA_FILE);
}

void save_to_file(Dataset *d) {
    FILE *f = fopen(OUTPUT_FILE, "w");
    if (!f) {
        printf("Failed to open %s for writing.\n", OUTPUT_FILE);
        return;
    }
    fprintf(f, "%zu\n", d->size);
    for (size_t i = 0; i < d->size; ++i) fprintf(f, "%d ", d->values[i]);
    fprintf(f, "\n");
    fclose(f);
    printf("Saved dataset to %s.\n", OUTPUT_FILE);
}

void menu() {
    printf("\nDynamic Math and Data Processing Engine\n");
    printf("1. Input dataset manually\n");
    printf("2. Load dataset from file (%s)\n", DATA_FILE);
    printf("3. Show dataset\n");
    printf("4. Sum\n");
    printf("5. Average\n");
    printf("6. Max\n");
    printf("7. Min\n");
    printf("8. Sort ascending\n");
    printf("9. Sort descending\n");
    printf("10. Search value\n");
    printf("11. Save dataset to file (%s)\n", OUTPUT_FILE);
    printf("0. Exit\n");
}

int main() {
    Dataset d = {NULL, 0};
    Operation ops[12];
    ops[4] = op_sum;
    ops[5] = op_average;
    ops[6] = op_max;
    ops[7] = op_min;
    ops[8] = op_sort_asc;
    ops[9] = op_sort_desc;
    ops[10] = op_search;

    int choice;
    while (1) {
        menu();
        if (scanf("%d", &choice) != 1) break;
        switch (choice) {
            case 1: load_dataset_from_stdin(&d); break;
            case 2: load_from_file(&d); break;
            case 3: print_dataset(&d); break;
            case 4: if (ops[4]) ops[4](&d); break;
            case 5: if (ops[5]) ops[5](&d); break;
            case 6: if (ops[6]) ops[6](&d); break;
            case 7: if (ops[7]) ops[7](&d); break;
            case 8: if (ops[8]) ops[8](&d); break;
            case 9: if (ops[9]) ops[9](&d); break;
            case 10: if (ops[10]) ops[10](&d); break;
            case 11: save_to_file(&d); break;
            case 0: free(d.values); return 0;
            default: printf("Invalid option.\n");
        }
    }
    free(d.values);
    return 0;
}
