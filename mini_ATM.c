#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Account
{
    int accNo;
    char name[50];
    int pin;
    float balance;
};

void createAccount();
void checkBalance();
void depositMoney();
void withdrawMoney();

int main()
{
    int choice;

    while (1)
    {
        printf("\n====== MINI BANKING SYSTEM ======\n");
        printf("1. Create Account\n");
        printf("2. Check Balance\n");
        printf("3. Deposit Money\n");
        printf("4. Withdraw Money\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            createAccount();
            break;

        case 2:
            checkBalance();
            break;

        case 3:
            depositMoney();
            break;

        case 4:
            withdrawMoney();
            break;

        case 5:
            printf("Thank You for Using Mini Banking System!\n");
            exit(0);

        default:
            printf("Invalid Choice!\n");
        }
    }

    return 0;
}

void createAccount()
{
    FILE *fp;
    struct Account a;

    fp = fopen("bank.txt", "a");

    if (fp == NULL)
    {
        printf("File Error!\n");
        return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &a.accNo);

    printf("Enter Name: ");
    scanf("%s", a.name);

    printf("Create 4-Digit PIN: ");
    scanf("%d", &a.pin);

    printf("Enter Initial Balance: ");
    scanf("%f", &a.balance);

    fprintf(fp, "%d %s %d %.2f\n",
            a.accNo,
            a.name,
            a.pin,
            a.balance);

    fclose(fp);

    printf("Account Created Successfully!\n");
}

void checkBalance()
{
    FILE *fp;
    struct Account a;

    int accNo, pin;
    int found = 0;

    fp = fopen("bank.txt", "r");

    if (fp == NULL)
    {
        printf("No Accounts Found!\n");
        return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    printf("Enter PIN: ");
    scanf("%d", &pin);

    while (fscanf(fp, "%d %s %d %f",
                  &a.accNo,
                  a.name,
                  &a.pin,
                  &a.balance) != EOF)
    {
        if (a.accNo == accNo && a.pin == pin)
        {
            printf("\n===== ACCOUNT DETAILS =====\n");
            printf("Name: %s\n", a.name);
            printf("Balance: %.2f\n", a.balance);

            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("Invalid Account Number or PIN!\n");
    }

    fclose(fp);
}

void depositMoney()
{
    FILE *fp, *temp;
    struct Account a;

    int accNo, pin;
    float amount;
    int found = 0;

    fp = fopen("bank.txt", "r");
    temp = fopen("temp.txt", "w");

    if (fp == NULL)
    {
        printf("No Accounts Found!\n");
        return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    printf("Enter PIN: ");
    scanf("%d", &pin);

    printf("Enter Deposit Amount: ");
    scanf("%f", &amount);

    while (fscanf(fp, "%d %s %d %f",
                  &a.accNo,
                  a.name,
                  &a.pin,
                  &a.balance) != EOF)
    {
        if (a.accNo == accNo && a.pin == pin)
        {
            a.balance += amount;

            printf("Amount Deposited Successfully!\n");
            printf("Updated Balance: %.2f\n", a.balance);

            found = 1;
        }

        fprintf(temp, "%d %s %d %.2f\n",
                a.accNo,
                a.name,
                a.pin,
                a.balance);
    }

    fclose(fp);
    fclose(temp);

    remove("bank.txt");
    rename("temp.txt", "bank.txt");

    if (!found)
    {
        printf("Invalid Account Number or PIN!\n");
    }
}

void withdrawMoney()
{
    FILE *fp, *temp;
    struct Account a;

    int accNo, pin;
    float amount;
    int found = 0;

    fp = fopen("bank.txt", "r");
    temp = fopen("temp.txt", "w");

    if (fp == NULL)
    {
        printf("No Accounts Found!\n");
        return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    printf("Enter PIN: ");
    scanf("%d", &pin);

    printf("Enter Withdraw Amount: ");
    scanf("%f", &amount);

    while (fscanf(fp, "%d %s %d %f",
                  &a.accNo,
                  a.name,
                  &a.pin,
                  &a.balance) != EOF)
    {
        if (a.accNo == accNo && a.pin == pin)
        {
            if (amount > a.balance)
            {
                printf("Insufficient Balance!\n");
            }
            else
            {
                a.balance -= amount;

                printf("Please Collect Your Cash!\n");
                printf("Remaining Balance: %.2f\n", a.balance);
            }

            found = 1;
        }

        fprintf(temp, "%d %s %d %.2f\n",
                a.accNo,
                a.name,
                a.pin,
                a.balance);
    }

    fclose(fp);
    fclose(temp);

    remove("bank.txt");
    rename("temp.txt", "bank.txt");

    if (!found)
    {
        printf("Invalid Account Number or PIN!\n");
    }
}
