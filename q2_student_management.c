/*
 * Q2: Student Record and Result Management System
 * Concepts used: struct, array of structures, functions, pointers, file I/O
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STUDENTS 50
#define NAME_LEN 50
#define SUBJECTS 3
#define FILENAME "students.dat"

struct Student {
    int roll;
    char name[NAME_LEN];
    float marks[SUBJECTS];
};

/* ---------- Function prototypes (students passed via pointers) ---------- */
void addStudent(struct Student *s, int *count);
void displayStudent(const struct Student *s);
void displayAll(const struct Student *s, int count);
void searchStudent(const struct Student *s, int count);
float calcTotal(const struct Student *s);
float calcAverage(const struct Student *s);
void saveToFile(const struct Student *s, int count);
void loadFromFile(struct Student *s, int *count);

/* Discard the rest of the current input line (stops the program if input ends) */
static void clearInput(void)
{
    int ch;
    while ((ch = getchar()) != '\n') {
        if (ch == EOF) {
            printf("\nInput ended. Exiting.\n");
            exit(0);
        }
    }
}

/* Read a line safely and remove trailing newline */
static void readLine(char *buf, int size)
{
    if (fgets(buf, size, stdin) != NULL)
        buf[strcspn(buf, "\n")] = '\0';
    else
        buf[0] = '\0';
}

int main(void)
{
    struct Student students[MAX_STUDENTS];
    int count = 0;
    int choice;

    do {
        printf("\n===== Student Record & Result Management =====\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student by Roll No\n");
        printf("4. Save Records to File\n");
        printf("5. Load Records from File\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            clearInput();                    /* clear bad input */
            choice = 0;
        }
        clearInput();                        /* consume leftover newline */

        switch (choice) {
            case 1: addStudent(students, &count);       break;
            case 2: displayAll(students, count);        break;
            case 3: searchStudent(students, count);     break;
            case 4: saveToFile(students, count);        break;
            case 5: loadFromFile(students, &count);     break;
            case 6: printf("Goodbye!\n");               break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 6);

    return 0;
}

/* Add a new student at position *count */
void addStudent(struct Student *s, int *count)
{
    int i, j;
    struct Student *p;

    if (*count >= MAX_STUDENTS) {
        printf("Record list is full.\n");
        return;
    }

    p = s + *count;   /* pointer to the next free slot */

    printf("Enter roll number: ");
    if (scanf("%d", &p->roll) != 1) {
        clearInput();
        printf("Invalid roll number. Student not added.\n");
        return;
    }
    clearInput();

    /* Reject duplicate roll numbers */
    for (i = 0; i < *count; i++) {
        if ((s + i)->roll == p->roll) {
            printf("Roll number already exists. Student not added.\n");
            return;
        }
    }

    printf("Enter name: ");
    readLine(p->name, NAME_LEN);

    for (j = 0; j < SUBJECTS; j++) {
        do {
            printf("Enter marks for subject %d (0-100): ", j + 1);
            if (scanf("%f", &p->marks[j]) != 1) {
                clearInput();                     /* discard non-numeric input */
                p->marks[j] = -1;             /* force the question again */
            }
        } while (p->marks[j] < 0 || p->marks[j] > 100);
    }
    clearInput();

    (*count)++;
    printf("Student added successfully.\n");
}

/* Total marks of one student */
float calcTotal(const struct Student *s)
{
    float total = 0;
    int i;
    for (i = 0; i < SUBJECTS; i++)
        total += s->marks[i];
    return total;
}

/* Average marks of one student */
float calcAverage(const struct Student *s)
{
    return calcTotal(s) / SUBJECTS;
}

/* Print one student's record with total, average and result */
void displayStudent(const struct Student *s)
{
    float avg = calcAverage(s);
    printf("%-6d %-20s %6.1f %6.1f %6.1f %8.1f %8.2f  %s\n",
           s->roll, s->name, s->marks[0], s->marks[1], s->marks[2],
           calcTotal(s), avg, (avg >= 40) ? "PASS" : "FAIL");
}

void displayAll(const struct Student *s, int count)
{
    int i;
    if (count == 0) {
        printf("No records to display.\n");
        return;
    }
    printf("\n%-6s %-20s %6s %6s %6s %8s %8s  %s\n",
           "Roll", "Name", "Sub1", "Sub2", "Sub3", "Total", "Average", "Result");
    printf("------------------------------------------------------------------------------\n");
    for (i = 0; i < count; i++)
        displayStudent(s + i);
}

void searchStudent(const struct Student *s, int count)
{
    int roll, i;
    printf("Enter roll number to search: ");
    if (scanf("%d", &roll) != 1) {
        clearInput();
        printf("Invalid roll number.\n");
        return;
    }
    clearInput();

    for (i = 0; i < count; i++) {
        if ((s + i)->roll == roll) {
            printf("\n%-6s %-20s %6s %6s %6s %8s %8s  %s\n",
                   "Roll", "Name", "Sub1", "Sub2", "Sub3", "Total", "Average", "Result");
            displayStudent(s + i);
            return;
        }
    }
    printf("Student with roll number %d not found.\n", roll);
}

/* Write all records to a binary file */
void saveToFile(const struct Student *s, int count)
{
    FILE *fp = fopen(FILENAME, "wb");
    if (fp == NULL) {
        printf("Error: could not open file for writing.\n");
        return;
    }
    fwrite(&count, sizeof(int), 1, fp);          /* number of records first */
    fwrite(s, sizeof(struct Student), count, fp);
    fclose(fp);
    printf("%d record(s) saved to %s.\n", count, FILENAME);
}

/* Read all records from the binary file */
void loadFromFile(struct Student *s, int *count)
{
    int n;
    FILE *fp = fopen(FILENAME, "rb");
    if (fp == NULL) {
        printf("No saved file found (%s).\n", FILENAME);
        return;
    }
    if (fread(&n, sizeof(int), 1, fp) != 1 || n < 0 || n > MAX_STUDENTS) {
        printf("File is empty or corrupted.\n");
        fclose(fp);
        return;
    }
    *count = (int)fread(s, sizeof(struct Student), n, fp);
    fclose(fp);
    printf("%d record(s) loaded from %s.\n", *count, FILENAME);
    displayAll(s, *count);
}
