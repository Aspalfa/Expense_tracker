#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "reg_sys.c"
#include "login_sys.c"
#define Path "D:/fop_project/registration and login system/I'D s"
#define S_Path "D:/fop_project/registration and login system/I'D s/users.txt"

int reg_login_gui (void){
    char option;
    printf("   ------------------------------------------\n");
    printf("\n|\tRegistration and login system   \t|\n");
    printf("\n   ------------------------------------------\n");
    while(1){
        printf("\n Chose what you want to do if you want to register enter \"R\" if you want to login enter \"L\" if you want to Exit enter\"E\":");
        scanf(" %c",&option);
        if (option=='r')
            option = toupper(option);
        else if (option=='l')
            option = toupper(option);
        else if (option=='e')
            option = toupper(option);
        if (option != 'R' && option != 'L' && option != 'E'){
            printf("Invalid Input!");
            continue;
        }
        else
            break;
    }
    switch(option){
        case 'R':
            registration();
            break;
        case 'L':
            login();
            break;
        case 'E':
            return 0;
        default:
            printf("Invalid Input!");
    }
}
