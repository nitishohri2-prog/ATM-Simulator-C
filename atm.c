#include<stdio.h>
struct account{
    int accNo;
    int pin;
    float balance;
};

struct account users[100];
int total_users = 0;

//Function declarations
void createAccount();
int login();
void deleteAccount();
void saveToFile();
void loadFromFile();
void transferMoney(int sender_index);
void changePin(int user_index);
void miniStatement(int user_index);



void createAccount()
{
    if(total_users >= 100)
    {
        printf("\n Maximum number of accounts reached!");
        return;
    }
    printf("\n ---- CREATE ACCOUNT ----");
    users[total_users].accNo = total_users + 1001;

    printf("\n SET PIN: ");
    scanf("%d", &users[total_users].pin);

    users[total_users].balance = 0;

    printf("\n Account created successfully");
    printf("\n Your Account Number : %d", users[total_users].accNo);

    total_users++;
    saveToFile();
}

int login()
{
    int accNo, pin;
    int i;
    int attempts = 0;

    while(attempts < 3)
    {
        int found =0;
        int current_user_index = -1;
    printf("\n --- Login ---");
    printf("\n Enter Account Number");
    scanf("%d", &accNo);

    printf("\n Enter PIN :");
    scanf("%d", &pin);

    for(i = 0; i < total_users; i++)
    {
        if(users[i].accNo == accNo && users[i].pin == pin)
        {
            found = 1;
            current_user_index = i;
            break;
        }
    }       
        if(found == 1)
        {
            printf("\n Login Successful!");

            int choice;
            float amount;

            do
            {
                printf("\n --- ATM Menu ---");
                printf("\n 1. Check Balance");
                printf("\n 2. Deposit");
                printf("\n 3. Withdraw");
                printf("\n 4. transfer Money");
                printf("\n 5. Change PIN");
                printf("\n 6. Mini Statement");
                printf("\n 7. Logout");
                printf("\n Enter Choice");
                scanf("%d", &choice);

                switch(choice)
                {
                    case 1:
                        printf("\n Balance: %.2f", users[current_user_index].balance);
                        break;

                    case 2:
                        printf("\n Enter amount:");
                        scanf("%f", &amount);
                        if(amount > 0)
                        {
                            users[current_user_index].balance += amount;
                            printf("\n Deposited!");
                            saveToFile();
                        }
                        else
                        {
                            printf("\n Invalid Amount!");
                        }
                        break;

                    case 3:
                        printf("\n Enter Amount");
                        scanf("%f", &amount);
                        if(amount > users[current_user_index].balance)
                        {
                            printf("\n Insufficient Balance!");
                        }
                        else if(amount <= 0)
                        {
                            printf("\n Invalid Amount");
                        }
                        else
                        {
                            users[current_user_index].balance -= amount;
                            printf("\n Withdrawn!");
                            printf("\n Remaining Balance: %.2f", users[current_user_index].balance);
                            saveToFile();
                        }
                        break;

                        case 4:
                            transferMoney(current_user_index);
                            saveToFile();
                            break;

                        case 5:
                            changePin(current_user_index);
                            saveToFile();
                            break;

                        case 6:
                            miniStatement(current_user_index);
                            saveToFile();
                            break;

                        case 7:
                            printf("\n Logging out...");
                            break;

                        default:
                             printf("\n Invalid Choice");
                             break;
                }
            }while(choice != 7);

            return 1; // Successful login
        }

        else
        {
            attempts++;
            printf("\n Invalid Account Number or PIN!");

            if(attempts < 3)
            {
                printf("\n Attempts left: %d", 3 - attempts);
            }
        }
    
    }
   
        /* If while loop exits (attempts >= 3), block account */
        printf("\n Account Blocked due to multiple failed login attempts!");
        return 0;
}

void deleteAccount()
{
    int accNo, pin;
    int i;
    int found = 0;

    printf("\n --- Delete Account ---");
    printf("\n Enter Account Number: ");
    scanf("%d", &accNo);

    printf("\n Enter PIN: ");
    scanf("%d", &pin);

    for(i = 0; i < total_users; i++)
    {
        if(users[i].accNo == accNo && users[i].pin == pin)
        {
            found = 1;
            break;
        }
    }

    if(found)
    {
        for(int j = i; j < total_users - 1; j++)
        {
            users[j] = users[j + 1];
        }
        total_users--;
        printf("\n Account deleted successfully!");
        saveToFile();
    }
    else
    {
        printf("\n Invalid Account Number or PIN!");
    }
}

void transferMoney(int sender_index)
{
    int recipient_accNo;
    float amount;
    int found = 0;

    printf("\n --- Transfer Money ---");
    printf("\n Enter Recipient Account Number: ");
    scanf("%d", &recipient_accNo);
    printf("\n Enter Amount: ");
    scanf("%f", &amount);

    if(amount <= 0)
    {
        printf("\n Invalid Amount!");
        return;
    }
    if(amount > users[sender_index].balance)
    {
        printf("\n Insufficient Balance!");
        return;
    }
    for(int i = 0; i < total_users; i++)
    {
        if(users[i].accNo == recipient_accNo)
        {
            found = 1;
            users[i].balance += amount;
            users[sender_index].balance -= amount;
            printf("\n Transfer Successful!");
            printf("\n Your Remaining Balance: %.2f", users[sender_index].balance);
            return;
        }
    }
    if(!found)
    {
        printf("\n Recipient Account Not Found!");
    }
}

void changePin(int user_index)
{
    int new_pin, old_pin;
    printf("\n --- Change PIN ---");
    printf("\n Enter Old PIN: ");
    scanf("%d", &old_pin);

    if(old_pin == users[user_index].pin)
    {
         printf("\n Enter New PIN: ");
        scanf("%d", &new_pin);

        users[user_index].pin = new_pin;
        printf("\n PIN changed successfully!");

    }

    else
    {
        printf("\n Incorrect Old PIN!");
    }
}

void miniStatement(int user_index)
{
    printf("\n --- Mini Statement ---");
    printf("\n Account Number: %d", users[user_index].accNo);
    printf("\n Current Balance: %.2f", users[user_index].balance);
}

void saveToFile()
{
    FILE *fp = fopen("accounts.txt", "w");
    if (fp == NULL)
    {
        printf("\n Unable to save accounts to file.\n");
        return;
    }

    for (int i = 0; i < total_users; i++)
    {
        fprintf(fp, "%d %d %.2f\n", users[i].accNo, users[i].pin, users[i].balance);
    }

    fclose(fp);
}

void loadFromFile()
{
    FILE *fp = fopen("accounts.txt", "r");
    if (fp == NULL)
    {
        return;
    }

    while (fscanf(fp, "%d %d %f", &users[total_users].accNo,
                 &users[total_users].pin,
                 &users[total_users].balance) == 3)
    {
        total_users++;
        if (total_users >= 100)
        {
            break;
        }
    }

    fclose(fp);
}

int main(void)
{
    int choice;
    loadFromFile();

    do
    {
        printf("\n\n === ATM SYSTEM === ");
        printf("\n 1. Create Account");
        printf("\n 2. Login");
        printf("\n 3. delete Account");
        printf("\n 4. Exit");
        printf("\n Enter Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                createAccount();
                break;

            case 2:
                login();
                break;

            case 3:
                deleteAccount();
                break;

            case 4:
                saveToFile();
                printf("\n THANK YOU !");
                break;

            default:
                printf("\n Invalid Choice");
                break;
        }
    } while (choice != 4);

    return 0;
}
