/*
 * CalcInterest-X : Simple & Compound Interest Calculator with Rate Change Analysis
 * BCA Mini Project - Uttaranchal School of Computing Sciences
 * Compile : gcc calcinterest_x.c -o calcinterest_x -lm
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SCENARIOS 10
#define MAX_RATE      100.0

/* ---------- common helper functions ---------- */
void printLine(char ch, int n)
{
    int i;
    for (i = 0; i < n; i++)
        putchar(ch);
    putchar('\n');
}

/* Reads a number; asks again if it is not numeric or outside min..max */
double readNumber(const char *prompt, double min, double max)
{
    char buf[64], *end;
    double v;
    while (1) {
        printf("%s", prompt);
        if (fgets(buf, sizeof buf, stdin) == NULL)
            exit(0);
        v = strtod(buf, &end);
        if (end == buf || (*end != '\n' && *end != '\0'))
            printf("  Invalid input! Please enter a number.\n");
        else if (v < min || v > max)
            printf("  Value must be between %g and %g.\n", min, max);
        else
            return v;
    }
}

/* Reads principal, rate and time using pointers */
void readInputs(double *p, double *r, double *t)
{
    *p = readNumber("Enter Principal amount (Rs.)    : ", 0.01, 1e12);
    *r = readNumber("Enter Rate of interest (% p.a.) : ", 0.01, MAX_RATE);
    *t = readNumber("Enter Time (in years)           : ", 0.01, 100);
}

/* Asks the compounding frequency and returns n = 1, 2, 4 or 12 */
int readFrequency(void)
{
    int n[] = {1, 2, 4, 12}, c;
    printf("\nCompounding frequency:\n");
    printf("  1. Yearly      2. Half-yearly\n");
    printf("  3. Quarterly   4. Monthly\n");
    c = (int)readNumber("Choose (1-4): ", 1, 4);
    return n[c - 1];
}

/* ---------- calculation functions ---------- */
double simpleInterest(double p, double r, double t)
{
    return (p * r * t) / 100.0;
}

double compoundAmount(double p, double r, double t, int n)
{
    return p * pow(1.0 + r / (100.0 * n), n * t);
}

/* Interest for the chosen type (1 = simple, 2 = compound) */
double interestFor(int type, double p, double r, double t, int n)
{
    if (type == 1)
        return simpleInterest(p, r, t);
    return compoundAmount(p, r, t, n) - p;
}

/* ---------- menu options ---------- */
void showMenu(void)
{
    printf("\n");
    printLine('=', 54);
    printf("   CalcInterest-X : Interest Calculator (BCA Project)\n");
    printLine('=', 54);
    printf("\n------------------- MENU -------------------\n");
    printf("1. Calculate Simple Interest\n");
    printf("2. Calculate Compound Interest\n");
    printf("3. Compare Simple vs Compound Interest\n");
    printf("4. Rate Change Analysis (What-if)\n");
    printf("5. Exit\n");
    printLine('-', 44);
}

void optionSimple(void)
{
    double p, r, t, si;
    printf("\n--- SIMPLE INTEREST ---\n");
    readInputs(&p, &r, &t);
    si = simpleInterest(p, r, t);
    printf("\nSimple Interest : Rs. %.2f\n", si);
    printf("Total Amount    : Rs. %.2f\n", p + si);
}

void optionCompound(void)
{
    double p, r, t, a;
    int n;
    printf("\n--- COMPOUND INTEREST ---\n");
    readInputs(&p, &r, &t);
    n = readFrequency();
    a = compoundAmount(p, r, t, n);
    printf("\nCompound Interest : Rs. %.2f\n", a - p);
    printf("Total Amount      : Rs. %.2f\n", a);
}

void optionCompare(void)
{
    double p, r, t, si, a;
    int n;
    printf("\n--- COMPARE SIMPLE vs COMPOUND INTEREST ---\n");
    readInputs(&p, &r, &t);
    n = readFrequency();
    si = simpleInterest(p, r, t);
    a = compoundAmount(p, r, t, n);
    printf("\n================ COMPARISON ================\n");
    printf("                     Simple        Compound\n");
    printLine('-', 44);
    printf("Interest        Rs. %9.2f   Rs. %9.2f\n", si, a - p);
    printf("Total Amount    Rs. %9.2f   Rs. %9.2f\n", p + si, a);
    printLine('-', 44);
    printf("Difference (CI - SI) : Rs. %.2f\n", (a - p) - si);
    printLine('=', 44);
}

/* What-if analysis: shows the effect of increasing the rate */
void optionRateChange(void)
{
    double p, r, t, step, rate, base, intr, extra1 = 0;
    int type, n = 1, count, i;

    printf("\n--- RATE CHANGE ANALYSIS (WHAT-IF) ---\n");
    printf("Interest type: 1. Simple   2. Compound\n");
    type = (int)readNumber("Choose (1-2): ", 1, 2);
    readInputs(&p, &r, &t);
    if (type == 2)
        n = readFrequency();
    step  = readNumber("\nIncrease rate by (% points, e.g. 1 or 5): ", 0.01, MAX_RATE);
    count = (int)readNumber("How many scenarios to show (1-10)     : ", 1,
                            MAX_SCENARIOS);

    base = interestFor(type, p, r, t, n);
    printf("\n%s interest on Rs. %.2f for %g year(s)\n",
           type == 1 ? "SIMPLE" : "COMPOUND", p, t);
    printLine('=', 66);
    printf("%-9s%-8s%-13s%-14s%-12s%s\n",
           "Scenario", "Rate", "Interest", "Total", "Extra Int.", "Gain %");
    printLine('-', 66);
    printf("%-9s%-8.2f%-13.2f%-14.2f%-12s%s\n",
           "Current", r, base, p + base, "-", "-");

    for (i = 1; i <= count; i++) {
        rate = r + step * i;
        if (rate > MAX_RATE) {
            printf("(Stopped: rate above %g%% is not allowed)\n", MAX_RATE);
            break;
        }
        intr = interestFor(type, p, rate, t, n);
        printf("+%-8g%-8.2f%-13.2f%-14.2f%-12.2f%.2f\n",
               step * i, rate, intr, p + intr, intr - base,
               (intr - base) * 100.0 / base);
        if (i == 1)
            extra1 = intr - base;
    }
    printLine('=', 66);
    printf("Result: a %g%% higher rate earns Rs. %.2f more interest.\n", step, extra1);
}

/* ---------- main function ---------- */
int main(void)
{
    int choice;
    do {
        showMenu();
        choice = (int)readNumber("Enter your choice: ", 1, 5);
        switch (choice) {
            case 1: optionSimple();     break;
            case 2: optionCompound();   break;
            case 3: optionCompare();    break;
            case 4: optionRateChange(); break;
            default: printf("\nThank you for using CalcInterest-X!\n"); break;
        }
    } while (choice != 5);
    return 0;
}
