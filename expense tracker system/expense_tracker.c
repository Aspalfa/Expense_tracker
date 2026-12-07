#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "expense.c"
#include "report.c"
#include "Budget.c"
#include "search.c"
#include "export.c"
#include "D:/fop_project/name_email.h"
#include "D:/fop_project/registration and login system/reg_login_gui.c"
char S_name[50];
char S_email[50];

static struct Expense mnList[MAX_RECORDS];

static void mnClearInput(void);
static void mnAddExpense(void);
static void mnExpenseMenu(void);
static void mnIncomeMenu(void);
static void mnBudgetMenu(void);
static void mnAnalysisMenu(void);
static void mnDataMenu(void);
static void mnMainMenu(void);

static void mnClearInput(void){
    int mnCh;
    while ((mnCh = getchar()) != '\n' && mnCh != EOF)
        ;
}

static void mnAddExpense(void){
    int mnBefore, mnAfter;
    mnBefore = loadExpenses(mnList);
    addExpense();
    mnAfter = loadExpenses(mnList);
    if (mnAfter > mnBefore)
        checkBudget(mnList[mnAfter - 1].category, mnList[mnAfter - 1].date);
}

static void mnExpenseMenu(void){
    int mnChoice;
    do {
        printf("\n--- Expenses ---\n");
        printf("1. Add expense\n");
        printf("2. View expenses\n");
        printf("3. Edit expense\n");
        printf("4. Delete expense\n");
        printf("0. Back\n");
        mnChoice = promptId("Enter your choice: ");
        switch (mnChoice){
            case 1:
                mnAddExpense();
                break;
            case 2:
                viewExpenses();
                break;
            case 3:
                editExpense();
                break;
            case 4:
                deleteExpense();
                break;
            case 0:
                break;
            default:
                printf("Invalid choice. Please enter a number from 0 to 4.\n");
        }
    } while (mnChoice != 0);
}

static void mnIncomeMenu(void){
    int mnChoice;
    do {
        printf("\n--- Income ---\n");
        printf("1. Add income\n");
        printf("2. View income\n");
        printf("3. Show balance\n");
        printf("0. Back\n");
        mnChoice = promptId("Enter your choice: ");
        switch (mnChoice){
            case 1:
                addIncome();
                break;
            case 2:
                viewIncome();
                break;
            case 3:
                showBalance();
                break;
            case 0:
                break;
            default:
                printf("Invalid choice. Please enter a number from 0 to 3.\n");
        }
    } while (mnChoice != 0);
}

static void mnBudgetMenu(void){
    int mnChoice;
    do {
        printf("\n--- Budget and Savings ---\n");
        printf("1. Set monthly budget\n");
        printf("2. View budget status\n");
        printf("3. Savings summary\n");
        printf("0. Back\n");
        mnChoice = promptId("Enter your choice: ");
        switch (mnChoice){
            case 1:
                setBudget();
                break;
            case 2:
                showBudget();
                break;
            case 3:
                showSavings();
                break;
            case 0:
                break;
            default:
                printf("Invalid choice. Please enter a number from 0 to 3.\n");
        }
    } while (mnChoice != 0);
}

static void mnAnalysisMenu(void){
    int mnChoice;
    do {
        printf("\n--- Reports and Search ---\n");
        printf("1. Monthly report\n");
        printf("2. Search expenses\n");
        printf("0. Back\n");
        mnChoice = promptId("Enter your choice: ");
        switch (mnChoice){
            case 1:
                showReport();
                break;
            case 2:
                showSearch();
                break;
            case 0:
                break;
            default:
                printf("Invalid choice. Please enter a number from 0 to 2.\n");
        }
    } while (mnChoice != 0);
}

static void mnDataMenu(void){
    int mnChoice;
    do {
        printf("\n--- Export and Backup ---\n");
        printf("1. Export expenses to CSV\n");
        printf("2. Export monthly report\n");
        printf("3. Backup data\n");
        printf("0. Back\n");
        mnChoice = promptId("Enter your choice: ");
        switch (mnChoice){
            case 1:
                exportCSV();
                break;
            case 2:
                exportMonthlyReport();
                break;
            case 3:
                backupData();
                break;
            case 0:
                break;
            default:
                printf("Invalid choice. Please enter a number from 0 to 3.\n");
        }
    } while (mnChoice != 0);
}

static void mnMainMenu(void){
    int mnChoice;
    printf("\n\nWelcome, %s (%s)\n", S_name, S_email);
    do {
        printf("\n========== Expense Tracker ==========\n");
        printf("Logged in as: %s\n", S_name);
        printf("1. Expenses\n");
        printf("2. Income and balance\n");
        printf("3. Budget and savings\n");
        printf("4. Reports and search\n");
        printf("5. Export and backup\n");
        printf("0. Logout\n");
        mnChoice = promptId("Enter your choice: ");
        switch (mnChoice){
            case 1:
                mnExpenseMenu();
                break;
            case 2:
                mnIncomeMenu();
                break;
            case 3:
                mnBudgetMenu();
                break;
            case 4:
                mnAnalysisMenu();
                break;
            case 5:
                mnDataMenu();
                break;
            case 0:
                printf("\nLogged out. Goodbye, %s!\n\n", S_name);
                break;
            default:
                printf("Invalid choice. Please enter a number from 0 to 5.\n");
        }
    } while (mnChoice != 0);
}

int main (void){
    char re_menu;
    while(1){
        S_name[0] = '\0';
        S_email[0] = '\0';
        reg_login_gui();
        mnClearInput();

        if (S_email[0] != '\0'){
            mnMainMenu();
            continue;
        }

        while(1){
            printf("Enter \"Y\" if you want to reattempt or \"N\" if not :");
            if (scanf(" %c",&re_menu) != 1)
                return 0;
            re_menu = toupper(re_menu);
            if (re_menu == 'Y' || re_menu == 'N')
                break;
            printf("Invalid Input!\n");
        }
        if (re_menu == 'N')
            break;
    }
    return 0;
}
