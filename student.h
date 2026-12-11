#ifndef STUDENT_H
#define STUDENT_H

/* One student record */
typedef struct {
    int roll;
    char name[50];
    float marks;
} Student;

/* Function declarations (defined in student.c) */
void addStudent(void);       /* add a new student to the file   */
void displayStudents(void);  /* show all students               */
void searchStudent(void);    /* find a student by roll number   */
void updateStudent(void);    /* change marks of a student       */
void deleteStudent(void);    /* remove a student record         */

#endif
