#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

// Function prototypes
Contact* addContact(Contact *list, int *count, int *capacity);
void displayContacts(const Contact *list, int count);
void searchContact(const Contact *list, int count);
void sortContacts(Contact *list, int count);
void deleteContact(Contact *list, int *count);
int compareNames(const void *a, const void *b);

int main() {
    int capacity = 2; // Start small to demonstrate dynamic resizing
    int count = 0;
    int choice;

    // Allocate initial heap memory
    Contact *contacts = (Contact *)malloc(capacity * sizeof(Contact));
    if (contacts == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    while (1) {
        printf("\n=== Dynamic Contact Book (Stored: %d | Capacity: %d) ===\n", count, capacity);
        printf("1. Add Contact\n");
        printf("2. Display All Contacts\n");
        printf("3. Search Contact by Name\n");
        printf("4. Sort Contacts Alphabetically\n");
        printf("5. Delete Contact\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Enter a number.\n");
            while (getchar() != '\n');
            continue;
        }
        getchar(); // Clear newline from input buffer

        switch (choice) {
            case 1:
                contacts = addContact(contacts, &count, &capacity);
                break;
            case 2:
                displayContacts(contacts, count);
                break;
            case 3:
                searchContact(contacts, count);
                break;
            case 4:
                sortContacts(contacts, count);
                break;
            case 5:
                deleteContact(contacts, &count);
                break;
            case 6:
                free(contacts); // Always free heap memory before exiting
                printf("Memory freed. Exiting program.\n");
                return 0;
            default:
                printf("Invalid choice! Select between 1 and 6.\n");
        }
    }
}

Contact* addContact(Contact *list, int *count, int *capacity) {
    // Double capacity dynamically if array is full
    if (*count == *capacity) {
        int newCapacity = (*capacity) * 2;
        Contact *temp = (Contact *)realloc(list, newCapacity * sizeof(Contact));
        if (temp == NULL) {
            printf("Memory reallocation failed! Contact not added.\n");
            return list;
        }
        list = temp;
        *capacity = newCapacity;
        printf("[Info] Capacity automatically expanded to %d contacts.\n", *capacity);
    }

    printf("Enter Name: ");
    fgets(list[*count].name, sizeof(list[*count].name), stdin);
    list[*count].name[strcspn(list[*count].name, "\n")] = '\0';

    printf("Enter Phone: ");
    fgets(list[*count].phone, sizeof(list[*count].phone), stdin);
    list[*count].phone[strcspn(list[*count].phone, "\n")] = '\0';

    printf("Enter Email: ");
    fgets(list[*count].email, sizeof(list[*count].email), stdin);
    list[*count].email[strcspn(list[*count].email, "\n")] = '\0';

    (*count)++;
    printf("Contact added successfully!\n");
    return list;
}

void displayContacts(const Contact *list, int count) {
    if (count == 0) {
        printf("Contact book is empty.\n");
        return;
    }

    printf("\n%-5s %-22s %-16s %-25s\n", "No.", "Name", "Phone", "Email");
    printf("------------------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-5d %-22s %-16s %-25s\n", i + 1, list[i].name, list[i].phone, list[i].email);
    }
}

void searchContact(const Contact *list, int count) {
    if (count == 0) {
        printf("Contact book is empty.\n");
        return;
    }

    char query[50];
    int found = 0;
    printf("Enter name (or part of name) to search: ");
    fgets(query, sizeof(query), stdin);
    query[strcspn(query, "\n")] = '\0';

    printf("\nSearch Results:\n");
    for (int i = 0; i < count; i++) {
        if (strstr(list[i].name, query) != NULL) {
            printf("- %s | Phone: %s | Email: %s\n", list[i].name, list[i].phone, list[i].email);
            found = 1;
        }
    }

    if (!found) {
        printf("No matching contacts found for \"%s\".\n", query);
    }
}

int compareNames(const void *a, const void *b) {
    const Contact *c1 = (const Contact *)a;
    const Contact *c2 = (const Contact *)b;
    return strcmp(c1->name, c2->name);
}

void sortContacts(Contact *list, int count) {
    if (count < 2) {
        printf("Not enough contacts to sort.\n");
        return;
    }
    qsort(list, count, sizeof(Contact), compareNames);
    printf("Contacts sorted alphabetically by name!\n");
}

void deleteContact(Contact *list, int *count) {
    if (*count == 0) {
        printf("Contact book is empty.\n");
        return;
    }

    displayContacts(list, *count);
    int index;
    printf("Enter contact number (1 to %d) to delete: ", *count);
    if (scanf("%d", &index) != 1 || index < 1 || index > *count) {
        printf("Invalid contact number!\n");
        while (getchar() != '\n');
        return;
    }
    getchar();

    // Shift elements left to overwrite deleted contact
    for (int i = index - 1; i < (*count) - 1; i++) {
        list[i] = list[i + 1];
    }
    (*count)--;
    printf("Contact deleted successfully!\n");
}
