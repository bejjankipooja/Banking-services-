#include "bank.h"

int read_line_safe(char *buf, size_t size) {
    if (!fgets(buf, (int)size, stdin)) {
        return 0;
    }
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    } else {
        /* Flush leftover characters so they don't bleed into the next prompt */
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* discard */
        }
    }
    return 1;
}

int is_all_digits(const char *str) {
    if (!str || *str == '\0') return 0;
    for (size_t i = 0; str[i] != '\0'; i++) {
        if (!isdigit((unsigned char)str[i])) return 0;
    }
    return 1;
}

int is_valid_date(const char *dob) {
    if (!dob || strlen(dob) != 10) return 0;
    if (dob[2] != '/' || dob[5] != '/') return 0;

    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (!isdigit((unsigned char)dob[i])) return 0;
    }

    int day = atoi(dob);
    int month = atoi(dob + 3);
    int year = atoi(dob + 6);

    if (year < 1900 || year > 2026) return 0;
    if (month < 1 || month > 12) return 0;

    int days_in_month[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    int is_leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    if (is_leap) days_in_month[1] = 29;

    if (day < 1 || day > days_in_month[month - 1]) return 0;
    return 1;
}
