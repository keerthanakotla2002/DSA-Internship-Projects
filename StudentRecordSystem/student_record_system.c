/*
 * STUDENT RECORD MANAGEMENT SYSTEM
 * ---------------------------------
 * Data Structure Used : Singly Linked List
 * Concepts Covered     : Dynamic memory allocation, pointers,
 *                         CRUD operations (Create, Read, Update, Delete),
 *                         Linear Search
 *
 * Why a Linked List instead of an Array?
 *  - No fixed size limit (grows/shrinks at runtime)
 *  - Delete/Insert does not require shifting elements
 *  - Good demonstration of pointer manipulation for a DSA course
 *
 * Each student record is a "node" containing data + a pointer
 * to the next node. The list is accessed through a single
 * "head" pointer.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---------- Structure definition ---------- */
typedef struct Student {
    int roll;
    char name[50];
    int age;
    float marks;
    struct Student *next;   /* pointer to next node */
} Student;

/* Global head pointer of the linked list (starts empty) */
Student *head = NULL;

/* ---------------------------------------------------------
 * 1. ADD (Create) a new student record at the end of the list
 * --------------------------------------------------------- */
void addStudent() {
    Student *newNode = malloc(sizeof *newNode);
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    printf("Enter Roll Number : ");
    scanf("%d", &newNode->roll);

    /* Check for duplicate roll number before inserting */
    Student *temp = head;
    while (temp != NULL) {
        if (temp->roll == newNode->roll) {
            printf("A student with roll number %d already exists!\n", newNode->roll);
            free(newNode);
            return;
        }
        temp = temp->next;
    }

    printf("Enter Name         : ");
    scanf(" %49[^\n]", newNode->name);   /* reads full name with spaces */

    printf("Enter Age          : ");
    scanf("%d", &newNode->age);

    printf("Enter Marks        : ");
    scanf("%f", &newNode->marks);

    newNode->next = NULL;

    /* If list is empty, new node becomes head */
    if (head == NULL) {
        head = newNode;
    } else {
        /* Otherwise, traverse to the last node and attach */
        Student *cur = head;
        while (cur->next != NULL) {
            cur = cur->next;
        }
        cur->next = newNode;
    }

    printf("Student record added successfully!\n");
}

/* ---------------------------------------------------------
 * 2. SEARCH a student record by roll number (Linear Search)
 *    Returns pointer to node if found, NULL otherwise.
 * --------------------------------------------------------- */
Student* searchStudent(int roll) {
    Student *cur = head;
    while (cur != NULL) {
        if (cur->roll == roll) {
            return cur;
        }
        cur = cur->next;
    }
    return NULL;
}

void searchAndDisplay() {
    int roll;
    printf("Enter Roll Number to search : ");
    scanf("%d", &roll);

    Student *result = searchStudent(roll);
    if (result != NULL) {
        printf("\n--- Record Found ---\n");
        printf("Roll  : %d\n", result->roll);
        printf("Name  : %s\n", result->name);
        printf("Age   : %d\n", result->age);
        printf("Marks : %.2f\n", result->marks);
    } else {
        printf("No student found with roll number %d\n", roll);
    }
}

/* ---------------------------------------------------------
 * 3. UPDATE an existing student record
 * --------------------------------------------------------- */
void updateStudent() {
    int roll;
    printf("Enter Roll Number to update : ");
    scanf("%d", &roll);

    Student *result = searchStudent(roll);
    if (result == NULL) {
        printf("No student found with roll number %d\n", roll);
        return;
    }

    printf("Enter new Name  : ");
    scanf(" %49[^\n]", result->name);
    printf("Enter new Age   : ");
    scanf("%d", &result->age);
    printf("Enter new Marks : ");
    scanf("%f", &result->marks);

    printf("Record updated successfully!\n");
}

/* ---------------------------------------------------------
 * 4. DELETE a student record by roll number
 * --------------------------------------------------------- */
void deleteStudent() {
    int roll;
    printf("Enter Roll Number to delete : ");
    scanf("%d", &roll);

    Student *cur = head;
    Student *prev = NULL;

    while (cur != NULL && cur->roll != roll) {
        prev = cur;
        cur = cur->next;
    }

    if (cur == NULL) {
        printf("No student found with roll number %d\n", roll);
        return;
    }

    if (prev == NULL) {
        /* Deleting the head node */
        head = cur->next;
    } else {
        prev->next = cur->next;
    }

    free(cur);
    printf("Record deleted successfully!\n");
}

/* ---------------------------------------------------------
 * 5. DISPLAY all student records
 * --------------------------------------------------------- */
void displayAll() {
    if (head == NULL) {
        printf("No student records to display.\n");
        return;
    }

    printf("\n%-6s %-20s %-6s %-6s\n", "Roll", "Name", "Age", "Marks");
    printf("-------------------------------------------\n");

    Student *cur = head;
    while (cur != NULL) {
        printf("%-6d %-20s %-6d %-6.2f\n", cur->roll, cur->name, cur->age, cur->marks);
        cur = cur->next;
    }
}

/* ---------------------------------------------------------
 * Free all allocated memory before program exit
 * --------------------------------------------------------- */
void freeAllMemory() {
    Student *cur = head;
    while (cur != NULL) {
        Student *toDelete = cur;
        cur = cur->next;
        free(toDelete);
    }
    head = NULL;
}

/* ---------------------------------------------------------
 * MAIN MENU
 * --------------------------------------------------------- */
int main() {
    int choice;

    do {
        printf("\n===== STUDENT RECORD MANAGEMENT SYSTEM =====\n");
        printf("1. Add Student\n");
        printf("2. Delete Student\n");
        printf("3. Update Student\n");
        printf("4. Search Student\n");
        printf("5. Display All Students\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: deleteStudent(); break;
            case 3: updateStudent(); break;
            case 4: searchAndDisplay(); break;
            case 5: displayAll(); break;
            case 6:
                printf("Exiting... Freeing memory.\n");
                freeAllMemory();
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}
