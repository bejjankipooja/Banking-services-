#include "bank.h"

static int equals_ignore_case(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

static void generate_account_number(char *buffer, const Customer customers[], int count) {
    int unique = 0;
    while (!unique) {
        buffer[0] = (char)('1' + (rand() % 9));
        for (int i = 1; i < 16; i++) {
            buffer[i] = (char)('0' + (rand() % 10));
        }
        buffer[16] = '\0';

        unique = 1;
        for (int i = 0; i < count; i++) {
            if (strcmp(customers[i].acc_number, buffer) == 0) {
                unique = 0;
                break;
            }
        }
    }
}

void create_account(Customer customers[], int *count) {
    if (*count >= MAX_CUSTOMERS) {
        printf("\n[!] Maximum customer limit (%d) reached.\n", MAX_CUSTOMERS);
        return;
    }

    Customer c;
    char input[256];

    printf("\n--- Create New Bank Account (Type 0 anytime to cancel) ---\n");

    while (1) {
        printf("Enter Full Name: ");
        if (!read_line_safe(c.name, sizeof(c.name))) return;
        if (strcmp(c.name, "0") == 0) { printf("\n[Info] Account creation cancelled.\n"); return; }
        if (strlen(c.name) >= 2) break;
        printf("[!] Name must be at least 2 characters.\n");
    }

    while (1) {
        printf("Enter Date of Birth (DD/MM/YYYY): ");
        if (!read_line_safe(c.dob, sizeof(c.dob))) return;
        if (strcmp(c.dob, "0") == 0) { printf("\n[Info] Account creation cancelled.\n"); return; }
        if (is_valid_date(c.dob)) break;
        printf("[!] Invalid calendar date. Use valid DD/MM/YYYY (e.g., 14/08/2002).\n");
    }

    while (1) {
        printf("Enter Address: ");
        if (!read_line_safe(c.address, sizeof(c.address))) return;
        if (strcmp(c.address, "0") == 0) { printf("\n[Info] Account creation cancelled.\n"); return; }
        if (strlen(c.address) >= 3) break;
        printf("[!] Address cannot be empty.\n");
    }

    while (1) {
        printf("Enter 10-Digit Phone Number: ");
        if (!read_line_safe(c.phone, sizeof(c.phone))) return;
        if (strcmp(c.phone, "0") == 0) { printf("\n[Info] Account creation cancelled.\n"); return; }
        if (strlen(c.phone) == 10 && is_all_digits(c.phone)) break;
        printf("[!] Phone number must be exactly 10 digits.\n");
    }

    while (1) {
        printf("Enter Email Address: ");
        if (!read_line_safe(c.email, sizeof(c.email))) return;
        if (strcmp(c.email, "0") == 0) { printf("\n[Info] Account creation cancelled.\n"); return; }
        char *at = strchr(c.email, '@');
        char *dot = at ? strchr(at, '.') : NULL;
        if (at && dot && at != c.email && dot[1] != '\0') break;
        printf("[!] Enter a valid email (e.g., user@example.com).\n");
    }

    while (1) {
        printf("Select Account Type (1 = Savings, 2 = Current): ");
        if (!read_line_safe(input, sizeof(input))) return;
        if (strcmp(input, "0") == 0) { printf("\n[Info] Account creation cancelled.\n"); return; }
        if (strcmp(input, "1") == 0 || equals_ignore_case(input, "Savings")) {
            strcpy(c.acc_type, "Savings");
            break;
        } else if (strcmp(input, "2") == 0 || equals_ignore_case(input, "Current")) {
            strcpy(c.acc_type, "Current");
            break;
        }
        printf("[!] Enter 1 for Savings or 2 for Current.\n");
    }

    while (1) {
        printf("Set a 4-Digit Numeric PIN: ");
        if (!read_line_safe(input, sizeof(input))) return;
        if (strcmp(input, "0") == 0) { printf("\n[Info] Account creation cancelled.\n"); return; }
        if (strlen(input) == 4 && is_all_digits(input)) {
            strcpy(c.pin, input);
            break;
        }
        printf("[!] PIN must be exactly 4 digits.\n");
    }

    while (1) {
        printf("Enter Initial Deposit (Minimum %.2f): ", MIN_DEPOSIT);
        if (!read_line_safe(input, sizeof(input))) return;
        if (strcmp(input, "0") == 0) { printf("\n[Info] Account creation cancelled.\n"); return; }
        if (sscanf(input, "%lf", &c.balance) == 1 && c.balance >= MIN_DEPOSIT) {
            break;
        }
        printf("[!] Minimum opening deposit is %.2f.\n", MIN_DEPOSIT);
    }

    generate_account_number(c.acc_number, customers, *count);
    customers[*count] = c;
    (*count)++;
    record_transaction(c.acc_number, "OPENING", c.balance, c.balance);

    printf("\n==========================================\n");
    printf("       ACCOUNT CREATED SUCCESSFULLY!      \n");
    printf("==========================================\n");
    printf(" Account Number : %s\n", c.acc_number);
    printf(" Account Holder : %s\n", c.name);
    printf(" Account Type   : %s\n", c.acc_type);
    printf(" Opening Balance: %.2f\n", c.balance);
    printf("==========================================\n");
}
