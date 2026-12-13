#include <stdio.h>
#include "student.h"
#include "file.h"

static void displayMenu(void) {
    printf("\n====================================\n");
    printf("     STUDENT RECORD MANAGEMENT\n");
    printf("====================================\n");
    printf("1. Add New Student\n");
    printf("2. Display All Students\n");
    printf("3. Search Student\n");
    printf("4. Update Student\n");
    printf("5. Delete Student\n");
    printf("6. Save Student Records\n");
    printf("7. Exit\n");
    printf("====================================\n");
}

int main(void) {
    StudentList list;
    int choice;

    initialize(&list);
    loadStudents(&list);

    do {
        displayMenu();
        choice = readInteger("Enter your choice: ");
        switch (choice) {
            case 1: addStudent(&list); break;
            case 2: displayStudents(&list); break;
            case 3: searchStudent(&list); break;
            case 4: updateStudent(&list); break;
            case 5: deleteStudent(&list); break;
            case 6: saveStudents(&list); break;
            case 7:
                saveStudents(&list);
                printf("\nThank you for using our system!\n");
                break;
            default: printf("Invalid choice! Try again.\n");
        }
    } while (choice != 7);

    releaseMemory(&list);
    return 0;
}
