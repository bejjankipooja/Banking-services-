#include "bank.h"

void display_menu(void) {
    printf("\n==========================================\n");
    printf("       C BANKING MANAGEMENT SYSTEM        \n");
    printf("==========================================\n");
    printf(" 1. Create New Account\n");
    printf(" 2. Update Customer Details\n");
    printf(" 3. Delete Account\n");
    printf(" 4. View Single Account Details\n");
    printf(" 5. View All Accounts\n");
    printf(" 6. Deposit Money\n");
    printf(" 7. Withdraw Money\n");
    printf(" 8. View Transaction History (Statement)\n");
    printf(" 9. Save Records to Disk\n");
    printf(" 0. Exit\n");
    printf("==========================================\n");
    printf("Enter your choice: ");
}

int main(void) {
    Customer customers[MAX_CUSTOMERS];
    int customer_count = load_accounts(customers);
    char input[32];
    int choice = -1;

    srand((unsigned int)time(NULL));
    printf("\n[Info] Loaded %d existing account(s) from %s.\n", customer_count, DATA_FILE);

    while (1) {
        display_menu();

        if (!fgets(input, sizeof(input), stdin)) {
            break;
        }
        if (sscanf(input, "%d", &choice) != 1) {
            printf("\n[!] Invalid input. Please enter a number (0-9).\n");
            continue;
        }

        switch (choice) {
            case 1:
                create_account(customers, &customer_count);
                if (save_accounts(customers, customer_count)) {
                    printf("[Info] Account saved to %s.\n", DATA_FILE);
                }
                break;
            case 2:
                update_account(customers, customer_count);
                break;
            case 3:
                delete_account(customers, &customer_count);
                break;
            case 4:
                view_single_account(customers, customer_count);
                break;
            case 5:
                view_all_accounts(customers, customer_count);
                break;
            case 6:
                deposit_money(customers, customer_count);
                break;
            case 7:
                withdraw_money(customers, customer_count);
                break;
            case 8:
                view_transactions(customers, customer_count);
                break;
            case 9:
                if (save_accounts(customers, customer_count)) {
                    printf("\n[Success] Saved %d account(s) to %s.\n", customer_count, DATA_FILE);
                }
                break;
            case 0:
                save_accounts(customers, customer_count);
                printf("\n[Info] All records saved. Goodbye!\n");
                return 0;
            default:
                printf("\n[!] Invalid choice. Please select 0-9.\n");
        }
    }
    return 0;
}
