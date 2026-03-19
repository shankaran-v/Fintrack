#include "../include/finance.h"

/* ── Set a budget limit for a category/month ── */
void set_budget(void) {
    clear_screen();
    printf(BOLD CYAN "\n  ╔══════════════════════════════════════╗\n");
    printf("  ║          SET BUDGET LIMIT            ║\n");
    printf("  ╚══════════════════════════════════════╝\n" RESET);

    char cat[MAX_CATEGORY_LEN];
    printf(CYAN "\n  ┌─── Choose Category ──────────────────┐\n" RESET);
    for (int i = 0; i < MAX_CATEGORIES; i++)
        printf(CYAN "  │  " BOLD WHITE "%d." RESET " %-28s" CYAN "│\n" RESET,
               i + 1, CATEGORIES[i]);
    printf(CYAN "  └──────────────────────────────────────┘\n" RESET);
    int c = get_int_input(BOLD "  Choose [1-8]: " RESET, 1, MAX_CATEGORIES);
    strcpy(cat, CATEGORIES[c - 1]);

    int m = get_int_input(BOLD "  Month [1-12]: " RESET, 1, 12);
    int y = get_int_input(BOLD "  Year [2000-2099]: " RESET, 2000, 2099);
    float limit = get_float_input(BOLD "  Budget Limit (₹): " RESET);

    /* Update existing or add new */
    for (int i = 0; i < budget_count; i++) {
        if (strcmp(budgets[i].category, cat) == 0 &&
            budgets[i].month == m && budgets[i].year == y) {
            budgets[i].limit = limit;
            save_data();
            printf(GREEN "\n  ✔  Budget updated for %s (%02d/%04d): ₹%.2f\n" RESET,
                   cat, m, y, limit);
            pause_screen();
            return;
        }
    }

    if (budget_count >= MAX_CATEGORIES) {
        printf(RED "  ⚠  Budget slots full.\n" RESET);
        pause_screen();
        return;
    }
    strcpy(budgets[budget_count].category, cat);
    budgets[budget_count].limit = limit;
    budgets[budget_count].month = m;
    budgets[budget_count].year  = y;
    budget_count++;
    save_data();
    printf(GREEN "\n  ✔  Budget set for %s (%02d/%04d): ₹%.2f\n" RESET,
           cat, m, y, limit);
    pause_screen();
}

/* ── Check if any category is over budget ── */
void check_budget_alerts(void) {
    if (budget_count == 0) return;

    int alerted = 0;
    for (int b = 0; b < budget_count; b++) {
        float spent = 0;
        for (int i = 0; i < transaction_count; i++) {
            if (transactions[i].type == EXPENSE &&
                strcmp(transactions[i].category, budgets[b].category) == 0 &&
                transactions[i].month == budgets[b].month &&
                transactions[i].year  == budgets[b].year) {
                spent += transactions[i].amount;
            }
        }
        float pct = (budgets[b].limit > 0) ? (spent / budgets[b].limit * 100.0f) : 0;

        if (pct >= 100.0f) {
            printf(BG_RED BOLD "\n  🚨 ALERT: %s budget EXCEEDED! "
                   "Spent ₹%.2f / Limit ₹%.2f (%.0f%%)\n" RESET,
                   budgets[b].category, spent, budgets[b].limit, pct);
            alerted++;
        } else if (pct >= 80.0f) {
            printf(YELLOW "\n  ⚠  WARNING: %s at %.0f%% of budget "
                   "(₹%.2f / ₹%.2f)\n" RESET,
                   budgets[b].category, pct, spent, budgets[b].limit);
            alerted++;
        }
    }
    if (alerted == 0) {
        printf(GREEN "  ✔  All budgets within limits.\n" RESET);
    }
}

/* ── Display budgets with progress bars ── */
void view_budgets(void) {
    clear_screen();
    printf(BOLD CYAN "\n  ╔══════════════════════════════════════╗\n");
    printf("  ║       BUDGETS & SPENDING STATUS      ║\n");
    printf("  ╚══════════════════════════════════════╝\n" RESET);

    if (budget_count == 0) {
        printf(YELLOW "\n  No budgets set. Use option 5 to set one.\n" RESET);
        pause_screen();
        return;
    }

    for (int b = 0; b < budget_count; b++) {
        float spent = 0;
        for (int i = 0; i < transaction_count; i++) {
            if (transactions[i].type == EXPENSE &&
                strcmp(transactions[i].category, budgets[b].category) == 0 &&
                transactions[i].month == budgets[b].month &&
                transactions[i].year  == budgets[b].year) {
                spent += transactions[i].amount;
            }
        }
        float pct = (budgets[b].limit > 0) ? (spent / budgets[b].limit * 100.0f) : 0;
        if (pct > 100.0f) pct = 100.0f;

        printf(BOLD "\n  %-14s %02d/%04d  ₹%.2f / ₹%.2f\n" RESET,
               budgets[b].category,
               budgets[b].month, budgets[b].year,
               spent, budgets[b].limit);

        /* ASCII progress bar (30 chars wide) */
        int filled = (int)(pct * 30 / 100);
        printf("  [");
        const char *bar_color = (pct >= 100.0f) ? RED :
                                 (pct >= 80.0f)  ? YELLOW : GREEN;
        printf("%s", bar_color);
        for (int k = 0; k < 30; k++)
            printf(k < filled ? "█" : "░");
        printf(RESET "] %s%.0f%%\n" RESET,
               bar_color, (budgets[b].limit > 0)
               ? (spent / budgets[b].limit * 100.0f) : 0.0f);
    }
    pause_screen();
}
