#include "../include/finance.h"

static const char *MONTH_NAMES[] = {
    "", "January","February","March","April","May","June",
    "July","August","September","October","November","December"
};

/* ── Monthly income vs expense report ── */
void monthly_report(void) {
    clear_screen();
    printf(BOLD CYAN "\n  ╔══════════════════════════════════════╗\n");
    printf("  ║          MONTHLY REPORT              ║\n");
    printf("  ╚══════════════════════════════════════╝\n" RESET);

    int m = get_int_input(BOLD "  Month [1-12]: " RESET, 1, 12);
    int y = get_int_input(BOLD "  Year [2000-2099]: " RESET, 2000, 2099);

    float income = 0, expense = 0;
    int   count  = 0;

    printf(BOLD "\n  Transactions for %s %d:\n\n" RESET, MONTH_NAMES[m], y);
    print_table_header();

    for (int i = 0; i < transaction_count; i++) {
        if (transactions[i].month == m && transactions[i].year == y) {
            print_transaction_row(&transactions[i]);
            if (transactions[i].type == INCOME)   income  += transactions[i].amount;
            else                                   expense += transactions[i].amount;
            count++;
        }
    }
    print_line('-', 72);

    if (count == 0) {
        printf(YELLOW "  No records for this month.\n" RESET);
    } else {
        float savings = income - expense;
        float sav_rate = (income > 0) ? (savings / income * 100.0f) : 0.0f;

        printf(GREEN  "\n  Total Income  : ₹%.2f\n" RESET, income);
        printf(RED    "  Total Expense : ₹%.2f\n" RESET, expense);
        printf(savings >= 0 ? GREEN : RED);
        printf("  Net Savings   : ₹%.2f\n" RESET, savings);
        printf(CYAN   "  Savings Rate  : %.1f%%\n" RESET, sav_rate);
        printf(WHITE  "  Transactions  : %d\n" RESET, count);

        /* Simple income vs expense bar */
        printf(BOLD "\n  Income vs Expense:\n" RESET);
        float max_val = income > expense ? income : expense;
        int   i_bar   = (max_val > 0) ? (int)(income  / max_val * 40) : 0;
        int   e_bar   = (max_val > 0) ? (int)(expense / max_val * 40) : 0;
        printf(GREEN "  Income  [");
        for (int k = 0; k < 40; k++) printf(k < i_bar ? "▓" : "░");
        printf("] ₹%.2f\n" RESET, income);
        printf(RED   "  Expense [");
        for (int k = 0; k < 40; k++) printf(k < e_bar ? "▓" : "░");
        printf("] ₹%.2f\n" RESET, expense);
    }
    pause_screen();
}

/* ── Category-wise expense breakdown ── */
void category_report(void) {
    clear_screen();
    printf(BOLD CYAN "\n  ╔══════════════════════════════════════╗\n");
    printf("  ║       CATEGORY-WISE REPORT           ║\n");
    printf("  ╚══════════════════════════════════════╝\n" RESET);

    int m = get_int_input(BOLD "  Month [1-12]: " RESET, 1, 12);
    int y = get_int_input(BOLD "  Year [2000-2099]: " RESET, 2000, 2099);

    float cat_total[MAX_CATEGORIES] = {0};
    float grand = 0;

    for (int i = 0; i < transaction_count; i++) {
        if (transactions[i].type == EXPENSE &&
            transactions[i].month == m &&
            transactions[i].year  == y) {
            for (int c = 0; c < MAX_CATEGORIES; c++) {
                if (strcmp(transactions[i].category, CATEGORIES[c]) == 0) {
                    cat_total[c] += transactions[i].amount;
                    grand        += transactions[i].amount;
                    break;
                }
            }
        }
    }

    if (grand == 0) {
        printf(YELLOW "\n  No expense data for %s %d.\n" RESET, MONTH_NAMES[m], y);
        pause_screen();
        return;
    }

    printf(BOLD "\n  Expense Breakdown for %s %d:\n\n" RESET, MONTH_NAMES[m], y);
    printf(BOLD "  %-14s  %-10s  %-7s  Chart\n" RESET, "Category", "Amount", "%");
    print_line('-', 65);

    /* Sort by amount descending (simple selection sort) */
    int order[MAX_CATEGORIES];
    for (int i = 0; i < MAX_CATEGORIES; i++) order[i] = i;
    for (int i = 0; i < MAX_CATEGORIES - 1; i++)
        for (int j = i + 1; j < MAX_CATEGORIES; j++)
            if (cat_total[order[j]] > cat_total[order[i]]) {
                int tmp = order[i]; order[i] = order[j]; order[j] = tmp;
            }

    const char *colors[] = {RED, YELLOW, CYAN, MAGENTA, GREEN, BLUE, WHITE, RED};
    for (int ci = 0; ci < MAX_CATEGORIES; ci++) {
        int c = order[ci];
        if (cat_total[c] == 0) continue;
        float pct = cat_total[c] / grand * 100.0f;
        int   bar = (int)(pct * 25 / 100.0f);
        printf("  %s%-14s" RESET "  ₹%-9.2f  %5.1f%%  ",
               colors[ci], CATEGORIES[c], cat_total[c], pct);
        printf("%s", colors[ci]);
        for (int k = 0; k < bar; k++) printf("█");
        printf(RESET "\n");
    }
    print_line('-', 65);
    printf(BOLD "  %-14s  ₹%-9.2f  100%%\n" RESET, "TOTAL", grand);
    pause_screen();
}

