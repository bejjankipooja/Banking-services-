#include "bank.h"

int load_accounts(Customer customers[]) {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) {
        return 0; /* First run: file does not exist yet */
    }

    int count = 0;
    while (count < MAX_CUSTOMERS && fread(&customers[count], sizeof(Customer), 1, fp) == 1) {
        count++;
    }

    fclose(fp);
    return count;
}

int save_accounts(const Customer customers[], int count) {
    FILE *fp = fopen(DATA_FILE, "wb");
    if (!fp) {
        perror("\n[!] Error opening customersDetails.dat for writing");
        return 0;
    }

    if (count > 0) {
        size_t written = fwrite(customers, sizeof(Customer), (size_t)count, fp);
        if (written != (size_t)count) {
            printf("\n[!] Warning: Only %zu of %d records were saved.\n", written, count);
            fclose(fp);
            return 0;
        }
    }

    fclose(fp);
    return 1;
}
