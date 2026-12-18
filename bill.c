#include <stdio.h>
#include <stdlib.h>
#include "bill.h"
/* ---------- Accounts ---------- */
int  nb_accounts = 0;
int  acc_number[MAX_ACCOUNTS];
int  acc_code[MAX_ACCOUNTS];
int  acc_age[MAX_ACCOUNTS];
char acc_name[MAX_ACCOUNTS][NAME_LEN];
char acc_phone[MAX_ACCOUNTS][20];

/* ---------- Bills (history) ----------
 * Position nb_bills is the bill being prepared. It enters the
 * history only when nb_bills is increased by save_bill().     */
int    nb_bills = 0;
int    b_account[MAX_BILLS];
int    b_month[MAX_BILLS];
int    b_year[MAX_BILLS];
int    b_selected[MAX_BILLS][NB_SERVICES];
double b_previous[MAX_BILLS][NB_SERVICES];
double b_current[MAX_BILLS][NB_SERVICES];
double b_consumption[MAX_BILLS][NB_SERVICES];
double b_amount[MAX_BILLS][NB_SERVICES];     /* before tax */
int    b_bundle[MAX_BILLS][NB_BUNDLES];
int    b_category[MAX_BILLS];
int    b_internet[MAX_BILLS];
int    b_gym_plan[MAX_BILLS];
int    b_gym_gender[MAX_BILLS];              /* 0 woman, 1 man */
double b_gym_fee[MAX_BILLS];                 /* registration   */

/* ---------- Constant tables ---------- */
const char service_name[NB_SERVICES][16] =
    {"Electricity", "Gas", "Water", "Phone+Internet", "Transport", "Gym"};

/* =================== INPUT AND VALIDATION =================== */

/* Empties the rest of the line. Returns 1 if it held only spaces. */
int end_of_line(void)
{
    int c, clean = 1;

    do {
        c = getchar();
        if (c != '\n' && c != ' ' && c != '\r' && c != EOF)
            clean = 0;
    } while (c != '\n' && c != EOF);
    return clean;
}

/* Reads a whole number between min and max. */
int read_int(const char prompt[], int min, int max)
{
    int value, r, clean;

    while (1) {
        printf("%s", prompt);
        r = scanf("%d", &value);
        if (r == EOF)
            exit(0);
        clean = end_of_line();
        if (r == 1 && clean && value >= min && value <= max)
            return value;
        printf("  [!] Enter a whole number from %d to %d.\n", min, max);
    }
}

/* Reads a real number between min and max. */
double read_double(const char prompt[], double min, double max)
{
    double value;
    int r, clean;

    while (1) {
        printf("%s", prompt);
        r = scanf("%lf", &value);
        if (r == EOF)
            exit(0);
        clean = end_of_line();
        if (r == 1 && clean && value >= min && value <= max)
            return value;
        printf("  [!] Enter a number from %.0f to %.0f.\n", min, max);
    }
}

/* Algerian mobile number: 10 digits starting with 05, 06 or 07. */
int valid_phone(const char p[])
{
    int i;

    for (i = 0; i < 10; i++)
        if (p[i] < '0' || p[i] > '9')   /* also stops at a short text */
            return 0;
    return p[10] == '\0' && p[0] == '0' &&
           (p[1] == '5' || p[1] == '6' || p[1] == '7');
}

/* ========================= ACCOUNTS ========================= */

