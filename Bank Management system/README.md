
# 🏦 Bank Management System in C

A console-based **Bank Management System** written in C that uses structures (`struct`) and binary file handling to permanently store and manage customer bank accounts.

---

## ✨ Features

- **Create Account:** Register a new bank account with an account number, account holder name, and initial balance.
- **Deposit Money:** Add funds to an existing account with instant balance updates.
- **Withdraw Money:** Safely withdraw money with built-in checks to prevent overdrafts.
- **Check Balance:** View account details and current balance using the account number.
- **Persistent Storage:** All data is saved in a binary file (`account.dat`), ensuring records remain intact even after closing the program.

---

## 🛠️ Concepts Used

- **Structures (`struct`):** Grouping customer details (Account Number, Name, Balance).
- **Binary File I/O:** Using `fopen()`, `fwrite()`, `fread()`, `fseek()`, and `fclose()` for permanent storage and in-place record updates.
- **Control Flow & Functions:** Modular code organization using functions, `switch-case`, and `while` loops.

---

## 🚀 How to Run

1. **Clone the repository** (or navigate to the project folder):
   ```bash
   git clone https://github.com/gracykolluri2-cyber/C-programming.git
   cd "C-programming/Bank Management System"
   ```

2. **Compile the C code** using GCC:
   ```bash
   gcc "Bank Management system.c" -o "Bank Management system"
   ```

3. **Run the executable:**
   - **On Windows:**
     ```bash
     ".\Bank Management system.exe"
     ```
   - **On Linux/macOS:**
     ```bash
     "./Bank Management system"
     ```

---

## 📋 Menu Preview

```text
*** Bank Management System ***
1. Create Account
2. Deposit Money
3. Withdraw Money
4. Check Balance
5. Exit
Enter your choice:
```

---

## 📁 Project Structure

```text
Bank Management System/
├── Bank Management system.c   # Main source code
├── account.dat                # Auto-generated binary file storing account records
└── README.md                  # Project documentation
```
