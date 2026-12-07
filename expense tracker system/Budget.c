#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUD_WARN_PERCENT 80

static struct Budget  budList[MAX_RECORDS];
static struct Expense budExpList[MAX_RECORDS];
static struct Income  budIncList[MAX_RECORDS];
static int budCount = 0;
static int budExpCount = 0;
static int budIncCount = 0;

void setBudget(void);
void checkBudget(char budCat[], char budDate[]);
void showBudget(void);
void showSavings(void);
static int budSameText(const char budA[], const char budB[]);
static void budAskMonth(char budKey[]);
static int budFind(const char budMonth[], const char budCat[]);
static float budSpent(const char budMonth[], const char budCat[]);
static int budDaysLeft(const char budMonth[]);
static void budAlert(const struct Budget *budB, float budSpentAmt);

static int budSameText(const char budA[], const char budB[]){
    int budI = 0;
    while (budA[budI] != '\0' && budB[budI] != '\0'){
        if (tolower((unsigned char)budA[budI]) != tolower((unsigned char)budB[budI]))
            return 0;
        budI++;
    }
    return budA[budI] == budB[budI];
}

static void budAskMonth(char budKey[]){
    char budBuf[64];
    char budToday[11];
    while (1){
        printf("Enter month (YYYY-MM) or press Enter for this month: ");
        readLine(budBuf, sizeof(budBuf));
        if (budBuf[0] == '\0'){
            getCurrentDate(budToday);
            strncpy(budKey, budToday, 7);
            budKey[7] = '\0';
            return;
        }
        if (validMonth(budBuf)){
            strcpy(budKey, budBuf);
            return;
        }
    }
}

static int budFind(const char budMonth[], const char budCat[]){
    int budI;
    for (budI = 0; budI < budCount; budI++){
        if (strcmp(budList[budI].month, budMonth) == 0 && budSameText(budList[budI].category, budCat))
            return budI;
    }
    return -1;
}

static float budSpent(const char budMonth[], const char budCat[]){
    float budSum = 0;
    int budI;
    for (budI = 0; budI < budExpCount; budI++){
        if (strncmp(budExpList[budI].date, budMonth, 7) == 0 && budSameText(budExpList[budI].category, budCat))
            budSum += budExpList[budI].amount;
    }
    return budSum;
}

static int budDaysLeft(const char budMonth[]){
    char budToday[11];
    int budY, budM, budDays;
    getCurrentDate(budToday);
    if (strncmp(budMonth, budToday, 7) < 0)
        return 0;
    sscanf(budMonth, "%d-%d", &budY, &budM);
    budDays = daysInMonth(budM, budY);
    if (strncmp(budMonth, budToday, 7) == 0)
        return budDays - atoi(budToday + 8) + 1;
    return budDays;
}

static void budAlert(const struct Budget *budB, float budSpentAmt){
    float budUsed;
    if (budB->limit <= 0)
        return;
    budUsed = (budSpentAmt / budB->limit) * 100;
    if (budSpentAmt > budB->limit)
        printf("  >> ALERT: Budget exceeded by %.2f (%s, %s)\n", budSpentAmt - budB->limit, budB->category, budB->month);
    else if (budUsed >= BUD_WARN_PERCENT)
        printf("  >> WARNING: %.1f%% of the %s budget for %s is used (%.2f of %.2f)\n", budUsed, budB->category, budB->month, budSpentAmt, budB->limit);
}

void setBudget(void){
    struct Budget budNew;
    char budKey[8];
    int budIdx;
    printf("\n--- Set Monthly Budget ---\n");
    budAskMonth(budKey);
    strcpy(budNew.month, budKey);
    promptCategory(budNew.category, 0);
    promptAmount(&budNew.limit, 0);
    budCount = loadBudget(budList);
    budIdx = budFind(budNew.month, budNew.category);
    if (budIdx != -1){
        budList[budIdx].limit = budNew.limit;
        if (saveBudget(budList, budCount))
            printf("Budget for %s in %s updated to %.2f.\n", budNew.category, budNew.month, budNew.limit);
        else{
            printf("Failed to save the budget.\n");
            return;
        }
    }
    else{
        if (appendBudget(budNew))
            printf("Budget of %.2f set for %s in %s.\n", budNew.limit, budNew.category, budNew.month);
        else{
            printf("Failed to save the budget.\n");
            return;
        }
    }
    checkBudget(budNew.category, budNew.month);
}

void checkBudget(char budCat[], char budDate[]){
    char budMonth[8];
    int budIdx;
    strncpy(budMonth, budDate, 7);
    budMonth[7] = '\0';
    budCount = loadBudget(budList);
    budIdx = budFind(budMonth, budCat);
    if (budIdx == -1)
        return;
    budExpCount = loadExpenses(budExpList);
    budAlert(&budList[budIdx], budSpent(budMonth, budCat));
}

void showBudget(void){
    char budKey[8];
    float budSpentAmt, budRemain, budUsed;
    int budI, budShown = 0, budLeft;
    printf("\n--- Budget Status ---\n");
    budAskMonth(budKey);
    budCount = loadBudget(budList);
    budExpCount = loadExpenses(budExpList);
    budLeft = budDaysLeft(budKey);
    for (budI = 0; budI < budCount; budI++){
        if (strcmp(budList[budI].month, budKey) != 0 || budList[budI].limit <= 0)
            continue;
        if (budShown == 0){
            printf("\n%-15s %10s %10s %10s %8s %10s\n", "Category", "Limit", "Spent", "Remaining", "Used", "Safe/day");
            printf("---------------------------------------------------------------------\n");
        }
        budShown++;
        budSpentAmt = budSpent(budKey, budList[budI].category);
        budRemain = budList[budI].limit - budSpentAmt;
        budUsed = (budSpentAmt / budList[budI].limit) * 100;
        printf("%-15s %10.2f %10.2f %10.2f %7.1f%%", budList[budI].category, budList[budI].limit, budSpentAmt, budRemain, budUsed);
        if (budRemain > 0 && budLeft > 0)
            printf(" %10.2f\n", budRemain / budLeft);
        else
            printf(" %10s\n", "-");
        budAlert(&budList[budI], budSpentAmt);
    }
    if (budShown == 0)
        printf("No budgets set for %s.\n", budKey);
    else
        printf("\nDays left in month: %d\n", budLeft);
}

void showSavings(void){
    char budKey[8];
    float budInc = 0, budExp = 0, budSave;
    int budI;
    printf("\n--- Savings Summary ---\n");
    budAskMonth(budKey);
    budIncCount = loadIncome(budIncList);
    budExpCount = loadExpenses(budExpList);
    for (budI = 0; budI < budIncCount; budI++){
        if (strncmp(budIncList[budI].date, budKey, 7) == 0)
            budInc += budIncList[budI].amount;
    }
    for (budI = 0; budI < budExpCount; budI++){
        if (strncmp(budExpList[budI].date, budKey, 7) == 0)
            budExp += budExpList[budI].amount;
    }
    budSave = budInc - budExp;
    printf("\nMonth         : %s\n", budKey);
    printf("Income        : %10.2f\n", budInc);
    printf("Expenses      : %10.2f\n", budExp);
    printf("Savings       : %10.2f\n", budSave);
    if (budInc > 0)
        printf("Savings rate  : %9.1f%%\n", (budSave / budInc) * 100);
    else
        printf("Savings rate  : n/a (no income recorded for %s)\n", budKey);
    if (budSave < 0)
        printf("Warning: spending is higher than income by %.2f\n", -budSave);
}
