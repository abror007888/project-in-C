#include <stdio.h>
#include "file.h"

void saveStudents(const StudentList *list)
{
    FILE *file = fopen(DATA_FILE, "wb");

    if (file == NULL)
    {
        printf("Error: Unable to open file for saving.\n");
        return;
    }

    size_t recordsWritten = fwrite(
        list->records,
        sizeof(Student),
        list->count,
        file
    );

    fclose(file);

    if (recordsWritten == (size_t)list->count)
    {
        printf("Student records saved successfully!\n");
    }
    else
    {
        printf("Error: Failed to save all student records.\n");
    }
}

void loadStudents(StudentList *list)
{
    FILE *file = fopen(DATA_FILE, "rb");

    if (file == NULL)
    {
        printf("No previous student records found.\n");
        return;
    }

    Student student;

    while (fread(&student, sizeof(Student), 1, file) == 1)
    {
        if (!growIfFull(list))
        {
            printf("Error: Unable to allocate memory.\n");
            break;
        }

        list->records[list->count] = student;
        list->count++;
    }

    fclose(file);

    printf("%d student(s) loaded successfully.\n", list->count);
}
