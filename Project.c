#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define MAX_USERS 10
#define MAX_TRANSACTIONS 50

struct Transaction
{
    char type[20];
    int amount;
    int balance_after;
    int transaction_id;
};

struct User
{
    char name[100];
    int acc_number;
    char pin[10];
    int balance;
    struct Transaction transactions[MAX_TRANSACTIONS];
    int transaction_count;
};

struct User s[MAX_USERS];
int user_count = 0;
int next_transaction_id = 1;

void load_users()
{
    FILE *fp = fopen("p.txt", "r");
    if (fp == NULL)
    {
        return;
    }

    user_count = 0;
    while (user_count < MAX_USERS)
    {
        int acc_num, balance, trans_count;
        char pin[10];


        if (fscanf(fp, "%d\n", &acc_num) != 1) break;


        if (fgets(s[user_count].name, sizeof(s[user_count].name), fp) == NULL) break;
        s[user_count].name[strcspn(s[user_count].name, "\n")] = 0;


        if (fgets(pin, sizeof(pin), fp) == NULL) break;
        pin[strcspn(pin, "\n")] = 0;


        if (fscanf(fp, "%d %d\n", &balance, &trans_count) != 2) break;

        s[user_count].acc_number = acc_num;
        strcpy(s[user_count].pin, pin);
        s[user_count].balance = balance;
        s[user_count].transaction_count = trans_count;

        for (int i = 0; i < trans_count; i++)
        {
            if (fscanf(fp, "%s %d %d %d\n",s[user_count].transactions[i].type,&s[user_count].transactions[i].amount,&s[user_count].transactions[i].balance_after,&s[user_count].transactions[i].transaction_id) != 4)
            {
                break;
            }
            if (s[user_count].transactions[i].transaction_id >= next_transaction_id)
            {
                next_transaction_id = s[user_count].transactions[i].transaction_id + 1;
            }
        }

        user_count++;
    }
    fclose(fp);
}

void save_users_to_file()
{
    FILE *fp = fopen("p.txt", "w");
    if (fp == NULL)
    {
        printf("Error saving data to file.\n");
        return;
    }

    for (int i = 0; i < user_count; i++)
    {
        fprintf(fp, "%d\n%s\n%s\n%d %d\n",s[i].acc_number,s[i].name,s[i].pin,s[i].balance,s[i].transaction_count);

        for (int j = 0; j < s[i].transaction_count; j++)
        {
            fprintf(fp, "%s %d %d %d\n",s[i].transactions[j].type,s[i].transactions[j].amount,s[i].transactions[j].balance_after,s[i].transactions[j].transaction_id);
        }
    }
    fclose(fp);
}

void add_transaction(int user_index, char *type, int amount)
{
    if (s[user_index].transaction_count >= MAX_TRANSACTIONS)
    {

        for (int i = 0; i < MAX_TRANSACTIONS - 1; i++)
        {
            s[user_index].transactions[i] = s[user_index].transactions[i + 1];
        }
        s[user_index].transaction_count = MAX_TRANSACTIONS - 1;
    }

    int index = s[user_index].transaction_count;
    strcpy(s[user_index].transactions[index].type, type);
    s[user_index].transactions[index].amount = amount;
    s[user_index].transactions[index].balance_after = s[user_index].balance;
    s[user_index].transactions[index].transaction_id = next_transaction_id++;

    s[user_index].transaction_count++;
    save_users_to_file();
}

void create_account()
{
    if (user_count >= MAX_USERS)
    {
        printf("Registration limit reached! Maximum %d users allowed.\n", MAX_USERS);
        return;
    }

    printf("Enter your name: ");
    getchar();
    gets(s[user_count].name);
    s[user_count].name[strcspn(s[user_count].name, "\n")] = 0;

    printf("Enter account number: ");
    scanf("%d", &s[user_count].acc_number);

    for (int i = 0; i < user_count; i++)
    {
        if (s[i].acc_number == s[user_count].acc_number)
        {
            printf("Account number already exists! Please use a different account number.\n");
            return;
        }
    }


    printf("Create a PIN : ");
    scanf("%s", s[user_count].pin);

    s[user_count].balance = 0;
    s[user_count].transaction_count = 0;

    user_count++;
    save_users_to_file();
    printf("Account created successfully! You are user %d of %d.\n", user_count, MAX_USERS);
}

int find_user(int acc, const char pin[])
{
    for (int i = 0; i < user_count; i++)
    {
        if (s[i].acc_number == acc && strcmp(s[i].pin, pin) == 0)
        {
            return i;
        }
    }
    return -1;
}

int authenticate_user(int *user_index)
{
    int inputAcc;
    char inputPin[10];

    printf("Enter your account number: ");
    scanf("%d", &inputAcc);
    printf("Enter your PIN: ");
    scanf("%s", inputPin);

    *user_index = find_user(inputAcc, inputPin);
    if (*user_index == -1)
    {
        printf("Authentication failed! Account number or PIN is incorrect.\n");
        return 0;
    }

    printf("Welcome, %s!\n", s[*user_index].name);
    return 1;
}

