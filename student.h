#ifndef STUDENT_H
#define STUDENT_H

#define INITIAL_CAPACITY 2
#define NAME_LEN 100
#define EMAIL_LEN 100
#define MAX_GPA 4.0

typedef struct {
    int id;
    char name[NAME_LEN];
    int age;
    char email[EMAIL_LEN];
    double gpa;
} Student;

typedef struct {
    Student *records;
    int count;
    int capacity;
} StudentList;

void initialize(StudentList *list);
void releaseMemory(StudentList *list);
int  growIfFull(StudentList *list);
int  findStudent(const StudentList *list, int id);
void addStudent(StudentList *list);
void displayStudents(const StudentList *list);
void searchStudent(const StudentList *list);
void updateStudent(StudentList *list);
void deleteStudent(StudentList *list);

void readString(const char *message, char *buffer, int size);
int  readInteger(const char *message);
double readDouble(const char *message, double min, double max);

#endif
