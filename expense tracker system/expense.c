#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "validation.c"
#include "storage.c"

#define DATE_LEN 11
#define CAT_LEN 20
#define DESC_LEN 50

typedef struct Expense Expense;
typedef struct Income Income;

void addExpense(void);
void viewExpenses(void);
void editExpense(void);
void deleteExpense(void);
void addIncome(void);
void viewIncome(void);
float calculateBalance(float *totalIncome, float *totalExpense);
void showBalance(void);

static Expense gExpList[MAX_RECORDS];
static int gExpCount = 0;
static Income gIncList[MAX_RECORDS];
static int gIncCount = 0;

static void readLine(char *buf, int size){
    if (fgets(buf, size, stdin) == NULL){
        buf[0] = '\0';
        return;
    }
    buf[strcspn(buf, "\n")] = '\0';
}

static void cleanText(char *s){
    for (; *s != '\0'; s++){
        if (*s == '|')
            *s = '-';
    }
}

static int compareByDate(const void *a, const void *b){
    const Expense *x = (const Expense *)a;
    const Expense *y = (const Expense *)b;
    return strcmp(x->date, y->date);
}

static int promptId(const char *label){
    char buf[64];
    char *end;
    long v;
    printf("%s", label);
    readLine(buf, sizeof(buf));
    if (buf[0] == '\0')
        return -1;
    v = strtol(buf, &end, 10);
    if (*end != '\0')
        return -1;
    return (int)v;
}

static int promptDate(char out[], int mode){
    char buf[64];
    while (1){
        if (mode == 0)
            printf("Date (YYYY-MM-DD, press Enter for today): ");
        else
            printf("Date (YYYY-MM-DD, press Enter to keep): ");
        readLine(buf, sizeof(buf));
        if (buf[0] == '\0'){
            if (mode == 0){
                getCurrentDate(out);
                printf("Using today's date: %s\n", out);
                return 1;
            }
            return 0;
        }
        if (validDate(buf)){
            strncpy(out, buf, DATE_LEN - 1);
            out[DATE_LEN - 1] = '\0';
            return 1;
        }
    }
}

static int promptAmount(float *out, int mode){
    char buf[64];
    char *end;
    float v;
    while (1){
        if (mode == 0)
            printf("Amount: ");
        else
            printf("Amount (press Enter to keep): ");
        readLine(buf, sizeof(buf));
        if (buf[0] == '\0'){
            if (mode == 1)
                return 0;
            printf("Amount cannot be empty.\n");
            continue;
        }
        v = (float)strtod(buf, &end);
        if (*end != '\0'){
            printf("Invalid number. Please enter digits only (e.g. 450.50).\n");
            continue;
        }
        if (validAmount(v)){
            *out = v;
            return 1;
        }
    }
}

static int promptCategory(char out[], int mode){
    char buf[64];
    while (1){
        if (mode == 0)
            printf("Category: ");
        else
            printf("Category (press Enter to keep): ");
        readLine(buf, sizeof(buf));
        if (buf[0] == '\0'){
            if (mode == 1)
                return 0;
            printf("Category cannot be empty.\n");
            continue;
        }
        if (validCategory(buf)){
            strncpy(out, buf, CAT_LEN - 1);
            out[CAT_LEN - 1] = '\0';
            return 1;
        }
    }
}

static int promptSource(char out[], int mode){
    char buf[64];
    while (1){
        if (mode == 0)
            printf("Source: ");
        else
            printf("Source (press Enter to keep): ");
        readLine(buf, sizeof(buf));
        if (buf[0] == '\0'){
            if (mode == 1)
                return 0;
            printf("Source cannot be empty.\n");
            continue;
        }
        if (validSource(buf)){
            strncpy(out, buf, CAT_LEN - 1);
            out[CAT_LEN - 1] = '\0';
            return 1;
        }
    }
}

static int promptText(const char *label, char out[], int size, int mode){
    char buf[DESC_LEN + 2];
    while (1){
        if (mode == 0)
            printf("%s: ", label);
        else
            printf("%s (press Enter to keep): ", label);
        readLine(buf, sizeof(buf));
        if (buf[0] == '\0'){
            if (mode == 1)
                return 0;
            printf("%s cannot be empty.\n", label);
            continue;
        }
        cleanText(buf);
        strncpy(out, buf, size - 1);
        out[size - 1] = '\0';
        return 1;
    }
}

static int findById(Expense arr[], int count, int id){
    int i;
    for (i = 0; i < count; i++){
        if (arr[i].id == id)
            return i;
    }
    return -1;
}

void addExpense(void){
    Expense e;
    gExpCount = loadExpenses(gExpList);
    printf("\n--- Add Expense ---\n");
    promptDate(e.date, 0);
    promptAmount(&e.amount, 0);
    promptCategory(e.category, 0);
    promptText("Description", e.description, DESC_LEN, 0);
    e.id = generateID(gExpList, gExpCount);
    if (appendExpense(e))
        printf("Expense added successfully with ID %d.\n", e.id);
    else
        printf("Failed to save the expense.\n");
}

