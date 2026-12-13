#ifndef FILE_H
#define FILE_H

#include "student.h"

#define DATA_FILE "students.dat"

void saveStudents(const StudentList *list);
void loadStudents(StudentList *list);

#endif
