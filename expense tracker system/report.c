#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define REP_CATS 20
#define REP_NAME 20

static struct Expense repList[MAX_RECORDS];
static int repCount = 0;

void showReport(void);
static int repParseMonth(char repKey[], int *repYear, int *repMonth);
static void repPrevMonth(char repKey[], char repOut[]);
static void repAskMonth(char repKey[]);
static float repMonthTotal(char repKey[]);
static int repBuildCats(char repKey[], char repNames[][REP_NAME], float catTotal[]);
static void repBar(float repPercent);
static void repMonthReport(char repKey[]);

static int repParseMonth(char repKey[], int *repYear, int *repMonth){
    if (sscanf(repKey, "%d-%d", repYear, repMonth) != 2)
        return 0;
    if (*repMonth < 1 || *repMonth > 12)
        return 0;
    return 1;
}

static void repPrevMonth(char repKey[], char repOut[]){
    int repY, repM;
    repParseMonth(repKey, &repY, &repM);
    repM--;
    if (repM == 0){
        repM = 12;
        repY--;
    }
    sprintf(repOut, "%04d-%02d", repY, repM);
}

static void repAskMonth(char repKey[]){
    char repToday[11];
    while (1){
        printf("Enter month (YYYY-MM) or press Enter for this month: ");
        readLine(repKey, 16);
        if (repKey[0] == '\0'){
            getCurrentDate(repToday);
            strncpy(repKey, repToday, 7);
            repKey[7] = '\0';
            return;
        }
        if (validMonth(repKey))
            return;
    }
}

static float repMonthTotal(char repKey[]){
    float repSum = 0;
    int repI;
    for (repI = 0; repI < repCount; repI++){
        if (strncmp(repList[repI].date, repKey, 7) == 0)
            repSum += repList[repI].amount;
    }
    return repSum;
}

static int repBuildCats(char repKey[], char repNames[][REP_NAME], float catTotal[]){
    int repN = 0;
    int repI, repJ;
    for (repI = 0; repI < repCount; repI++){
        if (strncmp(repList[repI].date, repKey, 7) != 0)
            continue;
        for (repJ = 0; repJ < repN; repJ++){
            if (strcmp(repNames[repJ], repList[repI].category) == 0)
                break;
        }
        if (repJ == repN){
            if (repN >= REP_CATS)
                continue;
            strcpy(repNames[repN], repList[repI].category);
            catTotal[repN] = 0;
            repN++;
        }
        catTotal[repJ] += repList[repI].amount;
    }
    return repN;
}

static void repBar(float repPercent){
    int repK;
    for (repK = 0; repK < repPercent / 2; repK++)
        printf("#");
}

static void repMonthReport(char repKey[]){
    char repNames[REP_CATS][REP_NAME];
    float catTotal[REP_CATS];
    char repPrev[8];
    char repToday[11];
    float monthTotal, repPrevTotal, repShare, repAvg, repChange;
    float repMaxCat = 0, repMaxAmt = 0;
    int repN, repI, repY, repM, repDays;
    int repMaxCatIdx = -1, repMaxAmtIdx = -1;
    monthTotal = repMonthTotal(repKey);
    if (monthTotal <= 0){
        printf("No expenses found for %s.\n", repKey);
        return;
    }
    repN = repBuildCats(repKey, repNames, catTotal);
    printf("\n===== Report for %s =====\n", repKey);
    printf("Monthly total: %.2f\n", monthTotal);
    printf("\n%-15s %12s %8s\n", "Category", "Total", "Share");
    for (repI = 0; repI < repN; repI++){
        repShare = (catTotal[repI] / monthTotal) * 100;
        printf("%-15s %12.2f %7.1f%%  ", repNames[repI], catTotal[repI], repShare);
        repBar(repShare);
        printf("\n");
        if (repMaxCatIdx == -1 || catTotal[repI] > repMaxCat){
            repMaxCat = catTotal[repI];
            repMaxCatIdx = repI;
        }
    }
    repParseMonth(repKey, &repY, &repM);
    repDays = daysInMonth(repM, repY);
    getCurrentDate(repToday);
    if (strncmp(repToday, repKey, 7) == 0)
        repDays = atoi(repToday + 8);
    if (repDays < 1)
        repDays = 1;
    repAvg = monthTotal / repDays;
    printf("\nDaily average: %.2f (over %d days)\n", repAvg, repDays);
    if (repMaxCatIdx != -1)
        printf("Highest category: %s (%.2f)\n", repNames[repMaxCatIdx], repMaxCat);
    for (repI = 0; repI < repCount; repI++){
        if (strncmp(repList[repI].date, repKey, 7) != 0)
            continue;
        if (repMaxAmtIdx == -1 || repList[repI].amount > repMaxAmt){
            repMaxAmt = repList[repI].amount;
            repMaxAmtIdx = repI;
        }
    }
    if (repMaxAmtIdx != -1)
        printf("Highest single expense: %.2f (%s, %s)\n", repMaxAmt, repList[repMaxAmtIdx].category, repList[repMaxAmtIdx].date);
    repPrevMonth(repKey, repPrev);
    repPrevTotal = repMonthTotal(repPrev);
    if (repPrevTotal == 0)
        printf("Change from %s: no data for previous month\n", repPrev);
    else{
        repChange = ((monthTotal - repPrevTotal) / repPrevTotal) * 100;
        printf("Change from %s: %+.1f%% (%.2f -> %.2f)\n", repPrev, repChange, repPrevTotal, monthTotal);
    }
}

void showReport(void){
    char repKey[16];
    repCount = loadExpenses(repList);
    printf("\n--- Monthly Report ---\n");
    repAskMonth(repKey);
    repMonthReport(repKey);
}
