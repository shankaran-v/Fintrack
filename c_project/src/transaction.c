#include "../include/finance.h"

/* ── Get today's date as DD-MM-YYYY ── */
static void get_today(char *buf) {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    sprintf(buf, "%02d-%02d-%04d", tm->tm_mday, tm->tm_mon + 1,
            tm->tm_year + 1900);
}

/* ── Pick a category interactively ── */
static void pick_category(char *out) {
    printf(CYAN "\n  ┌─── Categories ───────────────────┐\n" RESET);
    for (int i = 0; i < MAX_CATEGORIES; i++)
        printf(CYAN "  │  " WHITE BOLD "%d." RESET " %-28s" CYAN "│\n" RESET,
               i + 1, CATEGORIES[i]);
    printf(CYAN "  └──────────────────────────────────┘\n" RESET);
    int ch = get_int_input(BOLD "  Choose category [1-8]: " RESET, 1, MAX_CATEGORIES);
    strcpy(out, CATEGORIES[ch - 1]);
}

/* ─────────────── Add Transaction ─────────────── */
void add_transaction(void) {
    if (transaction_count >= MAX_TRANSACTIONS) {
        printf(RED "  ⚠  Transaction limit reached!\n" RESET);
        pause_screen();
        return;
    }

    clear_screen();
    printf(BOLD CYAN "\n  ╔══════════════════════════════════════╗\n");
    printf("  ║         ADD TRANSACTION              ║\n");
    printf("  ╚══════════════════════════════════════╝\n" RESET);

    Transaction *t = &transactions[transaction_count];
    t->id = transaction_count + 1;

    /* Type */
    printf(BOLD "\n  Transaction Type:\n" RESET);
    printf(GREEN "  1. Income\n" RESET);
    printf(RED   "  2. Expense\n" RESET);
    t->type = (TransactionType)get_int_input(BOLD "  Choose [1-2]: " RESET, 1, 2);

    /* Amount */
    t->amount = get_float_input(BOLD "  Amount (₹): " RESET);

    /* Description */
    /* consume leftover newline */
    get_string_input(BOLD "  Description: " RESET, t->description, MAX_DESC_LEN);
    if (strlen(t->description) == 0) strcpy(t->description, "N/A");

    /* Category */
    pick_category(t->category);

    /* Date */
    char today[MAX_DATE_LEN];
    get_today(today);
    printf(BOLD "  Use today's date? (%s) [y/n]: " RESET, today);
    char ans[4];
    if (!fgets(ans, sizeof(ans), stdin)) ans[0] = 'y';
    if (ans[0] == 'y' || ans[0] == 'Y') {
        strcpy(t->date, today);
    } else {
        get_string_input(BOLD "  Enter date (DD-MM-YYYY): " RESET,
                         t->date, MAX_DATE_LEN);
    }

    /* Parse month/year */
    sscanf(t->date, "%*d-%d-%d", &t->month, &t->year);

    transaction_count++;
    save_data();

    printf(GREEN "\n  ✔  Transaction #%d added successfully!\n" RESET, t->id);

    /* Budget check after adding expense */
    if (t->type == EXPENSE)
        check_budget_alerts();

    pause_screen();
}

/* ─────────────── View All Transactions ─────────────── */
void view_transactions(void) {
    clear_screen();
    printf(BOLD CYAN "\n  ╔══════════════════════════════════════╗\n");
    printf("  ║         ALL TRANSACTIONS             ║\n");
    printf("  ╚══════════════════════════════════════╝\n" RESET);

    if (transaction_count == 0) {
        printf(YELLOW "\n  No transactions found.\n" RESET);
        pause_screen();
        return;
    }

    printf("\n");
    print_table_header();
    for (int i = 0; i < transaction_count; i++)
        print_transaction_row(&transactions[i]);
    print_line('-', 72);

    /* Totals */
    float total_income = 0, total_expense = 0;
    for (int i = 0; i < transaction_count; i++) {
        if (transactions[i].type == INCOME)   total_income   += transactions[i].amount;
        else                                   total_expense  += transactions[i].amount;
    }
    float balance = total_income - total_expense;
    printf(GREEN   "\n  Total Income  : ₹%.2f\n" RESET, total_income);
    printf(RED     "  Total Expense : ₹%.2f\n" RESET, total_expense);
    printf(balance >= 0 ? GREEN : RED);
    printf("  Net Balance   : ₹%.2f\n" RESET, balance);

    pause_screen();
}

