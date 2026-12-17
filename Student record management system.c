#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "students.dat"

struct Student {
    int roll;
    char name[50];
    float cgpa;
};

void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
void deleteStudent();

int main() {
    int choice;

    while (1) {
        printf("\n=== Student Record Management System ===\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student by Roll Number\n");
        printf("4. Update Student Record\n");
        printf("5. Delete Student Record\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            while (getchar() != '\n'); // Clear input buffer
            continue;
        }

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6:
                printf("Exiting program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please select between 1 and 6.\n");
        }
    }
    return 0;
}

void addStudent() {
    FILE *fp = fopen(FILE_NAME, "ab");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    struct Student s;
    printf("Enter Roll Number: ");
    scanf("%d", &s.roll);
    getchar(); // Consume newline left by scanf

    printf("Enter Full Name: ");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = '\0'; // Remove trailing newline

    printf("Enter CGPA: ");
    scanf("%f", &s.cgpa);

    fwrite(&s, sizeof(struct Student), 1, fp);
    fclose(fp);
    printf("Student record added successfully!\n");
}

void displayStudents() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf("No records found yet.\n");
        return;
    }

    struct Student s;
    int count = 0;
    printf("\n%-10s %-25s %-10s\n", "Roll No", "Name", "CGPA");
    printf("-----------------------------------------------\n");

    while (fread(&s, sizeof(struct Student), 1, fp) == 1) {
        printf("%-10d %-25s %-10.2f\n", s.roll, s.name, s.cgpa);
        count++;
    }

    if (count == 0) {
        printf("File is empty.\n");
    }
    fclose(fp);
}

void searchStudent() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf("No records found yet.\n");
        return;
    }

    int targetRoll, found = 0;
    struct Student s;
    printf("Enter Roll Number to search: ");
    scanf("%d", &targetRoll);

    while (fread(&s, sizeof(struct Student), 1, fp) == 1) {
        if (s.roll == targetRoll) {
            printf("\nRecord Found:\n");
            printf("Roll No : %d\n", s.roll);
            printf("Name    : %s\n", s.name);
            printf("CGPA    : %.2f\n", s.cgpa);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Student with Roll No %d not found.\n", targetRoll);
    }
    fclose(fp);
}

void updateStudent() {
    FILE *fp = fopen(FILE_NAME, "rb+");
    if (fp == NULL) {
        printf("No records found yet.\n");
        return;
    }

    int targetRoll, found = 0;
    struct Student s;
    printf("Enter Roll Number to update: ");
    scanf("%d", &targetRoll);

    while (fread(&s, sizeof(struct Student), 1, fp) == 1) {
        if (s.roll == targetRoll) {
            getchar(); // Consume newline
            printf("Enter New Name: ");
            fgets(s.name, sizeof(s.name), stdin);
            s.name[strcspn(s.name, "\n")] = '\0';

            printf("Enter New CGPA: ");
            scanf("%f", &s.cgpa);

            // Move file pointer back one record to overwrite it
            fseek(fp, -(long)sizeof(struct Student), SEEK_CUR);
            fwrite(&s, sizeof(struct Student), 1, fp);
            printf("Record updated successfully!\n");
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Student with Roll No %d not found.\n", targetRoll);
    }
    fclose(fp);
}

void deleteStudent() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf("No records found yet.\n");
        return;
    }

    FILE *temp = fopen("temp.dat", "wb");
    if (temp == NULL) {
        printf("Error creating temporary file!\n");
        fclose(fp);
        return;
    }

    int targetRoll, found = 0;
    struct Student s;
    printf("Enter Roll Number to delete: ");
    scanf("%d", &targetRoll);

    while (fread(&s, sizeof(struct Student), 1, fp) == 1) {
        if (s.roll == targetRoll) {
            found = 1; // Skip writing this record to temp.dat
        } else {
            fwrite(&s, sizeof(struct Student), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove(FILE_NAME);
    rename("temp.dat", FILE_NAME);

    if (found) {
        printf("Record deleted successfully!\n");
    } else {
        printf("Student with Roll No %d not found.\n", targetRoll);
    }
}