void viewExpenses(void){
    int i;
    float total = 0;
    gExpCount = loadExpenses(gExpList);
    if (gExpCount == 0){
        printf("\nNo expenses recorded yet.\n");
        return;
    }
    qsort(gExpList, gExpCount, sizeof(Expense), compareByDate);
    printf("\n--- Expenses ---\n");
    printf("%-5s %-12s %-15s %10s %s\n", "ID", "Date", "Category", "Amount", "Description");
    printf("-------------------------------------------------------------\n");
    for (i = 0; i < gExpCount; i++){
        printf("%-5d %-12s %-15s %10.2f %s\n", gExpList[i].id, gExpList[i].date, gExpList[i].category, gExpList[i].amount, gExpList[i].description);
        total += gExpList[i].amount;
    }
    printf("-------------------------------------------------------------\n");
    printf("Total expenses: %.2f\n", total);
}

void editExpense(void){
    int id, idx;
    Expense *e;
    viewExpenses();
    if (gExpCount == 0)
        return;
    id = promptId("\nEnter the ID of the expense to edit: ");
    idx = findById(gExpList, gExpCount, id);
    if (idx == -1){
        printf("No expense found with that ID.\n");
        return;
    }
    e = &gExpList[idx];
    printf("\nCurrent values:\n");
    printf("%-5d %-12s %-15s %10.2f %s\n", e->id, e->date, e->category, e->amount, e->description);
    printf("Press Enter to keep a field as it is.\n\n");
    promptDate(e->date, 1);
    promptAmount(&e->amount, 1);
    promptCategory(e->category, 1);
    promptText("Description", e->description, DESC_LEN, 1);
    if (saveExpenses(gExpList, gExpCount))
        printf("Expense updated successfully.\n");
    else
        printf("Failed to save the changes.\n");
}

void deleteExpense(void){
    int id, idx, i;
    char ans[16];
    viewExpenses();
    if (gExpCount == 0)
        return;
    id = promptId("\nEnter the ID of the expense to delete: ");
    idx = findById(gExpList, gExpCount, id);
    if (idx == -1){
        printf("No expense found with that ID.\n");
        return;
    }
    printf("Delete: %-5d %-12s %-15s %10.2f %s\n", gExpList[idx].id, gExpList[idx].date, gExpList[idx].category, gExpList[idx].amount, gExpList[idx].description);
    printf("Are you sure? (y/n): ");
    readLine(ans, sizeof(ans));
    if (ans[0] != 'y' && ans[0] != 'Y'){
        printf("Deletion cancelled.\n");
        return;
    }
    for (i = idx; i < gExpCount - 1; i++)
        gExpList[i] = gExpList[i + 1];
    gExpCount--;
    if (saveExpenses(gExpList, gExpCount))
        printf("Expense deleted successfully.\n");
    else
        printf("Failed to save the changes.\n");
}

void addIncome(void){
    Income inc;
    gIncCount = loadIncome(gIncList);
    printf("\n--- Add Income ---\n");
    promptDate(inc.date, 0);
    promptAmount(&inc.amount, 0);
    promptSource(inc.source, 0);
    promptText("Description", inc.description, DESC_LEN, 0);
    inc.id = generateIncomeID(gIncList, gIncCount);
    if (appendIncome(inc))
        printf("Income added successfully with ID %d.\n", inc.id);
    else
        printf("Failed to save the income.\n");
}

void viewIncome(void){
    int i;
    float total = 0;
    gIncCount = loadIncome(gIncList);
    if (gIncCount == 0){
        printf("\nNo income recorded yet.\n");
        return;
    }
    qsort(gIncList, gIncCount, sizeof(Income), compareByDate);
    printf("\n--- Income ---\n");
    printf("%-5s %-12s %-15s %10s %s\n", "ID", "Date", "Source", "Amount", "Description");
    printf("-------------------------------------------------------------\n");
    for (i = 0; i < gIncCount; i++){
        printf("%-5d %-12s %-15s %10.2f %s\n", gIncList[i].id, gIncList[i].date, gIncList[i].source, gIncList[i].amount, gIncList[i].description);
        total += gIncList[i].amount;
    }
    printf("-------------------------------------------------------------\n");
    printf("Total income: %.2f\n", total);
}

float calculateBalance(float *totalIncome, float *totalExpense){
    int i;
    float inc = 0, exp = 0;
    gIncCount = loadIncome(gIncList);
    gExpCount = loadExpenses(gExpList);
    for (i = 0; i < gIncCount; i++)
        inc += gIncList[i].amount;
    for (i = 0; i < gExpCount; i++)
        exp += gExpList[i].amount;
    if (totalIncome != NULL)
        *totalIncome = inc;
    if (totalExpense != NULL)
        *totalExpense = exp;
    return inc - exp;
}

void showBalance(void){
    float totalIncome, totalExpense, balance;
    balance = calculateBalance(&totalIncome, &totalExpense);
    printf("\n--- Balance ---\n");
    printf("Total income  : %10.2f\n", totalIncome);
    printf("Total expenses: %10.2f\n", totalExpense);
    printf("Balance       : %10.2f\n", balance);
}
