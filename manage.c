#include "bank.h"

static int equals_ignore_case(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

static int verify_owner(const Customer customers[], int count) {
    if (count == 0) {
        printf("\n[!] No accounts found in the system.\n");
        return -1;
    }

    char acc_num[32];
    char pin_input[PIN_LEN];

    printf("Enter 16-Digit Account Number (or 0 to cancel): ");
    if (!read_line_safe(acc_num, sizeof(acc_num))) return -1;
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

void update_account(Customer customers[], int count) {
    printf("\n--- Update Customer Details ---\n");
    int idx = verify_owner(customers, count);
    if (idx == -1) return;

    Customer *c = &customers[idx];
    char input[256];
    int field = -1;

    while (1) {
        printf("\nUpdating Account: %s (%s)\n", c->acc_number, c->name);
        printf(" 1. Full Name    [%s]\n", c->name);
        printf(" 2. Date of Birth[%s]\n", c->dob);
        printf(" 3. Address      [%s]\n", c->address);
        printf(" 4. Phone Number [%s]\n", c->phone);
        printf(" 5. Email Address[%s]\n", c->email);
        printf(" 6. Account Type [%s]\n", c->acc_type);
        printf(" 7. Change 4-Digit PIN\n");
        printf(" 0. Done & Save\n");
        printf("Select field to update: ");

        if (!read_line_safe(input, sizeof(input))) return;
        if (sscanf(input, "%d", &field) != 1) {
            printf("[!] Enter a number (0-7).\n");
            continue;
        }

        if (field == 0) break;

        switch (field) {
            case 1:
                printf("Enter New Full Name: ");
                if (read_line_safe(input, sizeof(input))) {
                    if (strlen(input) >= 2) {
                        strncpy(c->name, input, sizeof(c->name) - 1);
                        c->name[sizeof(c->name) - 1] = '\0';
                        printf("[Info] Name updated.\n");
                    } else {
                        printf("[!] Name must be at least 2 characters.\n");
                    }
                }
                break;
            case 2:
                printf("Enter New DOB (DD/MM/YYYY): ");
                if (read_line_safe(input, sizeof(input))) {
                    if (is_valid_date(input)) {
                        strncpy(c->dob, input, sizeof(c->dob) - 1);
                        c->dob[sizeof(c->dob) - 1] = '\0';
                        printf("[Info] Date of Birth updated.\n");
                    } else {
                        printf("[!] Invalid calendar date. Use valid DD/MM/YYYY.\n");
                    }
                }
                break;
            case 3:
                printf("Enter New Address: ");
                if (read_line_safe(input, sizeof(input))) {
                    if (strlen(input) >= 3) {
                        strncpy(c->address, input, sizeof(c->address) - 1);
                        c->address[sizeof(c->address) - 1] = '\0';
                        printf("[Info] Address updated.\n");
                    } else {
                        printf("[!] Address too short.\n");
                    }
                }
                break;
            case 4:
                printf("Enter New 10-Digit Phone Number: ");
                if (read_line_safe(input, sizeof(input))) {
                    if (strlen(input) == 10 && is_all_digits(input)) {
                        strncpy(c->phone, input, sizeof(c->phone) - 1);
                        c->phone[sizeof(c->phone) - 1] = '\0';
                        printf("[Info] Phone number updated.\n");
                    } else {
                        printf("[!] Phone must be exactly 10 digits.\n");
                    }
                }
                break;
            case 5:
                printf("Enter New Email Address: ");
                if (read_line_safe(input, sizeof(input))) {
                    char *at = strchr(input, '@');
                    char *dot = at ? strchr(at, '.') : NULL;
                    if (at && dot && at != input && dot[1] != '\0') {
                        strncpy(c->email, input, sizeof(c->email) - 1);
                        c->email[sizeof(c->email) - 1] = '\0';
                        printf("[Info] Email updated.\n");
                    } else {
                        printf("[!] Invalid email address.\n");
                    }
                }
                break;
            case 6:
                printf("Select New Account Type (1 = Savings, 2 = Current): ");
                if (read_line_safe(input, sizeof(input))) {
                    if (strcmp(input, "1") == 0 || equals_ignore_case(input, "Savings")) {
                        strcpy(c->acc_type, "Savings");
                        printf("[Info] Account type set to Savings.\n");
                    } else if (strcmp(input, "2") == 0 || equals_ignore_case(input, "Current")) {
                        strcpy(c->acc_type, "Current");
                        printf("[Info] Account type set to Current.\n");
                    } else {
                        printf("[!] Enter 1 or 2.\n");
                    }
                }
                break;
            case 7:
                printf("Enter New 4-Digit Numeric PIN: ");
                if (read_line_safe(input, sizeof(input))) {
                    if (strlen(input) == 4 && is_all_digits(input)) {
                        strcpy(c->pin, input);
                        printf("[Info] PIN updated.\n");
                    } else {
                        printf("[!] PIN must be 4 digits.\n");
                    }
                }
                break;
            default:
                printf("[!] Invalid option. Select 0-7.\n");
        }
    }

    if (save_accounts(customers, count)) {
        printf("\n[Success] Customer details saved to %s.\n", DATA_FILE);
    }
}

void delete_account(Customer customers[], int *count) {
    printf("\n--- Delete Bank Account ---\n");
    int idx = verify_owner(customers, *count);
    if (idx == -1) return;

    char confirm[32];
    printf("\n[WARNING] You are about to permanently delete:\n");
    printf(" Account : %s | Holder: %s | Balance: %.2f\n",
           customers[idx].acc_number, customers[idx].name, customers[idx].balance);
    printf("Type YES to confirm deletion (or anything else to cancel): ");
    if (!read_line_safe(confirm, sizeof(confirm))) return;

    if (strcmp(confirm, "YES") != 0) {
        printf("\n[Info] Deletion cancelled.\n");
        return;
    }

    for (int i = idx; i < (*count) - 1; i++) {
        customers[i] = customers[i + 1];
    }
    (*count)--;

    FILE *tmp = fopen("temp.dat", "wb");
    if (!tmp) {
        perror("\n[!] Error creating temp.dat");
        return;
    }
    if (*count > 0) {
        fwrite(customers, sizeof(Customer), (size_t)(*count), tmp);
    }
    fclose(tmp);

    remove(DATA_FILE);
    rename("temp.dat", DATA_FILE);

    printf("\n[Success] Account permanently deleted and %s updated.\n", DATA_FILE);
}
