#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef MAX_RECORDS
#define MAX_RECORDS 1000
#endif

#define EXPENSE_FILE  "D:/fop_project/data/expenses.txt"
#define INCOME_FILE   "D:/fop_project/data/income.txt"
#define BUDGET_FILE   "D:/fop_project/data/budget.txt"
#define STORAGE_TEMP_FILE "D:/fop_project/data/temp.txt"
#define STORAGE_LINE_SIZE 256

#ifndef EXPENSE_TRACKER_STRUCTS
#define EXPENSE_TRACKER_STRUCTS

struct Expense {
    int   id;
    char  date[11];
    char  category[20];
    float amount;
    char  description[50];
};

struct Income {
    int   id;
    char  date[11];
    char  source[20];
    float amount;
    char  description[50];
};

struct Budget {
    char  month[8];
    char  category[20];
    float limit;
};

#endif

int loadExpenses(struct Expense arr[]);
int saveExpenses(struct Expense arr[], int count);
int appendExpense(struct Expense e);
int generateID(struct Expense arr[], int count);

int loadIncome(struct Income arr[]);
int saveIncome(struct Income arr[], int count);
int appendIncome(struct Income inc);
int generateIncomeID(struct Income arr[], int count);

int loadBudget(struct Budget arr[]);
int saveBudget(struct Budget arr[], int count);
int appendBudget(struct Budget b);

static void storageStripNewline(char line[]);
static void storageCleanField(char field[]);
static int  storageReplaceFile(const char *target);


static void storageStripNewline(char line[]){
    size_t n = strlen(line);
    while (n > 0 && (line[n - 1] == '\n' || line[n - 1] == '\r')) {
        line[n - 1] = '\0';
        n--;
    }
}

static void storageCleanField(char field[]){
    int i;
    for (i = 0; field[i] != '\0'; i++) {
        if (field[i] == '|')
            field[i] = '/';
        else if (field[i] == '\n' || field[i] == '\r')
            field[i] = ' ';
    }
}

static int storageReplaceFile(const char *target){
    remove(target);
    if (rename(STORAGE_TEMP_FILE, target) != 0) {
        printf("Error: could not replace %s. Your data is safe in %s.\n",
               target, STORAGE_TEMP_FILE);
        return 0;
    }
    return 1;
}

int loadExpenses(struct Expense arr[]){
    FILE *fp = fopen(EXPENSE_FILE, "r");
    char line[STORAGE_LINE_SIZE];
    int count = 0;
    if (fp == NULL)
        return 0;
    while (count < MAX_RECORDS && fgets(line, sizeof(line), fp) != NULL){
        struct Expense e;
        int fields;
        storageStripNewline(line);
        if (line[0] == '\0')
            continue;
        e.description[0] = '\0';
        fields = sscanf(line, "%d|%10[^|]|%19[^|]|%f|%49[^\n]", &e.id, e.date, e.category, &e.amount, e.description);
        if (fields >= 4)
            arr[count++] = e;
    }
    fclose(fp);
    return count;
}

int saveExpenses(struct Expense arr[], int count){
    FILE *fp = fopen(STORAGE_TEMP_FILE, "w");
    int i;
    if (fp == NULL){
        printf("Error: could not open %s for writing.\n", STORAGE_TEMP_FILE);
        return 0;
    }
    for (i = 0; i < count; i++){
        storageCleanField(arr[i].category);
        storageCleanField(arr[i].description);
        fprintf(fp, "%d|%s|%s|%.2f|%s\n", arr[i].id, arr[i].date, arr[i].category, arr[i].amount, arr[i].description);
    }
    if (fclose(fp) != 0){
        printf("Error: failed while writing %s.\n", STORAGE_TEMP_FILE);
        remove(STORAGE_TEMP_FILE);
        return 0;
    }
    return storageReplaceFile(EXPENSE_FILE);
}

int appendExpense(struct Expense e){
    FILE *fp = fopen(EXPENSE_FILE, "a");
    if (fp == NULL){
        printf("Error: could not open %s for appending.\n", EXPENSE_FILE);
        return 0;
    }
    storageCleanField(e.category);
    storageCleanField(e.description);
    fprintf(fp, "%d|%s|%s|%.2f|%s\n", e.id, e.date, e.category, e.amount, e.description);
    if (fclose(fp) != 0){
        printf("Error: failed while writing %s.\n", EXPENSE_FILE);
        return 0;
    }
    return 1;
}

