#ifndef BANK_H
#define BANK_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <termios.h>
#include <unistd.h>

#define DATA_FILE "customersDetails.dat"
#define TXN_FILE  "transactions.dat"
#define MIN_DEPOSIT 2000.0
#define ACC_NUM_LEN 17
#define PIN_LEN 5
#define MAX_CUSTOMERS 100

typedef struct {
    char acc_number[ACC_NUM_LEN];
    char name[100];
    char dob[15];
    char address[200];
    char phone[15];
    char email[100];
    char acc_type[20];
    char pin[PIN_LEN];
    double balance;
} Customer;

typedef struct {
    char acc_number[ACC_NUM_LEN];
    char type[15];
    double amount;
    double balance_after;
    char timestamp[30];
} Transaction;

/* Safe input & validation utilities */
int read_line_safe(char *buf, size_t size);
int is_all_digits(const char *str);
int is_valid_date(const char *dob);

/* Core banking operations */
void display_menu(void);
void create_account(Customer customers[], int *count);
int load_accounts(Customer customers[]);
int save_accounts(const Customer customers[], int count);
void get_masked_pin(char *pin_buf, size_t max_len);
int find_account_index(const Customer customers[], int count, const char *acc_num);
void view_single_account(const Customer customers[], int count);
void view_all_accounts(const Customer customers[], int count);
void deposit_money(Customer customers[], int count);
void withdraw_money(Customer customers[], int count);
void record_transaction(const char *acc_num, const char *type, double amount, double balance_after);
void view_transactions(const Customer customers[], int count);
void update_account(Customer customers[], int count);
void delete_account(Customer customers[], int *count);

#endif