/* ─────────────── Search Transactions ─────────────── */
void search_transactions(void) {
    clear_screen();
    printf(BOLD CYAN "\n  ╔══════════════════════════════════════╗\n");
    printf("  ║         SEARCH TRANSACTIONS          ║\n");
    printf("  ╚══════════════════════════════════════╝\n" RESET);

    printf(BOLD "\n  Search by:\n" RESET);
    printf("  1. Description keyword\n");
    printf("  2. Category\n");
    printf("  3. Month & Year\n");
    printf("  4. Amount range\n");
    int opt = get_int_input(BOLD "  Choose [1-4]: " RESET, 1, 4);

    int found = 0;
    printf("\n");
    print_table_header();

    if (opt == 1) {
        char keyword[MAX_DESC_LEN];
        get_string_input(BOLD "  Enter keyword: " RESET, keyword, MAX_DESC_LEN);
        /* convert to lowercase for comparison */
        for (int i = 0; i < transaction_count; i++) {
            char desc_lower[MAX_DESC_LEN];
            strcpy(desc_lower, transactions[i].description);
            for (int j = 0; desc_lower[j]; j++)
                desc_lower[j] = (char)((desc_lower[j] >= 'A' && desc_lower[j] <= 'Z')
                                 ? desc_lower[j] + 32 : desc_lower[j]);
            char kw_lower[MAX_DESC_LEN];
            strcpy(kw_lower, keyword);
            for (int j = 0; kw_lower[j]; j++)
                kw_lower[j] = (char)((kw_lower[j] >= 'A' && kw_lower[j] <= 'Z')
                               ? kw_lower[j] + 32 : kw_lower[j]);
            if (strstr(desc_lower, kw_lower)) {
                print_transaction_row(&transactions[i]);
                found++;
            }
        }
    } else if (opt == 2) {
        pick_category(transactions[0].category); /* reuse picker to get name */
        char cat[MAX_CATEGORY_LEN];
        pick_category(cat);
        for (int i = 0; i < transaction_count; i++) {
            if (strcmp(transactions[i].category, cat) == 0) {
                print_transaction_row(&transactions[i]);
                found++;
            }
        }
    } else if (opt == 3) {
        int m = get_int_input(BOLD "  Month [1-12]: " RESET, 1, 12);
        int y = get_int_input(BOLD "  Year  [2000-2099]: " RESET, 2000, 2099);
        for (int i = 0; i < transaction_count; i++) {
            if (transactions[i].month == m && transactions[i].year == y) {
                print_transaction_row(&transactions[i]);
                found++;
            }
        }
    } else {
        float lo = get_float_input(BOLD "  Min amount (₹): " RESET);
        float hi = get_float_input(BOLD "  Max amount (₹): " RESET);
        for (int i = 0; i < transaction_count; i++) {
            if (transactions[i].amount >= lo && transactions[i].amount <= hi) {
                print_transaction_row(&transactions[i]);
                found++;
            }
        }
    }

    print_line('-', 72);
    printf(YELLOW "  Found: %d record(s)\n" RESET, found);
    pause_screen();
}

/* ─────────────── Delete Transaction ─────────────── */
void delete_transaction(void) {
    clear_screen();
    printf(BOLD CYAN "\n  ╔══════════════════════════════════════╗\n");
    printf("  ║         DELETE TRANSACTION           ║\n");
    printf("  ╚══════════════════════════════════════╝\n" RESET);

    if (transaction_count == 0) {
        printf(YELLOW "\n  No transactions to delete.\n" RESET);
        pause_screen();
        return;
    }

    /* show IDs */
    printf("\n");
    print_table_header();
    for (int i = 0; i < transaction_count; i++)
        print_transaction_row(&transactions[i]);
    print_line('-', 72);

    int id = get_int_input(BOLD "\n  Enter ID to delete (0 to cancel): " RESET,
                           0, transaction_count);
    if (id == 0) return;

    int idx = -1;
    for (int i = 0; i < transaction_count; i++) {
        if (transactions[i].id == id) { idx = i; break; }
    }

    if (idx == -1) {
        printf(RED "  ⚠  ID not found.\n" RESET);
        pause_screen();
        return;
    }

    /* confirm */
    printf(YELLOW "\n  Delete: " WHITE);
    print_transaction_row(&transactions[idx]);
    printf(RESET);
    printf(RED "  Confirm delete? [y/n]: " RESET);
    char ans[4];
    if (!fgets(ans, sizeof(ans), stdin)) return;
    if (ans[0] != 'y' && ans[0] != 'Y') {
        printf(YELLOW "  Cancelled.\n" RESET);
        pause_screen();
        return;
    }

    /* shift left */
    for (int i = idx; i < transaction_count - 1; i++)
        transactions[i] = transactions[i + 1];
    transaction_count--;
    /* re-number IDs */
    for (int i = 0; i < transaction_count; i++)
        transactions[i].id = i + 1;

    save_data();
    printf(GREEN "\n  ✔  Transaction deleted.\n" RESET);
    pause_screen();
}
