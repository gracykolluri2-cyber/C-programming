#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "accounts.dat"

struct Account {
    int accNumber;
    char name[50];
    double balance;
};

void createAccount();
void depositMoney();
void withdrawMoney();
void checkBalance();
void displayAllAccounts();

int main() {
    int choice;

    while (1) {
        printf("\n=== BANK MANAGEMENT SYSTEM ===\n");
        printf("1. Create New Account\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Check Account Balance\n");
        printf("5. Display All Accounts\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n'); // Clear input buffer
            continue;
        }

        switch (choice) {
            case 1: createAccount(); break;
            case 2: depositMoney(); break;
            case 3: withdrawMoney(); break;
            case 4: checkBalance(); break;
            case 5: displayAllAccounts(); break;
            case 6:
                printf("Exiting system. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Try again.\n");
        }
    }
    return 0;
}

void createAccount() {
    struct Account acc, temp;
    FILE *fp = fopen(FILE_NAME, "ab+");
    if (!fp) {
        printf("Error opening file!\n");
        return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &acc.accNumber);

    // Check if account number already exists
    rewind(fp);
    while (fread(&temp, sizeof(struct Account), 1, fp)) {
        if (temp.accNumber == acc.accNumber) {
            printf("Account number already exists!\n");
            fclose(fp);
            return;
        }
    }

    printf("Enter Account Holder Name: ");
    getchar(); // Consume newline left by scanf
    fgets(acc.name, sizeof(acc.name), stdin);
    acc.name[strcspn(acc.name, "\n")] = '\0'; // Remove trailing newline

    printf("Enter Initial Deposit: ");
    scanf("%lf", &acc.balance);

    if (acc.balance < 0) {
        printf("Initial deposit cannot be negative.\n");
        fclose(fp);
        return;
    }

    fwrite(&acc, sizeof(struct Account), 1, fp);
    fclose(fp);
    printf("Account created successfully!\n");
}

void depositMoney() {
    int accNum, found = 0;
    double amount;
    struct Account acc;

    FILE *fp = fopen(FILE_NAME, "rb+");
    if (!fp) {
        printf("No accounts found.\n");
        return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &accNum);

    while (fread(&acc, sizeof(struct Account), 1, fp)) {
        if (acc.accNumber == accNum) {
            printf("Enter Amount to Deposit: ");
            scanf("%lf", &amount);

            if (amount <= 0) {
                printf("Deposit amount must be positive.\n");
            } else {
                acc.balance += amount;
                fseek(fp, -(long)sizeof(struct Account), SEEK_CUR);
                fwrite(&acc, sizeof(struct Account), 1, fp);
                printf("Deposited %.2lf successfully! New Balance: %.2lf\n", amount, acc.balance);
            }
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Account not found.\n");
    }
    fclose(fp);
}

void withdrawMoney() {
    int accNum, found = 0;
    double amount;
    struct Account acc;

    FILE *fp = fopen(FILE_NAME, "rb+");
    if (!fp) {
        printf("No accounts found.\n");
        return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &accNum);

    while (fread(&acc, sizeof(struct Account), 1, fp)) {
        if (acc.accNumber == accNum) {
            printf("Enter Amount to Withdraw: ");
            scanf("%lf", &amount);

            if (amount <= 0) {
                printf("Withdrawal amount must be positive.\n");
            } else if (amount > acc.balance) {
                printf("Insufficient balance! Current Balance: %.2lf\n", acc.balance);
            } else {
                acc.balance -= amount;
                fseek(fp, -(long)sizeof(struct Account), SEEK_CUR);
                fwrite(&acc, sizeof(struct Account), 1, fp);
                printf("Withdrew %.2lf successfully! Remaining Balance: %.2lf\n", amount, acc.balance);
            }
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Account not found.\n");
    }
    fclose(fp);
}

void checkBalance() {
    int accNum, found = 0;
    struct Account acc;

    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) {
        printf("No accounts found.\n");
        return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &accNum);

    while (fread(&acc, sizeof(struct Account), 1, fp)) {
        if (acc.accNumber == accNum) {
            printf("\n--- Account Details ---\n");
            printf("Account Number : %d\n", acc.accNumber);
            printf("Holder Name    : %s\n", acc.name);
            printf("Current Balance: %.2lf\n", acc.balance);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Account not found.\n");
    }
    fclose(fp);
}

void displayAllAccounts() {
    struct Account acc;
    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) {
        printf("No accounts found.\n");
        return;
    }

    printf("\n%-15s %-25s %-15s\n", "Account No.", "Holder Name", "Balance");
    printf("-------------------------------------------------------\n");

    int count = 0;
    while (fread(&acc, sizeof(struct Account), 1, fp)) {
        printf("%-15d %-25s %-15.2lf\n", acc.accNumber, acc.name, acc.balance);
        count++;
    }

    if (count == 0) {
        printf("No records available.\n");
    }
    fclose(fp);
}
