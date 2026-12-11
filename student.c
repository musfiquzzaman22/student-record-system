#include <stdio.h>
#include <string.h>
#include "student.h"

#define DATA_FILE "students.txt"
#define MAX_STUDENTS 100

/* Records are stored one per line like this:
   roll|name|marks
   Example: 101|Rahim Uddin|85.50
   The '|' separator lets names contain spaces. */

/* Read all records from the file into an array.
   Returns how many students were read. */
static int loadStudents(Student students[])
{
    FILE *fp = fopen(DATA_FILE, "r");
    if (fp == NULL) {
        return 0; /* file does not exist yet */
    }

    int count = 0;
    while (count < MAX_STUDENTS &&
           fscanf(fp, "%d|%49[^|]|%f\n",
                  &students[count].roll,
                  students[count].name,
                  &students[count].marks) == 3) {
        count++;
    }

    fclose(fp);
    return count;
}

/* Write all records back to the file (overwrites old data). */
static void saveStudents(Student students[], int count)
{
    FILE *fp = fopen(DATA_FILE, "w");
    if (fp == NULL) {
        printf("Error: could not open %s\n", DATA_FILE);
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d|%s|%.2f\n",
                students[i].roll, students[i].name, students[i].marks);
    }

    fclose(fp);
}

/* Remove the leftover newline in the input buffer after scanf. */
static void clearInputBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* discard characters */
    }
}

/* Add a new student and append it to the file. */
void addStudent(void)
{
    Student s;

    printf("Enter roll number: ");
    scanf("%d", &s.roll);
    clearInputBuffer();

    /* Do not allow two students with the same roll */
    Student students[MAX_STUDENTS];
    int count = loadStudents(students);
    for (int i = 0; i < count; i++) {
        if (students[i].roll == s.roll) {
            printf("Roll %d already exists. Student not added.\n", s.roll);
            return;
        }
    }

    printf("Enter name: ");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = '\0'; /* remove trailing newline */

    printf("Enter marks (0-100): ");
    scanf("%f", &s.marks);
    clearInputBuffer();

    if (s.marks < 0 || s.marks > 100) {
        printf("Marks must be between 0 and 100. Student not added.\n");
        return;
    }

    FILE *fp = fopen(DATA_FILE, "a"); /* "a" = append mode */
    if (fp == NULL) {
        printf("Error: could not open %s\n", DATA_FILE);
        return;
    }

    fprintf(fp, "%d|%s|%.2f\n", s.roll, s.name, s.marks);
    fclose(fp);

    printf("Student added successfully.\n");
}

/* Display all students saved in the file. */
void displayStudents(void)
{
    Student students[MAX_STUDENTS];
    int count = loadStudents(students);

    if (count == 0) {
        printf("No student records found.\n");
        return;
    }

    printf("\n%-10s %-25s %s\n", "Roll", "Name", "Marks");
    printf("------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-10d %-25s %.2f\n",
               students[i].roll, students[i].name, students[i].marks);
    }
}

/* Search for a student by roll number. */
void searchStudent(void)
{
    int roll;
    printf("Enter roll number to search: ");
    scanf("%d", &roll);
    clearInputBuffer();

    Student students[MAX_STUDENTS];
    int count = loadStudents(students);

    for (int i = 0; i < count; i++) {
        if (students[i].roll == roll) {
            printf("\nStudent found:\n");
            printf("Roll  : %d\n", students[i].roll);
            printf("Name  : %s\n", students[i].name);
            printf("Marks : %.2f\n", students[i].marks);
            return;
        }
    }

    printf("No student found with roll %d.\n", roll);
}

/* Update the marks of a student. */
void updateStudent(void)
{
    int roll;
    printf("Enter roll number to update: ");
    scanf("%d", &roll);
    clearInputBuffer();

    Student students[MAX_STUDENTS];
    int count = loadStudents(students);

    for (int i = 0; i < count; i++) {
        if (students[i].roll == roll) {
            printf("Current marks of %s: %.2f\n",
                   students[i].name, students[i].marks);
            printf("Enter new marks: ");
            scanf("%f", &students[i].marks);
            clearInputBuffer();

            saveStudents(students, count);
            printf("Marks updated successfully.\n");
            return;
        }
    }

    printf("No student found with roll %d.\n", roll);
}

/* Delete a student record by roll number. */
void deleteStudent(void)
{
    int roll;
    printf("Enter roll number to delete: ");
    scanf("%d", &roll);
    clearInputBuffer();

    Student students[MAX_STUDENTS];
    int count = loadStudents(students);

    int index = -1;
    for (int i = 0; i < count; i++) {
        if (students[i].roll == roll) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("No student found with roll %d.\n", roll);
        return;
    }

    /* Shift later records one step left to fill the gap */
    for (int i = index; i < count - 1; i++) {
        students[i] = students[i + 1];
    }
    count--;

    /* Rewrite the file without the deleted record */
    saveStudents(students, count);
    printf("Student with roll %d deleted successfully.\n", roll);
}
