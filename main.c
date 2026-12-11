#include <stdio.h>
#include "student.h"

/* Remove the leftover newline in the input buffer after scanf. */
static void clearInputBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* discard characters */
    }
}

int main(void)
{
    int choice;

    while (1) {
        printf("\n===== Student Record System =====\n");
        printf("1. Add student\n");
        printf("2. Display all students\n");
        printf("3. Search student\n");
        printf("4. Update marks\n");
        printf("5. Delete student\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Please enter a number.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1:
                printf("Coming soon.\n");
                break;
            case 2:
                printf("Coming soon.\n");
                break;
            case 3:
                printf("Coming soon.\n");
                break;
            case 4:
                printf("Coming soon.\n");
                break;
            case 5:
                printf("Coming soon.\n");
                break;
            case 0:
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}
