/*
 * BANKING SYSTEM SIMULATION
 * -------------------------
 * Data Structures Used : Structures (Account) + Queue (Linked List based)
 * Concepts Covered      : Structures, Dynamic memory, Queue (FIFO),
 *                         Deposit / Withdraw operations, Transaction history
 *
 * Why a Queue for Transaction History?
 *  - Transactions happen in a specific time order.
 *  - A Queue follows First-In-First-Out (FIFO): the oldest transaction
 *    is the first one recorded, and we display them in the order
 *    they occurred - exactly what a bank statement needs.
 *  - Implemented here using a Linked List (front/rear pointers) so
 *    it can grow without a fixed size limit.
 *
 * Each Account (a struct) owns its own transaction Queue.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100

/* ---------- Transaction Node (Queue element) ---------- */
typedef struct TransactionNode {
    char type[10];      /* "DEPOSIT" or "WITHDRAW" */
    float amount;
    float balanceAfter;
    struct TransactionNode *next;
} TransactionNode;

/* ---------- Queue for transaction history ---------- */
typedef struct {
    TransactionNode *front;
    TransactionNode *rear;
} Queue;

/* ---------- Account structure ---------- */
typedef struct {
    int accNo;
    char name[50];
    float balance;
    Queue transactions;   /* every account has its own transaction queue */
    int active;           /* 1 = active account, 0 = slot unused */
} Account;

Account accounts[MAX_ACCOUNTS];
int accountCount = 0;

/* ---------------------------------------------------------
 * QUEUE OPERATIONS  (enqueue = add transaction, dequeue not
 * needed here since we only ever display history, but
 * included for completeness / DSA demonstration)
 * --------------------------------------------------------- */
void initQueue(Queue *q) {
    q->front = NULL;
    q->rear = NULL;
}

