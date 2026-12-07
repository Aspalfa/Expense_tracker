#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "D:/fop_project/name_email.h"
#define Path "D:/fop_project/registration and login system/I'D s"
char S_name[50];
char S_email[50];

char F_Path[100];

int userexists(char name[]) {
    FILE *fp;
    char savedName[50];

    fp = fopen(F_Path, "r");
    if (fp == NULL) {
        return 0;
    }

    while (fscanf(fp, "%s",savedName) == 1) {
        if (strcmp(savedName, name) == 0) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

int userexists_1(char email[]) {
    FILE *fp;
    char savedEmail[50];

    fp = fopen(F_Path, "r");
    if (fp == NULL) {
        return 0;
    }

    while (fscanf(fp, "%s",savedEmail) == 1) {
        if (strcmp(savedEmail, email) == 0) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

int userexists_2(unsigned long long int password) {
    FILE *fp;
    char savedPassword[50];
    char hashText[150];

    sprintf(hashText , "%llu", password);
    fp = fopen(F_Path, "r");
    if (fp == NULL) {
        return 0;
    }

    while (fscanf(fp, "%s",savedPassword) == 1) {
        if (strcmp(savedPassword, hashText) == 0) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

unsigned long long int hash_Password(const char *pass) {
    unsigned long long hash = 5381;
    int c;
    while ((c = *pass++)) {
        hash = hash * 33 + c;
    }
    return hash;
}

void login(){
    FILE *fp;
    char name[50];
    char email[50];
    char password[25];
    unsigned long long int secure_password;

    printf("\nEnter your name :");
    scanf("%s",&name);
    strcpy(S_name, name);

    sprintf(F_Path, "%s/%s.txt", Path,name);

    fp = fopen(F_Path, "r");
    if (userexists(name)==1) {
        printf("file has been succesfully found");
    }
    else{
        printf("Could not find file please register first. Check that this file named %s.txt exists is this folder:\n%s\n", name, Path);
        return;
    }
    fclose(fp);


    while(1){
        printf("\nEnter your email :");
        scanf("%s",&email);
        char *at = strchr(email,'@');
        char *dot = strrchr(email,'.');
        if (at==NULL){
            printf("\nInvalid email \nsample email:name@example.com");
            continue;
        }
        else if (dot==NULL){
            printf("\nInvalid email \nsample email:name@example.com");
            continue;
        }
        else{
            fp = fopen(F_Path, "r");
            if(userexists_1(email)==1){
                printf("\nThis email exists");
                break;
            }
            else
                printf("\nEmail is incorrect");
            fclose(fp);
        }
    }
    strcpy(S_email, email);


    while(1){
        printf("\nEnter password :");
        scanf("%s",&password);
        int i =strlen(password);
        int has_no=0;

        for(int j=0;j<=i;j++){
            if(password[j]>= '0' && password[j]<= '9')
                has_no=1;
        }
        if(i < 8 || i > 16)
            printf("\nPassword must be 8-16 characters");
        else if(has_no==0)
            printf("\nPassword must have atleast one number");
        else{
            secure_password = hash_Password(password);
            fp = fopen(F_Path, "r");
            if(userexists_2(secure_password)==1){
                printf("\nsuccesfully logged in");
                break;
            }
            else{
                printf("\n Password is incorrect");
            }
            fclose(fp);
        }
    }
    printf("\n\n");
    return;
}
