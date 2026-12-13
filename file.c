#include <stdio.h>
#include "file.h"

void saveStudents(const StudentList *list) {
    FILE *file = fopen(DATA_FILE, "wb");
    if (file == NULL) {
        printf("Unable to open file!\n");
        return;
    }
    size_t written = fwrite(list->records, sizeof(Student), list->count, file);
    fclose(file);
    if (written == (size_t)list->count)
        printf("Records saved successfully!\n");
    else
        printf("Error saving records!\n");
}

void loadStudents(StudentList *list) {
    FILE *file = fopen(DATA_FILE, "rb");
    if (file == NULL) {
        printf("No previous records found.\n");
        return;
    }
    Student temp;
    while (fread(&temp, sizeof(Student), 1, file) == 1) {
        if (!growIfFull(list)) break;
        list->records[list->count++] = temp;
    }
    fclose(file);
    printf("%d student(s) loaded successfully.\n", list->count);
}
