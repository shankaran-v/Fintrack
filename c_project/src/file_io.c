#include "../include/finance.h"

Transaction transactions[MAX_TRANSACTIONS];
int         transaction_count = 0;
Budget      budgets[MAX_CATEGORIES];
int         budget_count = 0;

const char *CATEGORIES[MAX_CATEGORIES] = {
    "Food", "Transport", "Health",
    "Entertainment", "Shopping", "Education",
    "Utilities", "Other"
};

/* ── Load all data from disk ── */
void load_data(void) {
    /* Transactions */
    FILE *f = fopen(DATA_FILE, "rb");
    if (f) {
        fread(&transaction_count, sizeof(int), 1, f);
        if (transaction_count > MAX_TRANSACTIONS) transaction_count = 0;
        fread(transactions, sizeof(Transaction), transaction_count, f);
        fclose(f);
    }

    /* Budgets */
    FILE *b = fopen(BUDGET_FILE, "rb");
    if (b) {
        fread(&budget_count, sizeof(int), 1, b);
        if (budget_count > MAX_CATEGORIES) budget_count = 0;
        fread(budgets, sizeof(Budget), budget_count, b);
        fclose(b);
    }
}

/* ── Save all data to disk ── */
void save_data(void) {
    FILE *f = fopen(DATA_FILE, "wb");
    if (f) {
        fwrite(&transaction_count, sizeof(int), 1, f);
        fwrite(transactions, sizeof(Transaction), transaction_count, f);
        fclose(f);
    }

    FILE *b = fopen(BUDGET_FILE, "wb");
    if (b) {
        fwrite(&budget_count, sizeof(int), 1, b);
        fwrite(budgets, sizeof(Budget), budget_count, b);
        fclose(b);
    }
}
