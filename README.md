# C Banking Management System

A modular, console-based banking management application written in **C11** for Linux/POSIX systems. It simulates core retail banking operations with binary file persistence, masked PIN authentication (`termios`), strict input validation, and timestamped transaction statements.

---

## Features

- **Account Creation & Validation:** Generates unique 16-digit account numbers, enforces a **2,000.00** minimum opening deposit, validates calendar dates (`DD/MM/YYYY` including leap years), 10-digit phone numbers, email addresses, account types (**Savings** / **Current**), and a 4-digit numeric PIN.
- **Masked PIN Security:** Uses POSIX `termios` (`ECHO` disabled) to mask PIN entry (`****`) in the terminal and enforces a 3-attempt lockout on sensitive actions.
- **Account Management:** View single account profiles, list all registered accounts in a formatted table, update customer fields individually, or permanently delete accounts using a safe temporary file swap (`temp.dat`).
- **Deposits & Withdrawals:** Validates transaction amounts against zero/negative inputs and prevents overdrafts.
- **Timestamped Statements:** Logs every opening deposit, deposit, and withdrawal to `transactions.dat` with `YYYY-MM-DD HH:MM:SS` timestamps via `<time.h>`.
- **Binary File Persistence:** Automatically saves and reloads customer records using `customersDetails.dat`.

---

## Project Structure

```text
Banking-services-/
├── include/
│   └── bank.h          # Data structures (Customer, Transaction) & prototypes
├── src/
│   ├── main.c          # Main interactive 10-option menu loop
│   ├── account.c       # Account creation & 16-digit account number generator
│   ├── storage.c       # Binary persistence (customersDetails.dat)
│   ├── view.c          # Masked PIN input & account lookup/table views
│   ├── transaction.c   # Deposits, withdrawals & timestamped statements
│   ├── manage.c        # Customer profile updates & safe account deletion
│   └── utils.c         # Buffer-safe input reading & calendar validation
├── Makefile            # Strict C11 build configuration (-Wall -Wextra -Wpedantic)
├── LICENSE             # MIT License
└── README.md           # Project documentation


gcc
git clone https://github.com
cd Banking-services-
make
./bank

make clean

