#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"

void initialize(StudentList *list) {
    list->records = malloc(INITIAL_CAPACITY * sizeof(Student));
    if (list->records == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    list->count = 0;
    list->capacity = INITIAL_CAPACITY;
}

void releaseMemory(StudentList *list) {
    free(list->records);
    list->records = NULL;
    list->count = 0;
    list->capacity = 0;
}

/* Doubles the array with realloc() when full. Returns 1 on success. */
int growIfFull(StudentList *list) {
    if (list->count < list->capacity) return 1;
    int newCapacity = list->capacity * 2;
    Student *temp = realloc(list->records, newCapacity * sizeof(Student));
    if (temp == NULL) {
        printf("Memory allocation failed!\n");
        return 0;
    }
    list->records = temp;
    list->capacity = newCapacity;
    return 1;
}

void readString(const char *message, char *buffer, int size) {
    printf("%s", message);
    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    if (strchr(buffer, '\n') == NULL) {      /* discard overflow */
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
    }
    buffer[strcspn(buffer, "\n")] = '\0';
}

int readInteger(const char *message) {
    char buffer[100];
    char *end;
    long value;
    while (1) {
        readString(message, buffer, sizeof(buffer));
        value = strtol(buffer, &end, 10);
        while (*end == ' ' || *end == '\t') end++;
        if (end != buffer && *end == '\0' && value >= 0 && value <= 2147483647L)
            return (int)value;
        printf("Invalid number! Try again.\n");
    }
}

double readDouble(const char *message, double min, double max) {
    char buffer[100];
    char *end;
    double value;
    while (1) {
        readString(message, buffer, sizeof(buffer));
        value = strtod(buffer, &end);
        while (*end == ' ' || *end == '\t') end++;
        if (end != buffer && *end == '\0' && value >= min && value <= max)
            return value;
        printf("Invalid value! Enter a number from %.1f to %.1f.\n", min, max);
    }
}

int findStudent(const StudentList *list, int id) {
    for (int i = 0; i < list->count; i++)
        if (list->records[i].id == id) return i;
    return -1;
}

static int validEmail(const char *email) {
    const char *at = strchr(email, '@');
    return at != NULL && at != email && strchr(at, '.') != NULL;
}

void addStudent(StudentList *list) {
    Student s;
    printf("\n========== ADD NEW STUDENT ==========\n");
    s.id = readInteger("Student ID: ");
    if (s.id <= 0) {
        printf("ID must be greater than 0!\n");
        return;
    }
    if (findStudent(list, s.id) != -1) {
        printf("Student ID already exists!\n");
        return;
    }
    readString("Name: ", s.name, NAME_LEN);
    if (strlen(s.name) == 0) {
        printf("Name cannot be empty!\n");
        return;
    }
    s.age = readInteger("Age: ");
    if (s.age < 1 || s.age > 120) {
        printf("Invalid age!\n");
        return;
    }
    readString("Email: ", s.email, EMAIL_LEN);
    if (!validEmail(s.email)) {
        printf("Invalid email address!\n");
        return;
    }
    s.gpa = readDouble("GPA (0.0 - 4.0): ", 0.0, MAX_GPA);

    if (!growIfFull(list)) return;
    list->records[list->count++] = s;
    printf("\nStudent added successfully!\n");
}

static void printStudent(const Student *s) {
    printf("Student ID: %d\n", s->id);
    printf("Name: %s\n", s->name);
    printf("Age: %d\n", s->age);
    printf("Email: %s\n", s->email);
    printf("GPA: %.2f\n", s->gpa);
}

void displayStudents(const StudentList *list) {
    printf("\n========== ALL STUDENTS ==========\n");
    if (list->count == 0) {
        printf("No students available.\n");
        return;
    }
    for (int i = 0; i < list->count; i++) {
        printf("\n");
        printStudent(&list->records[i]);
        printf("-----------------------------------\n");
    }
}

void searchStudent(const StudentList *list) {
    int id = readInteger("\nEnter Student ID: ");
    int index = findStudent(list, id);
    if (index == -1) {
        printf("Student not found!\n");
        return;
    }
    printf("\n========== STUDENT FOUND ==========\n");
    printStudent(&list->records[index]);
}

void updateStudent(StudentList *list) {
    int id = readInteger("\nEnter Student ID: ");
    int index = findStudent(list, id);
    if (index == -1) {
        printf("Student not found!\n");
        return;
    }
    Student *s = &list->records[index];
    Student temp = *s;                       /* edit a copy, commit if valid */

    printf("\nEnter new information:\n");
    readString("Name: ", temp.name, NAME_LEN);
    if (strlen(temp.name) == 0) {
        printf("Name cannot be empty! Update cancelled.\n");
        return;
    }
    temp.age = readInteger("Age: ");
    if (temp.age < 1 || temp.age > 120) {
        printf("Invalid age! Update cancelled.\n");
        return;
    }
    readString("Email: ", temp.email, EMAIL_LEN);
    if (!validEmail(temp.email)) {
        printf("Invalid email! Update cancelled.\n");
        return;
    }
    temp.gpa = readDouble("GPA (0.0 - 4.0): ", 0.0, MAX_GPA);

    *s = temp;
    printf("Student updated successfully!\n");
}

void deleteStudent(StudentList *list) {
    int id = readInteger("\nEnter Student ID: ");
    int index = findStudent(list, id);
    if (index == -1) {
        printf("Student not found!\n");
        return;
    }
    for (int i = index; i < list->count - 1; i++)
        list->records[i] = list->records[i + 1];
    list->count--;
    printf("Student deleted successfully!\n");
}