/* ── Yearly income vs expense summary ── */
void yearly_summary(void) {
    clear_screen();
    printf(BOLD CYAN "\n  ╔══════════════════════════════════════╗\n");
    printf("  ║          YEARLY SUMMARY              ║\n");
    printf("  ╚══════════════════════════════════════╝\n" RESET);

    int y = get_int_input(BOLD "  Year [2000-2099]: " RESET, 2000, 2099);

    float inc[13] = {0}, exp_[13] = {0};
    float total_inc = 0, total_exp = 0;

    for (int i = 0; i < transaction_count; i++) {
        if (transactions[i].year == y) {
            int m = transactions[i].month;
            if (transactions[i].type == INCOME) {
                inc[m] += transactions[i].amount;
                total_inc += transactions[i].amount;
            } else {
                exp_[m] += transactions[i].amount;
                total_exp += transactions[i].amount;
            }
        }
    }

    printf(BOLD "\n  Month-by-Month Summary for %d:\n\n" RESET, y);
    printf(BOLD "  %-12s  %12s  %12s  %12s\n" RESET,
           "Month", "Income", "Expense", "Savings");
    print_line('-', 55);

    for (int m = 1; m <= 12; m++) {
        float sav = inc[m] - exp_[m];
        if (inc[m] == 0 && exp_[m] == 0) continue;
        printf("  %-12s  " GREEN "%12.2f" RESET "  "
               RED "%12.2f" RESET "  %s%12.2f" RESET "\n",
               MONTH_NAMES[m], inc[m], exp_[m],
               sav >= 0 ? GREEN : RED, sav);
    }
    print_line('-', 55);
    float net = total_inc - total_exp;
    printf(BOLD "  %-12s  " GREEN "%12.2f" RESET "  "
           RED "%12.2f" RESET "  %s%12.2f" RESET "\n",
           "TOTAL", total_inc, total_exp,
           net >= 0 ? GREEN : RED, net);
    printf(CYAN "\n  Overall Savings Rate: %.1f%%\n" RESET,
           total_inc > 0 ? (net / total_inc * 100.0f) : 0.0f);
    pause_screen();
}

/* ── 6-month spending trend ── */
void spending_trend(void) {
    clear_screen();
    printf(BOLD CYAN "\n  ╔══════════════════════════════════════╗\n");
    printf("  ║       6-MONTH SPENDING TREND         ║\n");
    printf("  ╚══════════════════════════════════════╝\n" RESET);

    /* find current month/year from latest transaction */
    int cur_m = 1, cur_y = 2024;
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    cur_m = tm->tm_mon + 1;
    cur_y = tm->tm_year + 1900;

    /* collect last 6 months */
    int months[6], years[6];
    for (int i = 5; i >= 0; i--) {
        months[5 - i] = cur_m - i;
        years[5 - i]  = cur_y;
        if (months[5 - i] <= 0) {
            months[5 - i] += 12;
            years[5 - i]--;
        }
    }

    float expense[6] = {0};
    float max_exp = 0;

    for (int i = 0; i < transaction_count; i++) {
        if (transactions[i].type == EXPENSE) {
            for (int k = 0; k < 6; k++) {
                if (transactions[i].month == months[k] &&
                    transactions[i].year  == years[k]) {
                    expense[k] += transactions[i].amount;
                    if (expense[k] > max_exp) max_exp = expense[k];
                    break;
                }
            }
        }
    }

    printf(BOLD "\n  Monthly Expense Trend:\n\n" RESET);

    /* vertical bar chart (height 10 rows) */
    int HEIGHT = 10;
    for (int row = HEIGHT; row >= 1; row--) {
        printf("  %6.0f |", max_exp > 0 ? max_exp * row / HEIGHT : 0);
        for (int k = 0; k < 6; k++) {
            int bar_h = (max_exp > 0) ? (int)(expense[k] / max_exp * HEIGHT) : 0;
            if (bar_h >= row)
                printf(RED "  ████ " RESET);
            else
                printf("       ");
        }
        printf("\n");
    }
    printf("         ");
    print_line('-', 43);
    printf("         ");
    for (int k = 0; k < 6; k++)
        printf(BOLD " %3s/%02d" RESET,
               (months[k] == 1  ? "Jan" : months[k] == 2  ? "Feb" :
                months[k] == 3  ? "Mar" : months[k] == 4  ? "Apr" :
                months[k] == 5  ? "May" : months[k] == 6  ? "Jun" :
                months[k] == 7  ? "Jul" : months[k] == 8  ? "Aug" :
                months[k] == 9  ? "Sep" : months[k] == 10 ? "Oct" :
                months[k] == 11 ? "Nov" : "Dec"),
               years[k] % 100);
    printf("\n\n");
    for (int k = 0; k < 6; k++) {
        printf("  %-9s %d: " RED "₹%.2f\n" RESET,
               MONTH_NAMES[months[k]], years[k], expense[k]);
    }
    pause_screen();
}