int generateID(struct Expense arr[], int count){
    int i, maxId = 0;
    for (i = 0; i < count; i++)
        if (arr[i].id > maxId)
            maxId = arr[i].id;
    return maxId + 1;
}

int loadIncome(struct Income arr[]){
    FILE *fp = fopen(INCOME_FILE, "r");
    char line[STORAGE_LINE_SIZE];
    int count = 0;
    if (fp == NULL)
        return 0;
    while (count < MAX_RECORDS && fgets(line, sizeof(line), fp) != NULL){
        struct Income inc;
        int fields;
        storageStripNewline(line);
        if (line[0] == '\0')
            continue;
        inc.description[0] = '\0';
        fields = sscanf(line, "%d|%10[^|]|%19[^|]|%f|%49[^\n]", &inc.id, inc.date, inc.source, &inc.amount, inc.description);
        if (fields >= 4)
            arr[count++] = inc;
    }
    fclose(fp);
    return count;
}

int saveIncome(struct Income arr[], int count){
    FILE *fp = fopen(STORAGE_TEMP_FILE, "w");
    int i;
    if (fp == NULL){
        printf("Error: could not open %s for writing.\n", STORAGE_TEMP_FILE);
        return 0;
    }
    for (i = 0; i < count; i++){
        storageCleanField(arr[i].source);
        storageCleanField(arr[i].description);
        fprintf(fp, "%d|%s|%s|%.2f|%s\n", arr[i].id, arr[i].date, arr[i].source, arr[i].amount, arr[i].description);
    }
    if (fclose(fp) != 0){
        printf("Error: failed while writing %s.\n", STORAGE_TEMP_FILE);
        remove(STORAGE_TEMP_FILE);
        return 0;
    }
    return storageReplaceFile(INCOME_FILE);
}

int appendIncome(struct Income inc){
    FILE *fp = fopen(INCOME_FILE, "a");
    if (fp == NULL) {
        printf("Error: could not open %s for appending.\n", INCOME_FILE);
        return 0;
    }
    storageCleanField(inc.source);
    storageCleanField(inc.description);
    fprintf(fp, "%d|%s|%s|%.2f|%s\n", inc.id, inc.date, inc.source, inc.amount, inc.description);
    if (fclose(fp) != 0){
        printf("Error: failed while writing %s.\n", INCOME_FILE);
        return 0;
    }
    return 1;
}

int generateIncomeID(struct Income arr[], int count){
    int i, maxId = 0;
    for (i = 0; i < count; i++)
        if (arr[i].id > maxId)
            maxId = arr[i].id;
    return maxId + 1;
}

int loadBudget(struct Budget arr[]){
    FILE *fp = fopen(BUDGET_FILE, "r");
    char line[STORAGE_LINE_SIZE];
    int count = 0;
    if (fp == NULL)
        return 0;
    while (count < MAX_RECORDS && fgets(line, sizeof(line), fp) != NULL){
        struct Budget b;
        storageStripNewline(line);
        if (line[0] == '\0')
            continue;
        if (sscanf(line, "%7[^|]|%19[^|]|%f", b.month, b.category, &b.limit) == 3)
            arr[count++] = b;
    }
    fclose(fp);
    return count;
}

int saveBudget(struct Budget arr[], int count){
    FILE *fp = fopen(STORAGE_TEMP_FILE, "w");
    int i;
    if (fp == NULL){
        printf("Error: could not open %s for writing.\n", STORAGE_TEMP_FILE);
        return 0;
    }
    for (i = 0; i < count; i++){
        storageCleanField(arr[i].category);
        fprintf(fp, "%s|%s|%.2f\n", arr[i].month, arr[i].category, arr[i].limit);
    }
    if (fclose(fp) != 0){
        printf("Error: failed while writing %s.\n", STORAGE_TEMP_FILE);
        remove(STORAGE_TEMP_FILE);
        return 0;
    }
    return storageReplaceFile(BUDGET_FILE);
}

int appendBudget(struct Budget b){
    FILE *fp = fopen(BUDGET_FILE, "a");
    if (fp == NULL){
        printf("Error: could not open %s for appending.\n", BUDGET_FILE);
        return 0;
    }
    storageCleanField(b.category);
    fprintf(fp, "%s|%s|%.2f\n", b.month, b.category, b.limit);
    if (fclose(fp) != 0){
        printf("Error: failed while writing %s.\n", BUDGET_FILE);
        return 0;
    }
    return 1;
}