void deposit_money(int user_index)
{
    int amount;
    printf("Enter amount to deposit: ");
    scanf("%d", &amount);
    if (amount < 500)
    {
        printf("Invalid amount. Deposit must be minimum 500.\n");
        return;
    }
    s[user_index].balance += amount;
    add_transaction(user_index, "Deposit", amount);
    printf("Deposit successful! Current balance: %d\n", s[user_index].balance);
}

void withdraw_money(int user_index)
{
    int amount;
    printf("Enter amount to withdraw: ");
    scanf("%d", &amount);
    if (amount < 500 || amount > 25000)
    {
        printf("Invalid amount. Withdrawal must be more than 500 and less than 25000.\n");
        return;
    }
    if (amount > s[user_index].balance)
    {
        printf("Insufficient balance! Current balance: %d\n", s[user_index].balance);
        return;
    }
    s[user_index].balance -= amount;
    add_transaction(user_index, "Withdrawal", amount);
    printf("Withdrawal successful! Current balance: %d\n", s[user_index].balance);
}

void check_balance(int user_index)
{
    printf("Your current balance is: %d\n", s[user_index].balance);
}

void show_transaction_details(int user_index)
{
    printf("\n=== TRANSACTION HISTORY FOR %s ===\n", s[user_index].name);
    printf("Account Number: %d\n", s[user_index].acc_number);
    printf("Current Balance: %d\n\n", s[user_index].balance);

    if (s[user_index].transaction_count == 0)
    {
        printf("No transactions found.\n");
        return;
    }

    printf("%-4s %-15s %-12s %-15s\n", "ID", "Type", "Amount", "Balance After");
    printf("==================================================\n");

    for (int i = 0; i < s[user_index].transaction_count; i++)
    {
        printf("%-4d %-15s %-12d %-15d\n",s[user_index].transactions[i].transaction_id, s[user_index].transactions[i].type,s[user_index].transactions[i].amount,s[user_index].transactions[i].balance_after);
    }
}

void show_all_users()
{
    if (user_count == 0)
    {
        printf("No accounts exist.\n");
        return;
    }

    printf("\n=== ALL REGISTERED USERS ===\n");
    printf("%-6s %-20s %-10s %-10s\n", "Acc No", "Name", "Balance", "Transactions");
    printf("=====================================================\n");

    for (int i = 0; i < user_count; i++)
    {
        printf("%-6d %-20s %-10d %-10d\n",s[i].acc_number,s[i].name,s[i].balance,s[i].transaction_count);
    }
}

void delete_user()
{
    if (user_count == 0)
    {
        printf("No accounts exist to delete.\n");
        return;
    }

    int inputAcc;
    char inputPin[10];
    char con[10];
    printf("Enter account number to delete: ");
    scanf("%d", &inputAcc);
    printf("Enter PIN: ");
    scanf("%s", inputPin);

    int user_index = find_user(inputAcc, inputPin);
    if (user_index == -1)
    {
        printf("Authentication failed! Account number not found or Incorrect PIN.\n");
        return;
    }

    printf("\nAccount Details:\n");
    printf("Name: %s\n", s[user_index].name);
    printf("Account Number: %d\n", s[user_index].acc_number);
    printf("Balance: %d\n", s[user_index].balance);

    printf("\nAre you sure you want to delete this account? This action cannot be undone.\n");
    printf("Type 'YES' to confirm: ");
    scanf("%s", con);

    if (strcmp(con, "YES") != 0)
    {
        printf("Account deletion cancelled.\n");
        return;
    }
    for (int i = user_index; i < user_count - 1; i++)
    {
        s[i] = s[i + 1];
    }

    user_count--;
    save_users_to_file();
    printf("Account deleted successfully!\n");
}

int main()
{
    int choice, user_index;

    load_users();

    do
    {
        printf("\n================================\n");
        printf("   BANKING SYSTEM MANAGEMENT\n");
        printf("================================\n");
        printf("1. Create Account\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Check Balance\n");
        printf("5. Show Transaction Details\n");
        printf("6. Show All Users\n");
        printf("7. Delete User Account\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            create_account();
            break;

        case 2:
            if (user_count == 0)
            {
                printf("No accounts exist. Please create an account first.\n");
            }
            else if (authenticate_user(&user_index))
            {
                deposit_money(user_index);
            }
            break;

        case 3:
            if (user_count == 0)
            {
                printf("No accounts exist. Please create an account first.\n");
            }
            else if (authenticate_user(&user_index))
            {
                withdraw_money(user_index);
            }
            break;

        case 4:
            if (user_count == 0)
            {
                printf("No accounts exist. Please create an account first.\n");
            }
            else if (authenticate_user(&user_index))
            {
                check_balance(user_index);
            }
            break;

        case 5:
            if (user_count == 0)
            {
                printf("No accounts exist. Please create an account first.\n");
            }
            else if (authenticate_user(&user_index))
            {
                show_transaction_details(user_index);
            }
            break;

        case 6:
            show_all_users();
            break;

        case 7:
            delete_user();
            break;

        case 8:
            printf("Exiting the program.\n");
            break;

        default:
            printf("Invalid choice. Try again.\n");
        }

        if (choice != 8)
        {
            printf("\nPress Enter to continue...");
            getchar();
            getchar();
            system("cls");
        }
    }
    while (choice != 8);

    return 0;
}