/* enqueue: add a new transaction to the rear of the queue */
void enqueueTransaction(Queue *q, const char *type, float amount, float balanceAfter) {
    TransactionNode *node = malloc(sizeof *node);

    if (node == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    snprintf(node->type, sizeof node->type, "%s", type);
    node->amount = amount;
    node->balanceAfter = balanceAfter;
    node->next = NULL;

    if (q->rear == NULL) {
        q->front = q->rear = node;
    } else {
        q->rear->next = node;
        q->rear = node;
    }
}
/* Print every transaction from front to rear (oldest -> newest) */
void printTransactions(Queue *q) {
    if (q->front == NULL) {
        printf("No transactions yet.\n");
        return;
    }

    TransactionNode *cur = q->front;
    int i = 1;
    printf("\n%-5s %-10s %-10s %-15s\n", "No.", "Type", "Amount", "Balance After");
    printf("--------------------------------------------\n");
    while (cur != NULL) {
        printf("%-5d %-10s %-10.2f %-15.2f\n", i++, cur->type, cur->amount, cur->balanceAfter);
        cur = cur->next;
    }
}

/* ---------------------------------------------------------
 * ACCOUNT OPERATIONS
 * --------------------------------------------------------- */

/* Find account index by account number, -1 if not found */
int findAccount(int accNo) {
    for (int i = 0; i < accountCount; i++) {
        if (accounts[i].active && accounts[i].accNo == accNo) {
            return i;
        }
    }
    return -1;
}

void createAccount() {
    if (accountCount >= MAX_ACCOUNTS) {
        printf("Account storage full!\n");
        return;
    }

    Account *acc = &accounts[accountCount];

    printf("Enter Account Number   : ");
    scanf("%d", &acc->accNo);

    if (findAccount(acc->accNo) != -1) {
        printf("An account with this number already exists!\n");
        return;
    }

    printf("Enter Account Holder Name : ");
    scanf(" %49[^\n]", acc->name);

    printf("Enter Initial Deposit   : ");
    scanf("%f", &acc->balance);

    if (acc->balance < 0) {
    printf("Initial deposit cannot be negative!\n");
    return;
}

    initQueue(&acc->transactions);
    acc->active = 1;

    if (acc->balance > 0) {
        enqueueTransaction(&acc->transactions, "DEPOSIT", acc->balance, acc->balance);
    }

    accountCount++;
    printf("Account created successfully!\n");
}

void depositMoney() {
    int accNo;
    float amount;

    printf("Enter Account Number : ");
    scanf("%d", &accNo);

    int idx = findAccount(accNo);
    if (idx == -1) {
        printf("Account not found!\n");
        return;
    }

    printf("Enter amount to deposit : ");
    scanf("%f", &amount);

    if (amount <= 0) {
        printf("Invalid deposit amount!\n");
        return;
    }

    accounts[idx].balance += amount;
    enqueueTransaction(&accounts[idx].transactions, "DEPOSIT", amount, accounts[idx].balance);

    printf("Deposit successful! New balance: %.2f\n", accounts[idx].balance);
}

void withdrawMoney() {
    int accNo;
    float amount;

    printf("Enter Account Number : ");
    scanf("%d", &accNo);

    int idx = findAccount(accNo);
    if (idx == -1) {
        printf("Account not found!\n");
        return;
    }

    printf("Enter amount to withdraw : ");
    scanf("%f", &amount);

    if (amount <= 0) {
        printf("Invalid withdrawal amount!\n");
        return;
    }

    if (amount > accounts[idx].balance) {
        printf("Insufficient balance! Current balance: %.2f\n", accounts[idx].balance);
        return;
    }

    accounts[idx].balance -= amount;
    enqueueTransaction(&accounts[idx].transactions, "WITHDRAW", amount, accounts[idx].balance);

    printf("Withdrawal successful! New balance: %.2f\n", accounts[idx].balance);
}

void viewTransactionHistory() {
    int accNo;
    printf("Enter Account Number : ");
    scanf("%d", &accNo);

    int idx = findAccount(accNo);
    if (idx == -1) {
        printf("Account not found!\n");
        return;
    }

    printf("\nTransaction history for Account No. %d (%s)\n", accounts[idx].accNo, accounts[idx].name);
    printTransactions(&accounts[idx].transactions);
}

void checkBalance() {
    int accNo;
    printf("Enter Account Number : ");
    scanf("%d", &accNo);

    int idx = findAccount(accNo);
    if (idx == -1) {
        printf("Account not found!\n");
        return;
    }

    printf("Account Holder : %s\n", accounts[idx].name);
    printf("Current Balance: %.2f\n", accounts[idx].balance);
}

void displayAllAccounts() {
    if (accountCount == 0) {
        printf("No accounts to display.\n");
        return;
    }

    printf("\n%-10s %-20s %-10s\n", "Acc No", "Name", "Balance");
    printf("----------------------------------------\n");
    for (int i = 0; i < accountCount; i++) {
        if (accounts[i].active) {
            printf("%-10d %-20s %-10.2f\n", accounts[i].accNo, accounts[i].name, accounts[i].balance);
        }
    }
}

/* ---------------------------------------------------------
 * Free all transaction queue memory before exit
 * --------------------------------------------------------- */
void freeAllMemory() {
    for (int i = 0; i < accountCount; i++) {
        TransactionNode *cur = accounts[i].transactions.front;
        while (cur != NULL) {
            TransactionNode *toDelete = cur;
            cur = cur->next;
            free(toDelete);
        }
    }
}

/* ---------------------------------------------------------
 * MAIN MENU
 * --------------------------------------------------------- */
int main() {
    int choice;

    do {
        printf("\n===== BANKING SYSTEM SIMULATION =====\n");
        printf("1. Create Account\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Check Balance\n");
        printf("5. View Transaction History\n");
        printf("6. Display All Accounts\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: createAccount(); break;
            case 2: depositMoney(); break;
            case 3: withdrawMoney(); break;
            case 4: checkBalance(); break;
            case 5: viewTransactionHistory(); break;
            case 6: displayAllAccounts(); break;
            case 7:
                printf("Exiting... Freeing memory.\n");
                freeAllMemory();
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 7);

    return 0;
}
