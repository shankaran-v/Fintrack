#include "../include/finance.h"

/* ── Clear terminal screen ── */
void clear_screen(void) {
    printf("\033[2J\033[H");
}

/* ── Print a horizontal line ── */
void print_line(char ch, int len) {
    for (int i = 0; i < len; i++) putchar(ch);
    putchar('\n');
}

/* ── Press Enter to continue ── */
void pause_screen(void) {
    printf("\n" YELLOW "  Press ENTER to continue..." RESET);
    while (getchar() != '\n');
    getchar();
}

/* ── Big banner ── */
void print_banner(void) {
    clear_screen();
    printf(CYAN);
    print_line('=', 60);
    printf("  ██████╗ ███████╗██████╗ ███████╗ ██████╗ ███╗   ██╗\n");
    printf("  ██╔══██╗██╔════╝██╔══██╗██╔════╝██╔═══██╗████╗  ██║\n");
    printf("  ██████╔╝█████╗  ██████╔╝███████╗██║   ██║██╔██╗ ██║\n");
    printf("  ██╔═══╝ ██╔══╝  ██╔══██╗╚════██║██║   ██║██║╚██╗██║\n");
    printf("  ██║     ███████╗██║  ██║███████║╚██████╔╝██║ ╚████║\n");
    printf("  ╚═╝     ╚══════╝╚═╝  ╚═╝╚══════╝ ╚═════╝ ╚═╝  ╚═══╝\n");
    print_line('=', 60);
    printf(RESET);
    printf(BOLD "       💰  Personal Finance Tracker & Analyzer  💰\n" RESET);
    print_line('-', 60);
}

/* ── Main menu ── */
void print_menu(void) {
    printf("\n" BOLD WHITE "  ╔══════════════════════════════════════╗\n");
    printf("  ║           MAIN MENU                  ║\n");
    printf("  ╠══════════════════════════════════════╣\n");
    printf("  ║  " GREEN "1." WHITE " Add Transaction               ║\n");
    printf("  ║  " GREEN "2." WHITE " View All Transactions         ║\n");
    printf("  ║  " GREEN "3." WHITE " Search Transactions           ║\n");
    printf("  ║  " GREEN "4." WHITE " Delete Transaction            ║\n");
    printf("  ╠══════════════════════════════════════╣\n");
    printf("  ║  " CYAN "5." WHITE " Set Budget Limit              ║\n");
    printf("  ║  " CYAN "6." WHITE " View Budgets & Alerts         ║\n");
    printf("  ╠══════════════════════════════════════╣\n");
    printf("  ║  " MAGENTA "7." WHITE " Monthly Report                ║\n");
    printf("  ║  " MAGENTA "8." WHITE " Category-Wise Report          ║\n");
    printf("  ║  " MAGENTA "9." WHITE " Yearly Summary                ║\n");
    printf("  ║  " MAGENTA "10." WHITE " Spending Trend (6 Months)    ║\n");
    printf("  ╠══════════════════════════════════════╣\n");
    printf("  ║  " RED "0." WHITE " Exit                          ║\n");
    printf("  ╚══════════════════════════════════════╝\n" RESET);
}

/* ── Transaction table header ── */
void print_table_header(void) {
    printf(BOLD CYAN);
    printf("  %-5s %-10s %-10s %-18s %-14s %-8s\n",
           "ID", "Date", "Type", "Description", "Category", "Amount");
    print_line('-', 72);
    printf(RESET);
}

/* ── One row for a transaction ── */
void print_transaction_row(const Transaction *t) {
    const char *type_color = (t->type == INCOME) ? GREEN : RED;
    const char *type_str   = (t->type == INCOME) ? "INCOME" : "EXPENSE";

    printf("  %-5d %-10s %s%-10s" RESET " %-18s %-14s " BOLD "%s%.2f" RESET "\n",
           t->id,
           t->date,
           type_color, type_str,
           t->description,
           t->category,
           type_color,
           t->amount);
}

/* ── Integer input with validation ── */
int get_int_input(const char *prompt, int min, int max) {
    int val;
    char buf[32];
    while (1) {
        printf("%s", prompt);
        if (fgets(buf, sizeof(buf), stdin)) {
            if (sscanf(buf, "%d", &val) == 1 && val >= min && val <= max)
                return val;
        }
        printf(RED "  ⚠  Invalid input. Enter a number between %d and %d.\n" RESET, min, max);
    }
}

/* ── Float input ── */
float get_float_input(const char *prompt) {
    float val;
    char buf[32];
    while (1) {
        printf("%s", prompt);
        if (fgets(buf, sizeof(buf), stdin)) {
            if (sscanf(buf, "%f", &val) == 1 && val > 0)
                return val;
        }
        printf(RED "  ⚠  Invalid amount. Enter a positive number.\n" RESET);
    }
}

/* ── String input ── */
void get_string_input(const char *prompt, char *buf, int max_len) {
    printf("%s", prompt);
    if (fgets(buf, max_len, stdin)) {
        buf[strcspn(buf, "\n")] = '\0';
    }
}
