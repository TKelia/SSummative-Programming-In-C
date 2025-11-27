#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LEN 50
#define COURSE_LEN 50
#define MAX_SUBJECTS 10
#define DATA_FILE "students.dat"

typedef struct {
    int id;
    char name[NAME_LEN];
    int age;
    char course[COURSE_LEN];
    int subjectCount;
    float grades[MAX_SUBJECTS];
    float gpa;
} Student;

static Student *students = NULL;
static size_t studentCount = 0;

void compute_gpa(Student *s) {
    if (s->subjectCount <= 0) {
        s->gpa = 0.0f;
        return;
    }
    float sum = 0.0f;
    for (int i = 0; i < s->subjectCount; ++i) sum += s->grades[i];
    s->gpa = sum / s->subjectCount;
}

void save_to_file() {
    FILE *f = fopen(DATA_FILE, "wb");
    if (!f) {
        printf("Error opening file for writing.\n");
        return;
    }
    fwrite(&studentCount, sizeof(size_t), 1, f);
    fwrite(students, sizeof(Student), studentCount, f);
    fclose(f);
}

void load_from_file() {
    FILE *f = fopen(DATA_FILE, "rb");
    if (!f) return;
    fread(&studentCount, sizeof(size_t), 1, f);
    students = (Student *)malloc(studentCount * sizeof(Student));
    if (!students) {
        printf("Memory allocation failed.\n");
        studentCount = 0;
        fclose(f);
        return;
    }
    fread(students, sizeof(Student), studentCount, f);
    fclose(f);
}

int find_student_index_by_id(int id) {
    for (size_t i = 0; i < studentCount; ++i) {
        if (students[i].id == id) return (int)i;
    }
    return -1;
}

void add_student() {
    Student s;
    printf("Enter ID: ");
    if (scanf("%d", &s.id) != 1) { printf("Invalid ID.\n"); return; }
    if (find_student_index_by_id(s.id) != -1) {
        printf("ID already exists.\n");
        return;
    }
    printf("Enter name: ");
    getchar();
    fgets(s.name, NAME_LEN, stdin);
    s.name[strcspn(s.name, "\n")] = '\0';
    printf("Enter age: ");
    if (scanf("%d", &s.age) != 1 || s.age <= 0) { printf("Invalid age.\n"); return; }
    printf("Enter course: ");
    getchar();
    fgets(s.course, COURSE_LEN, stdin);
    s.course[strcspn(s.course, "\n")] = '\0';
    printf("Enter number of subjects (1-%d): ", MAX_SUBJECTS);
    if (scanf("%d", &s.subjectCount) != 1 || s.subjectCount <= 0 || s.subjectCount > MAX_SUBJECTS) {
        printf("Invalid subject count.\n");
        return;
    }
    for (int i = 0; i < s.subjectCount; ++i) {
        printf("Grade for subject %d: ", i + 1);
        if (scanf("%f", &s.grades[i]) != 1 || s.grades[i] < 0 || s.grades[i] > 100) {
            printf("Invalid grade.\n");
            return;
        }
    }
    compute_gpa(&s);
    Student *tmp = realloc(students, (studentCount + 1) * sizeof(Student));
    if (!tmp) {
        printf("Memory allocation failed.\n");
        return;
    }
    students = tmp;
    students[studentCount++] = s;
    save_to_file();
}

void display_students() {
    if (studentCount == 0) {
        printf("No students.\n");
        return;
    }
    for (size_t i = 0; i < studentCount; ++i) {
        Student *s = &students[i];
        printf("ID:%d Name:%s Age:%d Course:%s GPA:%.2f\n", s->id, s->name, s->age, s->course, s->gpa);
    }
}

void update_student() {
    int id;
    printf("Enter ID of student to update: ");
    if (scanf("%d", &id) != 1) { printf("Invalid ID.\n"); return; }
    int idx = find_student_index_by_id(id);
    if (idx == -1) {
        printf("Student not found.\n");
        return;
    }
    Student *s = &students[idx];
    printf("Updating %s (ID %d). Enter new age: ", s->name, s->id);
    if (scanf("%d", &s->age) != 1 || s->age <= 0) { printf("Invalid age.\n"); return; }
    printf("Enter number of subjects (1-%d): ", MAX_SUBJECTS);
    if (scanf("%d", &s->subjectCount) != 1 || s->subjectCount <= 0 || s->subjectCount > MAX_SUBJECTS) {
        printf("Invalid subject count.\n");
        return;
    }
    for (int i = 0; i < s->subjectCount; ++i) {
        printf("Grade for subject %d: ", i + 1);
        if (scanf("%f", &s->grades[i]) != 1 || s->grades[i] < 0 || s->grades[i] > 100) {
            printf("Invalid grade.\n");
            return;
        }
    }
    compute_gpa(s);
    save_to_file();
}

void delete_student() {
    int id;
    printf("Enter ID of student to delete: ");
    if (scanf("%d", &id) != 1) { printf("Invalid ID.\n"); return; }
    int idx = find_student_index_by_id(id);
    if (idx == -1) {
        printf("Student not found.\n");
        return;
    }
    for (size_t i = idx; i < studentCount - 1; ++i) {
        students[i] = students[i + 1];
    }
    studentCount--;
    if (studentCount == 0) {
        free(students);
        students = NULL;
    } else {
        Student *tmp = realloc(students, studentCount * sizeof(Student));
        if (tmp) students = tmp;
    }
    save_to_file();
}

int compare_by_gpa(const void *a, const void *b) {
    float g1 = ((Student *)a)->gpa;
    float g2 = ((Student *)b)->gpa;
    if (g1 < g2) return 1;
    if (g1 > g2) return -1;
    return 0;
}

void sort_by_gpa() {
    if (studentCount == 0) return;
    qsort(students, studentCount, sizeof(Student), compare_by_gpa);
}

void class_statistics() {
    if (studentCount == 0) {
        printf("No students.\n");
        return;
    }
    float sum = 0, min = students[0].gpa, max = students[0].gpa;
    for (size_t i = 0; i < studentCount; ++i) {
        sum += students[i].gpa;
        if (students[i].gpa < min) min = students[i].gpa;
        if (students[i].gpa > max) max = students[i].gpa;
    }
    float avg = sum / studentCount;
    printf("Class average GPA: %.2f, min: %.2f, max: %.2f\n", avg, min, max);
}

void top_n_students() {
    int n;
    printf("Enter N: ");
    if (scanf("%d", &n) != 1 || n <= 0) { printf("Invalid N.\n"); return; }
    sort_by_gpa();
    if (n > (int)studentCount) n = (int)studentCount;
    for (int i = 0; i < n; ++i) {
        Student *s = &students[i];
        printf("Rank %d -> ID:%d Name:%s GPA:%.2f\n", i + 1, s->id, s->name, s->gpa);
    }
}

void menu() {
    printf("\nStudent Management System\n");
    printf("1. Add student\n");
    printf("2. Display students\n");
    printf("3. Update student\n");
    printf("4. Delete student\n");
    printf("5. Class statistics\n");
    printf("6. Top N students\n");
    printf("0. Exit\n");
}

int main() {
    load_from_file();
    int choice;
    while (1) {
        menu();
        if (scanf("%d", &choice) != 1) break;
        switch (choice) {
            case 1: add_student(); break;
            case 2: display_students(); break;
            case 3: update_student(); break;
            case 4: delete_student(); break;
            case 5: class_statistics(); break;
            case 6: top_n_students(); break;
            case 0: save_to_file(); free(students); return 0;
            default: printf("Invalid option.\n");
        }
    }
    free(students);
    return 0;
}
