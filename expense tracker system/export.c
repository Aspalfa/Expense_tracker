#include <stdio.h>
#include <string.h>

#define EXO_CSV_FILE   "D:/fop_project/data/report.csv"
#define EXO_BAK_COUNT  3
#define EXO_NAME_LEN   64

void exportCSV(void);
void exportMonthlyReport(void);
void backupData(void);
static void exoCsvText(FILE *exoFp, const char exoText[]);
static void exoBudgetLines(FILE *exoFp, const char exoMonth[]);
static int exoCopyFile(const char exoSrc[], const char exoDst[]);

static void exoCsvText(FILE *exoFp, const char exoText[]){
    int exoI;
    fputc('"', exoFp);
    for (exoI = 0; exoText[exoI] != '\0'; exoI++){
        if (exoText[exoI] == '"')
            fputc('"', exoFp);
        fputc(exoText[exoI], exoFp);
    }
    fputc('"', exoFp);
}

void exportCSV(void){
    FILE *exoFp;
    int exoI;
    repCount = loadExpenses(repList);
    printf("\n--- Export to CSV ---\n");
    if (repCount == 0){
        printf("No expenses recorded yet, nothing to export.\n");
        return;
    }
    exoFp = fopen(EXO_CSV_FILE, "w");
    if (exoFp == NULL){
        printf("Error: could not open %s for writing.\n", EXO_CSV_FILE);
        return;
    }
    fprintf(exoFp, "ID,Date,Category,Amount,Description\n");
    for (exoI = 0; exoI < repCount; exoI++){
        fprintf(exoFp, "%d,%s,%s,%.2f,", repList[exoI].id, repList[exoI].date, repList[exoI].category, repList[exoI].amount);
        exoCsvText(exoFp, repList[exoI].description);
        fputc('\n', exoFp);
    }
    if (fclose(exoFp) != 0){
        printf("Error: failed while writing %s.\n", EXO_CSV_FILE);
        return;
    }
    printf("%d expenses exported to %s.\n", repCount, EXO_CSV_FILE);
}

static void exoBudgetLines(FILE *exoFp, const char exoMonth[]){
    float exoSpent, exoUsed;
    int exoI, exoShown = 0;
    budCount = loadBudget(budList);
    budExpCount = loadExpenses(budExpList);
    for (exoI = 0; exoI < budCount; exoI++){
        if (strcmp(budList[exoI].month, exoMonth) != 0 || budList[exoI].limit <= 0)
            continue;
        if (exoShown == 0)
            fprintf(exoFp, "%-15s %10s %10s %10s %8s  %s\n", "Category", "Limit", "Spent", "Remaining", "Used", "Status");
        exoShown++;
        exoSpent = budSpent(exoMonth, budList[exoI].category);
        exoUsed = (exoSpent / budList[exoI].limit) * 100;
        fprintf(exoFp, "%-15s %10.2f %10.2f %10.2f %7.1f%%  %s\n", budList[exoI].category, budList[exoI].limit, exoSpent, budList[exoI].limit - exoSpent, exoUsed,
                exoSpent > budList[exoI].limit ? "EXCEEDED" : (exoUsed >= BUD_WARN_PERCENT ? "WARNING" : "OK"));
    }
    if (exoShown == 0)
        fprintf(exoFp, "No budgets set for %s.\n", exoMonth);
}

void exportMonthlyReport(void){
    char exoKey[16];
    char exoFile[EXO_NAME_LEN];
    char exoNames[REP_CATS][REP_NAME];
    float exoCat[REP_CATS];
    float exoTotal, exoShare;
    int exoN, exoI, exoK;
    FILE *exoFp;
    repCount = loadExpenses(repList);
    printf("\n--- Export Monthly Report ---\n");
    repAskMonth(exoKey);
    exoTotal = repMonthTotal(exoKey);
    if (exoTotal <= 0){
        printf("No expenses found for %s, nothing to export.\n", exoKey);
        return;
    }
    exoN = repBuildCats(exoKey, exoNames, exoCat);
    sprintf(exoFile, "report_%s.txt", exoKey);
    exoFp = fopen(exoFile, "w");
    if (exoFp == NULL){
        printf("Error: could not open %s for writing.\n", exoFile);
        return;
    }
    fprintf(exoFp, "===== Report for %s =====\n", exoKey);
    fprintf(exoFp, "Monthly total: %.2f\n", exoTotal);
    fprintf(exoFp, "\n%-15s %12s %8s\n", "Category", "Total", "Share");
    for (exoI = 0; exoI < exoN; exoI++){
        exoShare = (exoCat[exoI] / exoTotal) * 100;
        fprintf(exoFp, "%-15s %12.2f %7.1f%%  ", exoNames[exoI], exoCat[exoI], exoShare);
        for (exoK = 0; exoK < exoShare / 2; exoK++)
            fputc('#', exoFp);
        fputc('\n', exoFp);
    }
    fprintf(exoFp, "\n--- Budget Status ---\n");
    exoBudgetLines(exoFp, exoKey);
    if (fclose(exoFp) != 0){
        printf("Error: failed while writing %s.\n", exoFile);
        return;
    }
    printf("Monthly report exported to %s.\n", exoFile);
}

static int exoCopyFile(const char exoSrc[], const char exoDst[]){
    FILE *exoIn, *exoOut;
    int exoCh;
    exoIn = fopen(exoSrc, "rb");
    if (exoIn == NULL)
        return 0;
    exoOut = fopen(exoDst, "wb");
    if (exoOut == NULL){
        fclose(exoIn);
        return 0;
    }
    while ((exoCh = fgetc(exoIn)) != EOF)
        fputc(exoCh, exoOut);
    fclose(exoIn);
    return fclose(exoOut) == 0;
}

void backupData(void){
    const char *exoFiles[EXO_BAK_COUNT] = {EXPENSE_FILE, INCOME_FILE, BUDGET_FILE};
    char exoBak[EXO_NAME_LEN];
    int exoI, exoDone = 0;
    printf("\n--- Backup Data ---\n");
    for (exoI = 0; exoI < EXO_BAK_COUNT; exoI++){
        sprintf(exoBak, "%s.bak", exoFiles[exoI]);
        if (exoCopyFile(exoFiles[exoI], exoBak)){
            printf("Backed up %s to %s.\n", exoFiles[exoI], exoBak);
            exoDone++;
        }
        else
            printf("Skipped %s (not found or could not be copied).\n", exoFiles[exoI]);
    }
    printf("%d of %d files backed up.\n", exoDone, EXO_BAK_COUNT);
}
