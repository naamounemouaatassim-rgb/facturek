/* =============================================================
 * bill.h : library of the FactureUnique program
 * All tariffs, fees and taxes are constants: change them here.
 * ============================================================= */
#ifndef BILL_H
#define BILL_H

/* ---------- Sizes ---------- */
#define NB_SERVICES   6
#define NB_GYM_PLANS  6
#define NB_BUNDLES    5
#define MAX_ACCOUNTS 20
#define MAX_BILLS   100
#define NAME_LEN     50

#define ELEC       0
#define GAS        1
#define WATER      2
#define PHONE      3
#define TRANSPORT  4
#define GYM        5

/* ---------- Input and validation ---------- */
int    read_int(const char prompt[], int min, int max);
double read_double(const char prompt[], double min, double max);

/* ---------- Accounts ---------- */
int  login(void);                  /* account position, -1 = exit, -2 = failed */


/*CALCULATIONS, METER / PHONE SERVICES AND BILL QUERIES*/

/* ---------- VAT (%) ---------- */
#define VAT_REDUCED     9.0    /* electricity, gas, water          */
#define VAT_NORMAL     19.0    /* telephone and internet           */
#define VAT_TRANSPORT   0.0    /* the PDF gives no transport VAT   */

/* ---------- Electricity (DA/kWh) ---------- */
#define ELEC_LIMIT_1  100.0
#define ELEC_LIMIT_2  300.0
#define ELEC_RATE_1     2.0
#define ELEC_RATE_2     4.0
#define ELEC_RATE_3     6.0
#define ELEC_FIXED    100.0

/* ---------- Gas (DA/m3) ---------- */
#define GAS_LIMIT_1   100.0
#define GAS_LIMIT_2   300.0
#define GAS_RATE_1      1.5
#define GAS_RATE_2      3.0
#define GAS_RATE_3      4.5
#define GAS_FIXED      50.0

/* ---------- Water (DA/m3) ---------- */
#define WATER_LIMIT_1  20.0
#define WATER_LIMIT_2  40.0
#define WATER_RATE_1    6.0
#define WATER_RATE_2   20.0
#define WATER_RATE_3   40.0
#define SANITATION      0.10   /* 10 % of the consumption amount   */
#define WATER_FIXED   100.0

/* ---------- Telephone and Internet (DA) ---------- */
#define PHONE_SUBSCRIPTION 600.0
#define PHONE_INCLUDED     100.0   /* minutes */
#define PHONE_EXTRA          3.0   /* DA per extra minute */
#define NET_4             1000.0
#define NET_8             1500.0
#define NET_20            2500.0

/* ---------- Calculations ---------- */
double tiered_amount(double q, double lim1, double lim2,
                     double r1, double r2, double r3);
double electricity_amount(double kwh);
double gas_amount(double m3);
double water_amount(double m3);
double phone_amount(double minutes);
double internet_amount(int mbps);
double compute_vat(double amount, double rate);

/* ---------- Services and bill queries ---------- */
void enter_service(int service);   /* service: ELEC ... GYM */
int  history_is_full(void);
int  is_selected(int service);
int  count_selected(void);


/*PART 3 : TRANSPORT, GYM AND HISTORY*/

/* ---------- Transport: monthly bundles (DA) ----------
 * order: college student, young <25, adult 25-59, senior 60+ */
#define METRO_PRICES   { 700.0, 1200.0, 1820.0, 1000.0}
#define TRAM_PRICES    { 600.0,  990.0, 1200.0,  800.0}
#define MT_PRICES      {1000.0, 1500.0, 2200.0, 1200.0}
#define BUS_PRICES     {1260.0, 1260.0, 1350.0, 1260.0}
#define UNIQUE_PRICES  {2500.0, 2500.0, 2500.0, 2500.0}

#define MIN_AGE          17    /* no children bundles              */
#define STUDENT_MAX_AGE  28
#define YOUNG_AGE        25    /* young bundle: below this age     */
#define SENIOR_AGE       60

/* ---------- Gym (DA), prices of MA-FITNESS Algeria ----------
 * order: 1 month, 3, 6, 12 months, student month, 8 sessions */
#define GYM_WOMEN  {4000.0, 10500.0, 20000.0, 36000.0, 3500.0, 2500.0}
#define GYM_MEN    {4500.0, 12000.0, 22000.0, 40500.0, 4000.0, 2500.0}
#define GYM_REGISTRATION 500.0   /* paid with the first gym bill only */
#define VAT_GYM           19.0

/* ---------- Transport, gym and history ---------- */
void enter_transport(void);
void enter_gym(void);
void show_history(int account);


/*
 PART 4 : START / REMOVE A SERVICE, BILL DISPLAY AND MAIN MENU*/

/* ---------- Bill state and display ---------- */
void start_bill(int account, int month, int year);
void remove_service(int service);
void save_bill(void);              /* adds the bill to the history */
void show_last_bill(void);
void display_bill(int n);

#endif