/* Logs in an existing account, or creates it if the number is new. */
int login(void)
{
    int number, i, k, tries;
    char phone[20];

    number = read_int("\nAccount number (6 digits, 0 = exit): ", 0, 999999);
    while (number != 0 && number < 100000) {
        printf("  [!] The account number has 6 digits.\n");
        number = read_int("Account number (6 digits, 0 = exit): ", 0, 999999);
    }
    if (number == 0)
        return -1;

    for (i = 0; i < nb_accounts; i++) {
        if (acc_number[i] == number) {
            for (tries = 3; tries > 0; tries--) {
                if (read_int("Secret code (4 digits): ", 1000, 9999)
                        == acc_code[i]) {
                    printf("Welcome back, %s (%s)\n",
                           acc_name[i], acc_phone[i]);
                    return i;
                }
                printf("  [!] Wrong code. Attempts left: %d\n", tries - 1);
            }
            return -2;                   /* login failed */
        }
    }

    if (nb_accounts == MAX_ACCOUNTS) {
        printf("  [!] No more accounts can be created.\n");
        return -2;
    }

    printf("\n--- New account %d ---\n", number);
    i = nb_accounts;
    acc_number[i] = number;

    do {
        printf("Full name: ");
        if (scanf(" %49[^\n]", acc_name[i]) == EOF)
            exit(0);
        end_of_line();
    } while (acc_name[i][0] == '\0');

    while (1) {
        printf("Phone number (05/06/07 + 8 digits): ");
        if (scanf("%19s", phone) == EOF)
            exit(0);
        if (end_of_line() && valid_phone(phone))
            break;
        printf("  [!] Not a valid Algerian mobile number.\n");
    }
    for (k = 0; k <= 10; k++)           /* copy, including the '\0' */
        acc_phone[i][k] = phone[k];

    acc_age[i]  = read_int("Age: ", MIN_AGE, 110);
    acc_code[i] = read_int("Choose a 4-digit code (1000-9999): ", 1000, 9999);
    nb_accounts++;
    printf("Account created.\n");
    return i;
}

/* ############################################################
 * PART 2 : CALCULATIONS, METER / PHONE SERVICES AND BILL QUERIES
 * (Teammate 2)
 * ############################################################ */

/* ======================= CALCULATIONS ======================= */

/* Progressive tariff: each tier applies only to its own units. */
double tiered_amount(double q, double lim1, double lim2,
                     double r1, double r2, double r3)
{
    if (q <= lim1)
        return q * r1;
    if (q <= lim2)
        return lim1 * r1 + (q - lim1) * r2;
    return lim1 * r1 + (lim2 - lim1) * r2 + (q - lim2) * r3;
}

double electricity_amount(double kwh)
{
    return tiered_amount(kwh, ELEC_LIMIT_1, ELEC_LIMIT_2,
                         ELEC_RATE_1, ELEC_RATE_2, ELEC_RATE_3) + ELEC_FIXED;
}

double gas_amount(double m3)
{
    return tiered_amount(m3, GAS_LIMIT_1, GAS_LIMIT_2,
                         GAS_RATE_1, GAS_RATE_2, GAS_RATE_3) + GAS_FIXED;
}

double water_amount(double m3)
{
    double used = tiered_amount(m3, WATER_LIMIT_1, WATER_LIMIT_2,
                                WATER_RATE_1, WATER_RATE_2, WATER_RATE_3);
    return used + used * SANITATION + WATER_FIXED;
}

double phone_amount(double minutes)
{
    if (minutes > PHONE_INCLUDED)
        return PHONE_SUBSCRIPTION + (minutes - PHONE_INCLUDED) * PHONE_EXTRA;
    return PHONE_SUBSCRIPTION;
}

/* 0 = no package, -1 = invalid package */
double internet_amount(int mbps)
{
    switch (mbps) {
        case 0:  return 0;
        case 4:  return NET_4;
        case 8:  return NET_8;
        case 20: return NET_20;
        default: return -1;
    }
}

double compute_vat(double amount, double rate)
{
    return amount * rate / 100.0;
}

double vat_rate(int service)
{
    if (service == PHONE)
        return VAT_NORMAL;
    if (service == TRANSPORT)
        return VAT_TRANSPORT;
    if (service == GYM)
        return VAT_GYM;
    return VAT_REDUCED;
}

/* ================ METER, PHONE AND BILL QUERIES ================ */

/* Electricity, gas and water all work with two meter indices. */
void enter_meter(int service)
{
    double previous, current, used;
    int n = nb_bills;

    printf("\n--- %s ---\n", service_name[service]);
    previous = read_double("Previous index: ", 0, 999999);
    current  = read_double("Current index : ", 0, 999999);
    while (current < previous) {
        printf("  [!] Current index cannot be lower than %.2f\n", previous);
        current = read_double("Current index : ", 0, 999999);
    }
    used = current - previous;

    b_previous[n][service] = previous;
    b_current[n][service] = current;
    b_consumption[n][service] = used;
    if (service == ELEC)
        b_amount[n][service] = electricity_amount(used);
    else if (service == GAS)
        b_amount[n][service] = gas_amount(used);
    else
        b_amount[n][service] = water_amount(used);
    b_selected[n][service] = 1;
}

