#ifndef FINANCE_H
#define FINANCE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ─────────────── ANSI Color Codes ─────────────── */
#define RESET       "\033[0m"
#define BOLD        "\033[1m"
#define RED         "\033[1;31m"
#define GREEN       "\033[1;32m"
#define YELLOW      "\033[1;33m"
#define BLUE        "\033[1;34m"
#define MAGENTA     "\033[1;35m"
#define CYAN        "\033[1;36m"
#define WHITE       "\033[1;37m"
#define BG_BLUE     "\033[44m"
#define BG_GREEN    "\033[42m"
#define BG_RED      "\033[41m"

/* ─────────────── Constants ─────────────── */
#define MAX_TRANSACTIONS    500
#define MAX_DESC_LEN         64
#define MAX_CATEGORY_LEN     32
#define MAX_DATE_LEN         12
#define DATA_FILE           "data/transactions.dat"
#define BUDGET_FILE         "data/budgets.dat"
#define AUTH_FILE           "data/auth.dat"
#define MAX_CATEGORIES       8

/* ─────────────── Enums ─────────────── */
typedef enum {
    INCOME  = 1,
    EXPENSE = 2
} TransactionType;

/* ─────────────── Structs ─────────────── */
typedef struct {
    int             id;
    TransactionType type;
    float           amount;
    char            description[MAX_DESC_LEN];
    char            category[MAX_CATEGORY_LEN];
    char            date[MAX_DATE_LEN];   /* DD-MM-YYYY */
    int             month;
    int             year;
} Transaction;

typedef struct {
    char  category[MAX_CATEGORY_LEN];
    float limit;
    int   month;
    int   year;
} Budget;

/* ─────────────── Globals (extern) ─────────────── */
extern Transaction transactions[MAX_TRANSACTIONS];
extern int         transaction_count;
extern Budget      budgets[MAX_CATEGORIES];
extern int         budget_count;

/* ─────────────── Categories ─────────────── */
extern const char *CATEGORIES[MAX_CATEGORIES];

/* ─────────────── Function Prototypes ─────────────── */

/* auth.c */
int  auth_setup(void);
int  auth_login(void);

/* transaction.c */
void add_transaction(void);
void view_transactions(void);
void delete_transaction(void);
void search_transactions(void);

/* budget.c */
void set_budget(void);
void check_budget_alerts(void);
void view_budgets(void);

/* report.c */
void monthly_report(void);
void category_report(void);
void yearly_summary(void);
void spending_trend(void);

/* file_io.c */
void load_data(void);
void save_data(void);

/* ui.c */
void print_banner(void);
void print_menu(void);
void print_line(char ch, int len);
void clear_screen(void);
void pause_screen(void);
int  get_int_input(const char *prompt, int min, int max);
float get_float_input(const char *prompt);
void get_string_input(const char *prompt, char *buf, int max_len);
void print_table_header(void);
void print_transaction_row(const Transaction *t);

#endif /* FINANCE_H */
