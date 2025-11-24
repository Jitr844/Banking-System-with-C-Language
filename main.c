#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Account structure (Node of Linked List)
typedef struct Account {
    int accNo;
    char name[30];
    float balance;
    struct Account *next;
} Account;

Account *head = NULL;

// Helper function to clear the input buffer (prevents menu loops)
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Create a new account node
Account* newAccount(int accNo, char *name, float balance) {
    // FIX: Must be Account* (a pointer)
    Account *a = (Account*)malloc(sizeof(Account));
    if (a == NULL) {
        printf("Error: Memory allocation failed!\n");
        return NULL;
    }
    a->accNo = accNo;
    strcpy(a->name, name);
    a->balance = balance;
    a->next = head;  // insert at beginning
    head = a;
    return a;
}

// Search account by number
Account* search(int accNo) {
    Account *cur = head;
    while(cur) {
        if(cur->accNo == accNo) return cur;
        cur = cur->next;
    }
    return NULL;
}

// --- Banking Operations ---

void createAccount() {
    int no;
    char name[30];
    float bal;

    printf("Enter Acc No: ");
    if (scanf("%d", &no) != 1) {
        printf("Invalid input.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    if(search(no)) {
        printf("Account already exists!\n");
        return;
    }

    printf("Enter Name: ");
    fgets(name, 30, stdin);
    name[strcspn(name, "\n")] = 0; // Remove newline from fgets

    printf("Enter Initial Balance: ");
    if (scanf("%f", &bal) != 1) {
        printf("Invalid input.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    newAccount(no, name, bal);
    printf("Account created successfully!\n");
}

void deposit() {
    int no; float amt;
    printf("Enter Acc No & Amount: ");
    if (scanf("%d %f", &no, &amt) != 2) {
        printf("Invalid input.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    Account *a = search(no);
    if(a) {
        a->balance += amt;
        printf("Deposited! New Balance: %.2f\n", a->balance);
    }
    else printf("Account not found!\n");
}

void withdraw() {
    int no; float amt;
    printf("Enter Acc No & Amount: ");
    if (scanf("%d %f", &no, &amt) != 2) {
        printf("Invalid input.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    Account *a = search(no);
    if(a && a->balance >= amt) {
        a->balance -= amt;
        printf("Withdrawn! New Balance: %.2f\n", a->balance);
    }
    else if (a) {
        printf("Insufficient funds!\n");
    }
    else {
        printf("Account not found!\n");
    }
}

/**
 * STYLE UPDATE:
 * This function now prints a formatted table just like your image.
 */
void display() {
    Account *cur = head;
    if (head == NULL) {
        printf("\nNo accounts in the system.\n");
        return;
    }

    // Print the formatted table header
    printf("\n%-10s %-20s %-15s\n", "AccNo", "Name", "Balance");
    printf("--------------------------------------------------\n");

    // Loop and print each account in the formatted row
    while(cur) {
        printf("%-10d %-20s %-15.2f\n", cur->accNo, cur->name, cur->balance);
        cur = cur->next;
    }
}

/**
 * STYLE UPDATE:
 * This function also prints a formatted table for the single result.
 */
void searchAccount() {
    int no;
    printf("Enter Acc No: ");
    if (scanf("%d", &no) != 1) {
        printf("Invalid input.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    Account *a = search(no);
    if(a) {
        // Print the formatted table header
        printf("\n%-10s %-20s %-15s\n", "AccNo", "Name", "Balance");
        printf("--------------------------------------------------\n");
        // Print the formatted row for the found account
        printf("%-10d %-20s %-15.2f\n", a->accNo, a->name, a->balance);
    }
    else {
        printf("Account not found!\n");
    }
}

// Function to free all allocated memory
void freeList() {
    Account *cur = head;
    Account *temp;
    while (cur != NULL) {
        temp = cur;
        cur = cur->next;
        free(temp);
    }
    head = NULL;
}

int main() {
    int ch;
    while(1) {
        // --- STYLE UPDATE ---
        // This menu is now formatted like your image.
        printf("\n=== Banking Management System ===\n");
        printf("1. Create Account\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. View All Accounts\n");
        printf("5. Search Account by No\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        // --- End of Style Update ---

        if (scanf("%d", &ch) != 1) {
            printf("Invalid choice! Please enter a number.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer(); // Clear the newline

        switch(ch) {
            case 1: createAccount(); break;
            case 2: deposit(); break;
            case 3: withdraw(); break;
            case 4: display(); break;        // <-- Calls the new styled function
            case 5: searchAccount(); break;  // <-- Calls the new styled function
            case 6:
                printf("Exiting...\n");
                freeList(); // Clean up memory
                exit(0);
            default: printf("Invalid choice!\n");
        }
    }
}
