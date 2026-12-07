#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static struct Expense schList[MAX_RECORDS];
static struct Expense schRes[MAX_RECORDS];
static int schCount = 0;

void showSearch(void);
static void schLower(char schSrc[], char schDst[], int schSize);
static int schCompareAmount(const void *schA, const void *schB);
static void schAskAmount(const char *schLabel, float *schOut);
static int schByKeyword(void);
static int schByCategory(void);
static int schByDate(void);
static int schByAmount(void);
static void schDisplay(int schN, int schSort);

static void schLower(char schSrc[], char schDst[], int schSize){
    int schI;
    for (schI = 0; schI < schSize - 1 && schSrc[schI] != '\0'; schI++)
        schDst[schI] = (char)tolower((unsigned char)schSrc[schI]);
    schDst[schI] = '\0';
}

static int schCompareAmount(const void *schA, const void *schB){
    const struct Expense *schX = (const struct Expense *)schA;
    const struct Expense *schY = (const struct Expense *)schB;
    return (schY->amount > schX->amount) - (schY->amount < schX->amount);
}

static void schAskAmount(const char *schLabel, float *schOut){
    char schBuf[64];
    char *schEnd;
    float schV;
    while (1){
        printf("%s: ", schLabel);
        readLine(schBuf, sizeof(schBuf));
        if (schBuf[0] == '\0'){
            printf("Amount cannot be empty.\n");
            continue;
        }
        schV = (float)strtod(schBuf, &schEnd);
        if (*schEnd != '\0'){
            printf("Invalid number. Please enter digits only (e.g. 450.50).\n");
            continue;
        }
        if (schV < 0){
            printf("Error: Amount cannot be negative.\n");
            continue;
        }
        *schOut = schV;
        return;
    }
}

static int schByKeyword(void){
    char schKey[50], schKeyLow[50], schDescLow[50];
    int schI, schN = 0;
    promptText("Keyword", schKey, sizeof(schKey), 0);
    schLower(schKey, schKeyLow, sizeof(schKeyLow));
    for (schI = 0; schI < schCount; schI++){
        schLower(schList[schI].description, schDescLow, sizeof(schDescLow));
        if (strstr(schDescLow, schKeyLow) != NULL)
            schRes[schN++] = schList[schI];
    }
    return schN;
}

static int schByCategory(void){
    char schCat[20], schCatLow[20], schRowLow[20];
    int schI, schN = 0;
    promptCategory(schCat, 0);
    schLower(schCat, schCatLow, sizeof(schCatLow));
    for (schI = 0; schI < schCount; schI++){
        schLower(schList[schI].category, schRowLow, sizeof(schRowLow));
        if (strcmp(schRowLow, schCatLow) == 0)
            schRes[schN++] = schList[schI];
    }
    return schN;
}

static int schByDate(void){
    char schFrom[11], schTo[11];
    int schI, schN = 0;
    printf("From date:\n");
    promptDate(schFrom, 0);
    while (1){
        printf("To date:\n");
        promptDate(schTo, 0);
        if (strcmp(schTo, schFrom) >= 0)
            break;
        printf("Error: To date cannot be earlier than the From date (%s).\n", schFrom);
    }
    for (schI = 0; schI < schCount; schI++){
        if (strcmp(schList[schI].date, schFrom) >= 0 && strcmp(schList[schI].date, schTo) <= 0)
            schRes[schN++] = schList[schI];
    }
    return schN;
}

static int schByAmount(void){
    float schMin, schMax;
    int schI, schN = 0;
    schAskAmount("Minimum amount", &schMin);
    while (1){
        schAskAmount("Maximum amount", &schMax);
        if (schMax >= schMin)
            break;
        printf("Error: Maximum cannot be less than the minimum (%.2f).\n", schMin);
    }
    for (schI = 0; schI < schCount; schI++){
        if (schList[schI].amount >= schMin && schList[schI].amount <= schMax)
            schRes[schN++] = schList[schI];
    }
    return schN;
}

static void schDisplay(int schN, int schSort){
    int schI;
    float schTotal = 0;
    if (schN == 0){
        printf("\nNo records found.\n");
        return;
    }
    if (schSort == 1)
        qsort(schRes, schN, sizeof(struct Expense), compareByDate);
    else if (schSort == 2)
        qsort(schRes, schN, sizeof(struct Expense), schCompareAmount);
    printf("\n--- Search Results ---\n");
    printf("%-5s %-12s %-15s %10s %s\n", "ID", "Date", "Category", "Amount", "Description");
    printf("-------------------------------------------------------------\n");
    for (schI = 0; schI < schN; schI++){
        printf("%-5d %-12s %-15s %10.2f %s\n", schRes[schI].id, schRes[schI].date, schRes[schI].category, schRes[schI].amount, schRes[schI].description);
        schTotal += schRes[schI].amount;
    }
    printf("-------------------------------------------------------------\n");
    printf("Records found: %d\n", schN);
    printf("Total of matches: %.2f\n", schTotal);
}

void showSearch(void){
    int schChoice, schN, schSort;
    schCount = loadExpenses(schList);
    if (schCount == 0){
        printf("\nNo expenses recorded yet.\n");
        return;
    }
    do {
        printf("\n--- Search Expenses ---\n");
        printf("1. By keyword\n");
        printf("2. By category\n");
        printf("3. By date range\n");
        printf("4. By amount range\n");
        printf("0. Back\n");
        schChoice = promptId("Enter your choice: ");
        schN = 0;
        switch (schChoice){
            case 1:
                schN = schByKeyword();
                break;
            case 2:
                schN = schByCategory();
                break;
            case 3:
                schN = schByDate();
                break;
            case 4:
                schN = schByAmount();
                break;
            case 0:
                break;
            default:
                printf("Invalid choice. Please enter a number from 0 to 4.\n");
                continue;
        }
        if (schChoice == 0)
            break;
        schSort = 3;
        if (schN > 1){
            printf("\nSort results by:\n");
            printf("1. Date\n");
            printf("2. Amount (high to low)\n");
            printf("3. No sorting\n");
            schSort = promptId("Enter your choice: ");
        }
        schDisplay(schN, schSort);
    } while (schChoice != 0);
}
