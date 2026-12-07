#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define Path "D:/fop_project/registration and login system/I'D s"
#define S_Path "D:/fop_project/registration and login system/I'D s/users.txt"

int userExists(char name[]) {
    FILE *fp;
    char savedName[50];

    fp = fopen(S_Path, "r");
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
int userExists_1(char email[]) {
    FILE *fp;
    char savedEmail[50];

    fp = fopen(S_Path, "r");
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
unsigned long long hashPassword(const char *pass) {
    unsigned long long hash = 5381;
    int c;
    while ((c = *pass++)) {
        hash = hash * 33 + c;
    }
    return hash;
}
void registration(){
    FILE *fp;
    char name[50];
    char email[50];
    char phone_no[50];
    char password[50];
    char F_Path[100];
    unsigned long long int secure_password;

    printf("\nEnter your name :");
    scanf("%s",&name);

    if(userExists(name) == 1){
        printf("Error: this name is already registered.\n");
        printf("Please enter a different name.\n");
        return;
    }

    while(1){
        printf("\nEnter your email :");
        scanf("%s",&email);
        char *at = strchr(email,'@');
        char *dot = strrchr(email,'.');
        if (at==NULL)
            printf("\nInvalid email \nsample email:name@example.com");
        else if (dot==NULL)
            printf("\nInvalid email \nsample email:name@example.com");
        else
            break;
    }
    if(userExists_1(email) == 1){
        printf("Error: this email is already registered.\n");
        printf("Please enter a different email or login instead.\n");
        return;
    }

    while(1){
        printf("\nEnter your 11 Digit phone no :");
        scanf("%s",&phone_no);
        int i =strlen(phone_no);
        if(i != 11)
            printf("Invalid phone no it should be exactly 11 digit");
        else
            break;
    }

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
            secure_password = hashPassword(password);
            break;
        }
    }
    sprintf(F_Path, "%s/%s.txt", Path,name);
    fp = fopen(F_Path, "w");
    if (fp == NULL) {
        printf("Could not create file. Check that this folder exists:\n%s\n", Path);
        return;
    }
    else
        printf("file has been succesfully created");

    fprintf(fp, "\nName: %s",name);
    fprintf(fp, "\nEmail: %s",email);
    fprintf(fp, "\nPhone No: %s",phone_no);
    fprintf(fp, "\nPassword: %llu",secure_password);

    fclose(fp);
    printf("\n\nUser file has been made");

    fp = fopen(S_Path, "a+");
    fprintf(fp, "\nName: %s",name);
    fprintf(fp, "\nEmail: %s",email);
    fprintf(fp, "\nPassword: %llu",secure_password);
    fprintf(fp, "\n\n\n");

    fclose(fp);
    printf("\n\nComplete info file has been updated");

    printf("\n\nknow login with the same credantials\n\n");

    return;
}
