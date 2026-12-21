#include "bank.h"

static void trim_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

void get_masked_pin(char *pin_buf, size_t max_len) {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ECHO | ICANON);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    size_t idx = 0;
    int ch;
    while ((ch = getchar()) != '\n' && ch != '\r' && ch != EOF) {
        if ((ch == 127 || ch == '\b') && idx > 0) {
            idx--;
            printf("\b \b");
            fflush(stdout);
        } else if (isdigit((unsigned char)ch) && idx < max_len - 1) {
            pin_buf[idx++] = (char)ch;
            printf("*");
            fflush(stdout);
        }
    }
    pin_buf[idx] = '\0';
    printf("\n");

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
}

int find_account_index(const Customer customers[], int count, const char *acc_num) {
    for (int i = 0; i < count; i++) {
        if (strcmp(customers[i].acc_number, acc_num) == 0) {
            return i;
        }
    }
    return -1;
}

void view_single_account(const Customer customers[], int count) {
    if (count == 0) {
        printf("\n[!] No accounts found in the system.\n");
        return;
    }

    char acc_num[32];
    char pin_input[PIN_LEN];

    printf("\n--- View Single Account Details ---\n");
    printf("Enter 16-Digit Account Number (or 0 to cancel): ");
    if (!fgets(acc_num, sizeof(acc_num), stdin)) return;
    trim_newline(acc_num);
    if (strcmp(acc_num, "0") == 0) return;

    int idx = find_account_index(customers, count, acc_num);
    if (idx == -1) {
        printf("\n[!] Account number %s not found.\n", acc_num);
        return;
    }

    for (int attempts = 1; attempts <= 3; attempts++) {
        printf("Enter 4-Digit PIN (Attempt %d/3): ", attempts);
        get_masked_pin(pin_input, sizeof(pin_input));

        if (strcmp(customers[idx].pin, pin_input) == 0) {
            const Customer *c = &customers[idx];
            printf("\n==========================================\n");
            printf("           CUSTOMER ACCOUNT DETAILS       \n");
            printf("==========================================\n");
            printf(" Account Number : %s\n", c->acc_number);
            printf(" Full Name      : %s\n", c->name);
            printf(" Date of Birth  : %s\n", c->dob);
            printf(" Address        : %s\n", c->address);
            printf(" Phone Number   : %s\n", c->phone);
            printf(" Email Address  : %s\n", c->email);
            printf(" Account Type   : %s\n", c->acc_type);
            printf(" Current Balance: %.2f\n", c->balance);
            printf("==========================================\n");
            return;
        }
        printf("[!] Incorrect PIN.\n");
    }

    printf("\n[!] Too many failed PIN attempts. Returning to menu.\n");
}

void view_all_accounts(const Customer customers[], int count) {
    if (count == 0) {
        printf("\n[!] No accounts registered yet.\n");
        return;
    }

    printf("\n================================================================================\n");
    printf("%-18s | %-20s | %-8s | %-12s | %10s\n",
           "Account Number", "Customer Name", "Type", "Phone", "Balance");
    printf("--------------------------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-18s | %-20.20s | %-8s | %-12s | %10.2f\n",
               customers[i].acc_number,
               customers[i].name,
               customers[i].acc_type,
               customers[i].phone,
               customers[i].balance);
    }
    printf("================================================================================\n");
    printf("Total Accounts: %d\n", count);
}
