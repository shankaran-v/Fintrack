# 💰 Personal Finance Tracker & Analyzer
### A Feature-Rich C Language Project with Colored Terminal UI

---

## 📌 Project Overview
A fully functional, command-line Personal Finance Tracker built in C.
It features colored terminal output, persistent file storage, budget alerts,
analytics reports, and PIN-based authentication — all without any external libraries.

---

## ✨ Features

| Feature               | Description                                         |
|-----------------------|-----------------------------------------------------|
| 🔐 PIN Authentication  | 4-digit hashed PIN, 3 login attempts                |
| ➕ Add Transactions    | Income & Expense with categories and date           |
| 📋 View All Records    | Color-coded table with totals                       |
| 🔍 Smart Search        | By keyword, category, month/year, or amount range  |
| 🗑️ Delete Records      | Confirm before delete, auto re-numbers IDs          |
| 💼 Budget Limits       | Set per-category monthly budgets                    |
| 🚨 Budget Alerts       | Warning at 80%, alert at 100% with ASCII progress bar |
| 📊 Monthly Report      | Income vs expense bar chart                        |
| 🥧 Category Report     | Sorted breakdown with inline chart bars            |
| 📅 Yearly Summary      | Month-by-month table for any year                  |
| 📈 6-Month Trend       | ASCII vertical bar chart of expenses               |
| 💾 File Persistence    | Binary file storage, auto-save on every change     |

---

## 🗂️ Project Structure

```
finance_tracker/
├── include/
│   └── finance.h          ← All structs, constants, prototypes
├── src/
│   ├── main.c             ← Entry point & main loop
│   ├── ui.c               ← Colors, menus, input helpers
│   ├── auth.c             ← PIN login & setup
│   ├── file_io.c          ← Save/load binary data
│   ├── transaction.c      ← Add, view, search, delete
│   ├── budget.c           ← Set limits, alerts, progress bars
│   └── report.c           ← Monthly, category, yearly, trend
├── data/                  ← Auto-created at runtime
│   ├── transactions.dat
│   ├── budgets.dat
│   └── auth.dat
├── Makefile
└── README.md
```

---

## 🚀 How to Build & Run

### Prerequisites
- GCC compiler (`gcc --version`)
- Linux / macOS / WSL on Windows

### Compile
```bash
make
```

### Run
```bash
./finance_tracker
```

### Or do both in one command
```bash
make run
```

### Clean build
```bash
make clean
```

---

## 🖥️ First-Time Setup
1. On first launch, you'll be prompted to create a 4-digit PIN.
2. Your PIN is hashed and saved securely in `data/auth.dat`.
3. All transactions and budgets are saved in `data/` folder.

---

## 📸 Sample Usage

```
1. Choose "Add Transaction"
2. Select: Expense → ₹450 → "Dinner" → Food → today's date
3. Set a budget: Food, March 2025 → ₹3000
4. View budget — see progress bar fill as you spend
5. Run Monthly Report to see income vs expense chart
6. Run Category Report to see where money goes
7. Use Spending Trend to view the last 6 months of expenses
```

---

## 🎓 Concepts Used
- Structs & Enums
- File I/O (binary read/write)
- ANSI escape codes (colors, bold, cursor control)
- Modular programming (multiple .c files)
- Dynamic search & filtering
- Hash function (for PIN security)
- ASCII chart generation
- Memory management & array operations

---

## 👨‍💻 Author Notes
This project was designed to be unique — going beyond the typical student/bank/library systems.
It demonstrates real-world C programming skills including UI design, data persistence,
analytics, and security, all within the standard C library.

---
