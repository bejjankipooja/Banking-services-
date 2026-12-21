#include "bank.h"

static void trim_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

static int authenticate_customer(const Customer customers[], int count) {
    if (count == 0) {
        printf("\n[!] No accounts found in the system. Create an account first (Option 1).\n");
        return -1;
    }

    char acc_num[32];
    char pin_input[PIN_LEN];

    printf("Enter 16-Digit Account Number (or 0 to cancel): ");
    if (!fgets(acc_num, sizeof(acc_num), stdin)) return -1;
    trim_newline(acc_num);
    if (strcmp(acc_num, "0") == 0) return -1;

    int idx = find_account_index(customers, count, acc_num);
    if (idx == -1) {
        printf("\n[!] Account number %s not found.\n", acc_num);
        return -1;
    }

    for (int attempts = 1; attempts <= 3; attempts++) {
        printf("Enter 4-Digit PIN (Attempt %d/3): ", attempts);
        get_masked_pin(pin_input, sizeof(pin_input));

        if (strcmp(customers[idx].pin, pin_input) == 0) {
            return idx;
        }
        printf("[!] Incorrect PIN.\n");
    }

    printf("\n[!] Too many failed PIN attempts.\n");
    return -1;
}

void record_transaction(const char *acc_num, const char *type, double amount, double balance_after) {
    FILE *fp = fopen(TXN_FILE, "ab");
    if (!fp) {
        perror("\n[!] Warning: Could not write to transactions.dat");
        return;
    }

    Transaction txn;
    memset(&txn, 0, sizeof(Transaction));
    strncpy(txn.acc_number, acc_num, ACC_NUM_LEN - 1);
    strncpy(txn.type, type, sizeof(txn.type) - 1);
    txn.amount = amount;
    txn.balance_after = balance_after;

    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    if (t) {
        strftime(txn.timestamp, sizeof(txn.timestamp), "%Y-%m-%d %H:%M:%S", t);
    } else {
        strcpy(txn.timestamp, "UNKNOWN_TIME");
    }

    fwrite(&txn, sizeof(Transaction), 1, fp);
    fclose(fp);
}

void deposit_money(Customer customers[], int count) {
    printf("\n--- Deposit Money ---\n");
    int idx = authenticate_customer(customers, count);
    if (idx == -1) return;

    char input[64];
    double amount = 0.0;

    printf("Current Balance: %.2f\n", customers[idx].balance);
    printf("Enter Deposit Amount: ");
    if (!fgets(input, sizeof(input), stdin)) return;

    if (sscanf(input, "%lf", &amount) != 1 || amount <= 0.0) {
        printf("\n[!] Invalid amount. Deposit must be greater than 0.\n");
        return;
    }

    customers[idx].balance += amount;
    save_accounts(customers, count);
    record_transaction(customers[idx].acc_number, "DEPOSIT", amount, customers[idx].balance);

    printf("\n==========================================\n");
    printf("           DEPOSIT SUCCESSFUL!            \n");
    printf("==========================================\n");
    printf(" Account Number : %s\n", customers[idx].acc_number);
    printf(" Deposited      : +%.2f\n", amount);
    printf(" Updated Balance: %.2f\n", customers[idx].balance);
    printf("==========================================\n");
}

void withdraw_money(Customer customers[], int count) {
    printf("\n--- Withdraw Money ---\n");
    int idx = authenticate_customer(customers, count);
    if (idx == -1) return;

    char input[64];
    double amount = 0.0;

    printf("Current Balance: %.2f\n", customers[idx].balance);
    printf("Enter Withdrawal Amount: ");
    if (!fgets(input, sizeof(input), stdin)) return;

    if (sscanf(input, "%lf", &amount) != 1 || amount <= 0.0) {
        printf("\n[!] Invalid amount. Withdrawal must be greater than 0.\n");
        return;
    }

    if (amount > customers[idx].balance) {
        printf("\n[!] Insufficient funds! Available balance: %.2f\n", customers[idx].balance);
        return;
    }

    customers[idx].balance -= amount;
    save_accounts(customers, count);
    record_transaction(customers[idx].acc_number, "WITHDRAW", amount, customers[idx].balance);

    printf("\n==========================================\n");
    printf("          WITHDRAWAL SUCCESSFUL!          \n");
    printf("==========================================\n");
    printf(" Account Number : %s\n", customers[idx].acc_number);
    printf(" Withdrawn      : -%.2f\n", amount);
    printf(" Updated Balance: %.2f\n", customers[idx].balance);
    printf("==========================================\n");
}

void view_transactions(const Customer customers[], int count) {
    printf("\n--- View Transaction History (Statement) ---\n");
    int idx = authenticate_customer(customers, count);
    if (idx == -1) return;

    FILE *fp = fopen(TXN_FILE, "rb");
    if (!fp) {
        printf("\n[!] No transaction history found yet.\n");
        return;
    }

    Transaction txn;
    int found = 0;

    printf("\n===========================================================================\n");
    printf(" STATEMENT FOR: %s (%s)\n", customers[idx].name, customers[idx].acc_number);
    printf("===========================================================================\n");
    printf("%-20s | %-10s | %12s | %14s\n", "Date & Time", "Type", "Amount", "Balance After");
    printf("---------------------------------------------------------------------------\n");

    while (fread(&txn, sizeof(Transaction), 1, fp) == 1) {
        if (strcmp(txn.acc_number, customers[idx].acc_number) == 0) {
            printf("%-20s | %-10s | %12.2f | %14.2f\n",
                   txn.timestamp, txn.type, txn.amount, txn.balance_after);
            found++;
        }
    }

    fclose(fp);

    if (found == 0) {
        printf(" No deposits or withdrawals recorded for this account yet.\n");
    }
    printf("===========================================================================\n");
    printf("Current Balance: %.2f | Total Transactions: %d\n", customers[idx].balance, found);
}