void enter_phone(void)
{
    int mbps, n = nb_bills;
    double minutes;

    printf("\n--- Telephone + Internet ---\n");
    minutes = read_double("Minutes used: ", 0, 100000);
    do {
        mbps = read_int("Internet package (0 = none, 4, 8, 20 Mbps): ", 0, 20);
        if (internet_amount(mbps) < 0)
            printf("  [!] Invalid internet package.\n");
    } while (internet_amount(mbps) < 0);

    b_consumption[n][PHONE] = minutes;
    b_internet[n] = mbps;
    b_amount[n][PHONE] = phone_amount(minutes) + internet_amount(mbps);
    b_selected[n][PHONE] = 1;
}

void enter_service(int service)
{
    if (service == PHONE)
        enter_phone();
    else if (service == TRANSPORT)
        enter_transport();
    else if (service == GYM)
        enter_gym();
    else
        enter_meter(service);
}

int history_is_full(void)
{
    return nb_bills >= MAX_BILLS;
}

int is_selected(int service)
{
    return b_selected[nb_bills][service];
}

int count_selected(void)
{
    int i, n = 0;

    for (i = 0; i < NB_SERVICES; i++)
        n += b_selected[nb_bills][i];
    return n;
}

/* ############################################################
 * PART 3 : TRANSPORT, GYM AND HISTORY
 * (Teammate 3)
 * ############################################################ */

/* ---------- Constant tables of transport and gym ---------- */
const char bundle_name[NB_BUNDLES][32] =
    {"Metro", "Tramway", "Metro + Tramway", "Urban buses (ETUSA)",
     "Unique (all + cable car)"};

const char category_name[4][20] =
    {"College student", "Young (<25)", "Adult (25-59)", "Senior (60+)"};

const double bundle_price[NB_BUNDLES][4] =
    {METRO_PRICES, TRAM_PRICES, MT_PRICES, BUS_PRICES, UNIQUE_PRICES};

/* which transport modes each bundle covers: metro, tram, bus */
const int covers[NB_BUNDLES][3] =
    {{1,0,0}, {0,1,0}, {1,1,0}, {0,0,1}, {1,1,1}};

const char gym_name[NB_GYM_PLANS][32] =
    {"1 month", "3 months", "6 months", "12 months",
     "Student offer (1 month)", "Pack of 8 sessions"};

const double gym_price[2][NB_GYM_PLANS] = {GYM_WOMEN, GYM_MEN};

/* months of each plan, and 8 for the pack of 8 sessions */
const int gym_quantity[NB_GYM_PLANS] = {1, 3, 6, 12, 1, 8};

/* ========================= TRANSPORT ======================== */

/* Finds the category from the age (and the student certificate). */
int find_category(int age)
{
    if (age >= SENIOR_AGE)
        return 3;
    if (age <= STUDENT_MAX_AGE &&
        read_int("Do you have a college certificate? (1=yes 0=no): ", 0, 1))
        return 0;
    if (age < YOUNG_AGE)
        return 1;
    return 2;
}

/* Returns 1 if a chosen bundle already covers one of the same modes. */
int overlaps(int bundle)
{
    int i, mode;

    for (i = 0; i < NB_BUNDLES; i++)
        if (b_bundle[nb_bills][i])
            for (mode = 0; mode < 3; mode++)
                if (covers[i][mode] && covers[bundle][mode])
                    return 1;
    return 0;
}

