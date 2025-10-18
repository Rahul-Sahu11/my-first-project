#include <stdio.h>
#include <string.h>
#include <stdlib.h>


struct account {
    int acc_no;
    char name[50];
    float balance;
};

FILE *fp;

void create_account();
void display_account();
void deposit();
void withdraw();
void check_balance();
void modify_account();
void delete_account();
void list_all();
void menu();

int main() {
    menu();
    return 0;
}

void create_account() {
    struct account a; 
    fp = fopen("bankdata.dat" , "ab");
    if (fp == NULL) {
   printf ("file not found!\n");
   return;
    }

printf("\nEnter Account Number: ");
scanf("%d", &a.acc_no);

printf("Enter Account Holder Name: ");
getchar(); 

fgets(a.name, sizeof(a.name), stdin);   
a.name[strcspn(a.name, "\n")] = '\0';    

printf("Enter Initial Balance: ");
scanf("%f", &a.balance);

fwrite(&a, sizeof(a), 1, fp);
fclose(fp);

printf("\n Account created successfully!\n");

}

void display_account() {

    struct account a;
    int acc, found = 0;
    fp = fopen("bankdata.dat", "rb");
    if (fp == NULL) {
        printf("File not found!\n");
        return;

    printf("\nEnter Account Number to Search: ");
    scanf("%d", &acc);

        while (fread(&a, sizeof(a), 1, fp)) {
        if (a.acc_no == acc) {
            printf("\nAccount Number: %d", a.acc_no);
            printf("\nAccount Holder: %s", a.name);
            printf("\nBalance: ₹%.2f\n", a.balance);
            found = 1;
            break;
        }
    }
        if (!found)
        printf("\n Account not found!\n");
    fclose(fp);
}

}

void deposit() {
    struct account a;
    int acc, found = 0;
    float amt;

    fp = fopen("bankdata.dat", "rb+");
    if (fp == NULL) {
        printf("File not found!\n");
        return;

    printf("\nEnter Account Number: ");
    scanf("%d", &acc);
    printf("Enter Amount to Deposit: ");
    scanf("%f", &amt);

        while (fread(&a, sizeof(a), 1, fp)) {
        if (a.acc_no == acc) {
            a.balance += amt;
            fseek(fp, -sizeof(a), SEEK_CUR);
            fwrite(&a, sizeof(a), 1, fp);
            printf("\n Deposit Successful! New Balance: ₹%.2f\n", a.balance);
            found = 1;
            break;
        }
    }
      if (!found) 
        printf("\n Account not found!\n");
    fclose(fp);
      
    }
}

    void withdraw() {
    struct account a;
    int acc, found = 0;
    float amt;

    fp = fopen("bankdata.dat", "rb+");
    if (fp == NULL) {
        printf(" File not found!\n");
        return;
    }

    printf("\nEnter Account Number: ");
    if (scanf("%d", &acc) != 1) {
        printf(" Invalid input!\n");
        fclose(fp);
        return;
    }

    printf("Enter Amount to Withdraw: ");
    if (scanf("%f", &amt) != 1 || amt <= 0) {
        printf(" Invalid amount!\n");
        fclose(fp);
        return;
    }

    while (fread(&a, sizeof(a), 1, fp) == 1) {
        if (a.acc_no == acc) {
            found = 1;
            if (a.balance >= amt) {
                a.balance -= amt;

                fseek(fp, -sizeof(a), SEEK_CUR);
                fwrite(&a, sizeof(a), 1, fp);

                printf("\n Withdrawal Successful! Remaining Balance: ₹%.2f\n", a.balance);
            } else {
                printf("\n Insufficient balance!\n");
            }
            break; 
        }
    }

    if (!found) {
        printf("\n Account not found!\n");
    }

    fclose(fp);
}

void check_balance() {
    struct account a;
    int acc, found = 0;

    fp = fopen("bankdata.dat", "rb");
    if (fp == NULL) {
        printf("File not found!\n");
        return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &acc);

    while (fread(&a, sizeof(a), 1, fp)) {
        if (a.acc_no == acc) {
            printf("\nAccount Holder: %s", a.name);
            printf("\nCurrent Balance: ₹%.2f\n", a.balance);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\n Account not found!\n");

    fclose(fp);
}

void modify_account() {
    struct account a;
    int acc, found = 0;

    fp = fopen("bankdata.dat", "rb+");
    if (fp == NULL) {
        printf("File not found!\n");
        return;
    }

    printf("\nEnter Account Number to Modify: ");
    scanf("%d", &acc);

    while (fread(&a, sizeof(a), 1, fp)) {
        if (a.acc_no == acc) {
            printf("\nEnter New Name: ");
            getchar();
            gets(a.name);

            fseek(fp, -sizeof(a), SEEK_CUR);
            fwrite(&a, sizeof(a), 1, fp);

            printf("\n Account Updated Successfully!\n");
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\n Account not found!\n");

    fclose(fp);
}

void delete_account() {
    struct account a;
    int acc, found = 0;
    FILE *ft;

    fp = fopen("bankdata.dat", "rb");
    if (fp == NULL) {
        printf("File not found!\n");
        return;
    }
    ft = fopen("temp.dat", "wb");

    printf("\nEnter Account Number to Delete: ");
    scanf("%d", &acc);

    while (fread(&a, sizeof(a), 1, fp)) {
        if (a.acc_no == acc)
            found = 1;
        else
            fwrite(&a, sizeof(a), 1, ft);
    }

    fclose(fp);
    fclose(ft);

    remove("bankdata.dat");
    rename("temp.dat", "bankdata.dat");

    if (found)
        printf("\n Account deleted successfully!\n");
    else
        printf("\n Account not found!\n");
}

void list_all() {
    struct account a;
    fp = fopen("bankdata.dat", "rb");
    if (fp == NULL) {
        printf("File not found!\n");
        return;
    }

    printf("\nAll Account Details:\n");
    printf("------------------------------------------------\n");
    printf("Acc No\tName\t\tBalance\n");
    printf("------------------------------------------------\n");

    while (fread(&a, sizeof(a), 1, fp)) {
        printf("%d\t%-10s\t₹%.2f\n", a.acc_no, a.name, a.balance);
    }

    fclose(fp);
}


void menu() {
    int choice;
    while (1) {
        printf("\n====== BANK MANAGEMENT SYSTEM ======\n");
        printf("1. Create New Account\n");
        printf("2. Display Account Details\n");
        printf("3. Deposit Money\n");
        printf("4. Withdraw Money\n");
        printf("5. Check Balance\n");
        printf("6. Modify Account\n");
        printf("7. Delete Account\n");
        printf("8. List All Accounts\n");
        printf("9. Exit\n");
        printf("------------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: create_account(); break;
            case 2: display_account(); break;
            case 3: deposit(); break;
            case 4: withdraw(); break;
            case 5: check_balance(); break;
            case 6: modify_account(); break;
            case 7: delete_account(); break;
            case 8: list_all(); break;
            case 9: printf("\nThank you for using our system!\n"); exit(0);
            default: printf("\n Invalid Choice!\n");
        }
    }
}






    





