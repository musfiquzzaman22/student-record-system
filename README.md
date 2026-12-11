# Student Record System

A simple console program in C to manage student records.
Records are saved in a text file (`students.txt`), so they stay
even after the program closes.

## Features

- Add a new student (roll, name, marks)
- Display all students
- Search a student by roll number
- Update a student's marks
- Delete a student record
- Duplicate roll numbers are not allowed

## How to Compile and Run

```bash
gcc main.c student.c -o student_record
./student_record
```

On Windows:

```bash
gcc main.c student.c -o student_record.exe
student_record.exe
```

## Project Structure

- `main.c` - menu and user input
- `student.h` - Student struct and function declarations
- `student.c` - all record operations (add, display, search, update, delete)
- `students.txt` - data file created automatically by the program

## Concepts Used

- Structures (`struct`)
- File handling (`fopen`, `fprintf`, `fscanf`, append and rewrite)
- Functions split across multiple files (`.h` and `.c`)
- Menu-driven program with a loop and `switch`
- Basic input handling (clearing the input buffer after `scanf`)
