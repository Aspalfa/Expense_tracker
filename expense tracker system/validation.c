#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#define CATEGORY_COUNT 8
#define SOURCE_COUNT 6

int validDate (char date[]);
int validAmount (float amount);
int validCategory (char cat[]);
int  validSource(char src[]);
int validMonth (char month[]);
void getCurrentDate (char date[]);

static const char *categories[CATEGORY_COUNT]={
    "Food" , "Transport" , "Shopping" , "Bills",
    "Entertainment" , "Health" , "Education" , "Others"
};

static const char *sources[SOURCE_COUNT]={
    "Salary", "Business", "Freelance", "Investment", "Gift", "Other"
};

static int isLeapYear(int year){
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

static int daysInMonth(int month, int year){
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year))
        return 29;
    return days[month - 1];
}

static int allDigits(const char *s, int n){
    int i;
    for (i = 0; i < n; i++) {
        if (!isdigit((unsigned char)s[i]))
            return 0;
    }
    return 1;
}

static int inList(char text[], const char *list[], int count){
    int i, j, match;
    for (i = 0; i < count; i++){
        if (strlen(text) != strlen(list[i]))
            continue;
        match = 1;
        for (j = 0; text[j] != '\0'; j++){
            if (tolower((unsigned char)text[j]) != tolower((unsigned char)list[i][j])) {
                match = 0;
                break;
            }
        }
        if (match)
            return 1;
    }
    return 0;
}

int validDate(char date[]){
    int year, month, day;
    if (strlen(date) != 10 || date[4] != '-' || date[7] != '-' ||
        !allDigits(date, 4) || !allDigits(date + 5, 2) || !allDigits(date + 8, 2)) {
        printf("Error: Invalid date format. Please use YYYY-MM-DD (example: 2026-11-27).\n");
        return 0;
    }
    year  = (date[0] - '0') * 1000 + (date[1] - '0') * 100 + (date[2] - '0') * 10   + (date[3] - '0');
    month = (date[5] - '0') * 10 + (date[6] - '0');
    day   = (date[8] - '0') * 10 + (date[9] - '0');
    if (year < 1900 || year > 2100){
        printf("Error: Year must be between 1900 and 2100.\n");
        return 0;
    }
    if (month < 1 || month > 12){
        printf("Error: Month must be between 01 and 12.\n");
        return 0;
    }
    if (day < 1){
        printf("Error: Day must be 01 or more.\n");
        return 0;
    }
    if (day > daysInMonth(month, year)){
        printf("Error: Month %02d of %d only has %d days.\n", month, year, daysInMonth(month, year));
        return 0;
    }
    return 1;
}

int validAmount(float amount){
    if (amount <= 0) {
        printf("Error: Amount must be greater than 0.\n");
        return 0;
    }
    return 1;
}

int validCategory(char cat[]){
    int i;
    if (inList(cat, categories, CATEGORY_COUNT))
        return 1;
    printf("Error: \"%s\" is not a valid category. Choose from:", cat);
    for (i = 0; i < CATEGORY_COUNT; i++)
        printf(" %s%s", categories[i], (i < CATEGORY_COUNT - 1) ? "," : ".");
    printf("\n");
    return 0;
}

int validSource(char src[]){
    int i;
    if (inList(src, sources, SOURCE_COUNT))
        return 1;
    printf("Error: \"%s\" is not a valid income source. Choose from:", src);
    for (i = 0; i < SOURCE_COUNT; i++)
        printf(" %s%s", sources[i], (i < SOURCE_COUNT - 1) ? "," : ".");
    printf("\n");
    return 0;
}

int validMonth(char month[]){
    int year, m;
    if (strlen(month) != 7 || month[4] != '-' || !allDigits(month, 4) || !allDigits(month + 5, 2)){
        printf("Error: Invalid month format. Please use YYYY-MM (example: 2026-11).\n");
        return 0;
    }
    year = (month[0] - '0') * 1000 + (month[1] - '0') * 100 + (month[2] - '0') * 10   + (month[3] - '0');
    m    = (month[5] - '0') * 10 + (month[6] - '0');
    if (year < 1900 || year > 2100){
        printf("Error: Year must be between 1900 and 2100.\n");
        return 0;
    }
    if (m < 1 || m > 12){
        printf("Error: Month must be between 01 and 12.\n");
        return 0;
    }
    return 1;
}

void getCurrentDate(char date[]){
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    sprintf(date, "%04d-%02d-%02d", t->tm_year + 1900, t->tm_mon + 1, t->tm_mday);
}
