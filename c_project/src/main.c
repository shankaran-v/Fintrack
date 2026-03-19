#include "../include/finance.h"

int main(void) {
    /* ensure data directory exists */
    system("mkdir -p data");

    /* Load saved data */
    load_data();

    /* Authentication */
    print_banner();
    if (!auth_login()) return 1;

    /* Budget alerts on startup */
    printf(CYAN "\n  Checking budget status...\n" RESET);
    check_budget_alerts();

    /* Main loop */
    int choice;
    do {
        print_banner();
        print_menu();
        choice = get_int_input(BOLD "\n  Enter choice: " RESET, 0, 10);

        switch (choice) {
            case 1:  add_transaction();    break;
            case 2:  view_transactions();  break;
            case 3:  search_transactions();break;
            case 4:  delete_transaction(); break;
            case 5:  set_budget();         break;
            case 6:  view_budgets();       break;
            case 7:  monthly_report();     break;
            case 8:  category_report();    break;
            case 9:  yearly_summary();     break;
            case 10: spending_trend();     break;
            case 0:
                clear_screen();
                printf(CYAN "\n  Thank you for using Personal Finance Tracker!\n");
                printf("  Your data has been saved. Goodbye! 👋\n\n" RESET);
                save_data();
                break;
            default:
                printf(RED "  ⚠  Invalid option.\n" RESET);
        }
    } while (choice != 0);

    return 0;
}