/* The transport service has its own menu. */
void enter_transport(void)
{
    int n = nb_bills, cat, choice, i, count;
    double total;

    remove_service(TRANSPORT);          /* start the choice again */
    cat = find_category(acc_age[b_account[n]]);
    b_category[n] = cat;

    do {
        total = 0;
        count = 0;
        printf("\n========== TRANSPORT : monthly bundles ==========\n");
        printf("Your category: %s\n", category_name[cat]);
        for (i = 0; i < NB_BUNDLES; i++) {
            printf("  %d. %-26s %8.2f DA  [%c]\n", i + 1, bundle_name[i],
                   bundle_price[i][cat], b_bundle[n][i] ? 'x' : ' ');
            if (b_bundle[n][i]) {
                total += bundle_price[i][cat];
                count++;
            }
        }
        printf("  0. Finish              (total: %.2f DA)\n", total);
        printf("Choose a bundle to add it, choose it again to remove it.\n");
        choice = read_int("Your choice: ", 0, NB_BUNDLES);

        if (choice != 0) {
            i = choice - 1;
            if (b_bundle[n][i]) {
                b_bundle[n][i] = 0;
                printf("  Bundle removed.\n");
            } else if (overlaps(i)) {
                printf("  [!] A chosen bundle already covers this transport.\n");
            } else {
                b_bundle[n][i] = 1;
                printf("  Bundle added.\n");
            }
        }
    } while (choice != 0);

    b_consumption[n][TRANSPORT] = count;
    b_amount[n][TRANSPORT] = total;
    b_selected[n][TRANSPORT] = (count > 0);
}

/* ============================ GYM =========================== */

/* Returns 1 if this account already has a saved bill with the gym. */
int already_registered(int account)
{
    int n;

    for (n = 0; n < nb_bills; n++)
        if (b_account[n] == account && b_selected[n][GYM])
            return 1;
    return 0;
}

/* The gym has its own menu: one plan per bill. */
void enter_gym(void)
{
    int n = nb_bills, a = b_account[nb_bills];
    int gender, choice, i, student;

    printf("\n=============== GYM ===============\n");
    gender = read_int("Section (0 = women, 1 = men): ", 0, 1);
    for (i = 0; i < NB_GYM_PLANS; i++)
        printf("  %d. %-26s %9.2f DA\n", i + 1, gym_name[i],
               gym_price[gender][i]);
    printf("  0. Back\n");
    printf("Registration: %.2f DA, first time only.\n", GYM_REGISTRATION);

    while (1) {
        choice = read_int("Your plan: ", 0, NB_GYM_PLANS);
        if (choice == 0)
            return;
        if (choice != 5)
            break;
        student = acc_age[a] <= STUDENT_MAX_AGE &&
            read_int("Do you have a college certificate? (1=yes 0=no): ", 0, 1);
        if (student)
            break;
        printf("  [!] This offer is for college students (max age %d).\n",
               STUDENT_MAX_AGE);
    }

    i = choice - 1;
    b_gym_plan[n] = i;
    b_gym_gender[n] = gender;
    b_gym_fee[n] = already_registered(a) ? 0 : GYM_REGISTRATION;
    b_consumption[n][GYM] = gym_quantity[i];
    b_amount[n][GYM] = gym_price[gender][i] + b_gym_fee[n];
    b_selected[n][GYM] = 1;
}

/* =========================== HISTORY ======================== */

/* Lists the bills of one account and can print one of them again. */
void show_history(int account)
{
    int n, s, found = 0, choice;
    double total;

    printf("\n===== BILL HISTORY =====\n");
    for (n = 0; n < nb_bills; n++) {
        if (b_account[n] != account)
            continue;
        total = 0;
        for (s = 0; s < NB_SERVICES; s++)
            if (b_selected[n][s])
                total += b_amount[n][s]
                         + compute_vat(b_amount[n][s], vat_rate(s));
        printf("  Bill #%-3d  period %02d/%d  total %10.2f DA\n",
               n + 1, b_month[n], b_year[n], total);
        found = 1;
    }
    if (!found) {
        printf("  No bill yet.\n");
        return;
    }
    choice = read_int("Bill number to display (0 = back): ", 0, nb_bills);
    if (choice == 0)
        return;
    if (b_account[choice - 1] == account)
        display_bill(choice - 1);
    else
        printf("  [!] This bill is not yours.\n");
}

