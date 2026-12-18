/* =============================================================
 * main.c : FactureUnique, multi-utility unified bill generator

 * ============================================================= */
#include <stdio.h>
#include "bill.h"
/* ############################################################
 * PART 4 : START / REMOVE A SERVICE, BILL DISPLAY AND MAIN MENU
 * (Teammate 4)
 * ############################################################ */

/* [x] shows a service that is already in the bill */
char mark(int service)
{
    return is_selected(service) ? 'x' : ' ';
}

/* Prepares one bill: the user chooses the services. */
void new_bill(int account)
{
    int month, year, choice, service;

    if (history_is_full()) {
        printf("  [!] The history is full.\n");
        return;
    }
    month = read_int("Billing month (1-12): ", 1, 12);
    year  = read_int("Billing year: ", 2000, 2100);
    start_bill(account, month, year);

    while (1) {
        printf("\n========== SERVICES ==========\n");
        printf("  1. Electricity         [%c]\n", mark(ELEC));
        printf("  2. Gas                 [%c]\n", mark(GAS));
        printf("  3. Water               [%c]\n", mark(WATER));
        printf("  4. Telephone+Internet  [%c]\n", mark(PHONE));
        printf("  5. Transport           [%c]\n", mark(TRANSPORT));
        printf("  6. Gym                 [%c]\n", mark(GYM));
        printf("  7. Remove a service\n");
        printf("  8. Generate the bill\n");
        printf("  0. Cancel\n");
        choice = read_int("Your choice: ", 0, 8);

        switch (choice) {
            case 0:
                printf("Bill cancelled.\n");
                return;
            case 7:
                service = read_int("Service to remove (1-6): ", 1, 6);
                remove_service(service - 1);
                break;
            case 8:
                if (count_selected() == 0) {
                    printf("  [!] Choose at least one service.\n");
                    break;
                }
                save_bill();
                show_last_bill();
                return;
            default:
                enter_service(choice - 1);
        }
    }
}

int main(void)
{
    int account, choice;
    printf("\033[1;34m");
    printf("  FFFFF   A   CCCCC  TTTTT  U   U  RRRR   EEEEE  K   K\n");
    printf("  F      A A  C        T    U   U  R   R  E      K  K\n");
    printf("  FFFF  AAAAA C        T    U   U  RRRR   EEEE   KKK\n");
    printf("  F     A   A C        T    U   U  R  R   E      K  K\n");
    printf("  F     A   A CCCCC    T     UUU   R   R  EEEEE  K   K\n");
    printf("\033[0m\n");
    printf("=============================================\n");
    printf("   FACTURE UNIQUE - Unified Bill Generator\n");
    printf("=============================================\n");

    account = login();
    while (account != -1) {
        choice = (account == -2) ? 0 : 1;
        while (choice != 0) {
            printf("\n========== MAIN MENU ==========\n");
            printf("  1. New bill\n");
            printf("  2. Bill history\n");
            printf("  0. Log out\n");
            choice = read_int("Your choice: ", 0, 2);
            if (choice == 1)
                new_bill(account);
            else if (choice == 2)
                show_history(account);
        }
        }
        account = login();
    
    printf("Goodbye!\n");
    return 0;
}