/* ############################################################
 * PART 4 : START / REMOVE A SERVICE, BILL DISPLAY AND MAIN MENU
 * (Teammate 4)
 * ############################################################ */

/* ========================== BILL STATE ====================== */

/* Clears the position of the new bill. */
void start_bill(int account, int month, int year)
{
    int i;

    b_account[nb_bills] = account;
    b_month[nb_bills] = month;
    b_year[nb_bills] = year;
    for (i = 0; i < NB_SERVICES; i++)
        remove_service(i);
}

void remove_service(int service)
{
    int i;

    b_selected[nb_bills][service] = 0;
    b_amount[nb_bills][service] = 0;
    if (service == TRANSPORT)
        for (i = 0; i < NB_BUNDLES; i++)
            b_bundle[nb_bills][i] = 0;
}

/* =========================== DISPLAY ======================== */

void line(void)
{
    printf("+----------------+-----------+-----------+-------------"
           "+------------+----------+------------+\n");
}

/* Prints the bill stored at position n as a table. */
void display_bill(int n)
{
    int s, i, a = b_account[n];
    double vat, sum_before = 0, sum_vat = 0, extra;

    printf("\n");
    line();
    printf("|%28s%-63s|\n", "", "FACTURE UNIQUE - UNIFIED BILL");
    line();
    printf(" Customer: %s\n", acc_name[a]);
    printf(" Account : %d     Phone: %s     Period: %02d/%d\n",
           acc_number[a], acc_phone[a], b_month[n], b_year[n]);
    line();
    printf("| %-14s | %9s | %9s | %11s | %10s | %8s | %10s |\n",
           "Service", "Previous", "Current", "Consumption",
           "Before tax", "VAT", "Total");
    line();

    for (s = 0; s < NB_SERVICES; s++) {
        if (!b_selected[n][s])
            continue;
        vat = compute_vat(b_amount[n][s], vat_rate(s));
        printf("| %-14s |", service_name[s]);

        if (s == ELEC || s == GAS || s == WATER)
            printf(" %9.2f | %9.2f | %7.2f %-3s |", b_previous[n][s],
                   b_current[n][s], b_consumption[n][s],
                   s == ELEC ? "kWh" : "m3");
        else
            printf(" %9s | %9s | %7.0f %-3s |", "-", "-", b_consumption[n][s],
                   s == PHONE ? "min" : s == TRANSPORT ? "bdl" :
                   b_gym_plan[n] == 5 ? "ses" : "mth");

        printf(" %10.2f | %8.2f | %10.2f |\n",
               b_amount[n][s], vat, b_amount[n][s] + vat);
        sum_before += b_amount[n][s];
        sum_vat += vat;
    }

    line();
    printf("| %-52s | %10.2f | %8.2f | %10.2f |\n", "TOTAL (DA)",
           sum_before, sum_vat, sum_before + sum_vat);
    line();

    if (b_selected[n][PHONE]) {
        extra = phone_amount(b_consumption[n][PHONE]) - PHONE_SUBSCRIPTION;
        printf(" Phone: subscription %.2f + extra minutes %.2f"
               " + internet (%d Mbps) %.2f\n", PHONE_SUBSCRIPTION, extra,
               b_internet[n], internet_amount(b_internet[n]));
    }
    if (b_selected[n][TRANSPORT]) {
        printf(" Transport bundles (%s):\n", category_name[b_category[n]]);
        for (i = 0; i < NB_BUNDLES; i++)
            if (b_bundle[n][i])
                printf("   - %-26s %8.2f DA\n", bundle_name[i],
                       bundle_price[i][b_category[n]]);
    }
    if (b_selected[n][GYM]) {
        printf(" Gym (%s): %s %.2f DA + registration %.2f DA\n",
               b_gym_gender[n] ? "men" : "women", gym_name[b_gym_plan[n]],
               gym_price[b_gym_gender[n]][b_gym_plan[n]], b_gym_fee[n]);
    }
    printf("\n >>> TOTAL TO PAY: %.2f DA <<<\n", sum_before + sum_vat);
}

void save_bill(void)
{
    nb_bills++;
}

void show_last_bill(void)
{
    display_bill(nb_bills - 1);
}
