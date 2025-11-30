#include <stdio.h>
#include <string.h>

typedef struct {
    char date[20];
    char type[20];
    float amount;
} Transaction;

typedef struct {
    char name[50];
    char accountType[20];
    float balance;
    float interestRate;
    float minBalance;
    char creationDate[20];
    char lastTransactionDate[20];
    Transaction history[100];
    int transactionCount;
} BankAccount;

void setAccountRules(BankAccount *acc) {
    if(strcmp(acc->accountType, "Savings")==0){
        acc->interestRate = 4.0;
        acc->minBalance = 1000;
    } 
    else if(strcmp(acc->accountType, "Current")==0){
        acc->interestRate = 0.0;
        acc->minBalance = 5000;
    } 
    else if(strcmp(acc->accountType, "Fixed")==0){
        acc->interestRate = 7.0;
        acc->minBalance = 10000;
    }
}

void deposit(BankAccount *acc){
    float amt;
    char date[20];
    printf("Enter deposit amount: ");
    scanf("%f", &amt);
    printf("Enter date (DD-MM-YYYY): ");
    scanf("%s", date);

    acc->balance += amt;

    strcpy(acc->history[acc->transactionCount].date, date);
    strcpy(acc->history[acc->transactionCount].type, "Deposit");
    acc->history[acc->transactionCount].amount = amt;
    acc->transactionCount++;

    strcpy(acc->lastTransactionDate, date);

    printf("Amount deposited successfully!\n");
}

void withdraw(BankAccount *acc){
    float amt;
    char date[20];
    printf("Enter withdrawal amount: ");
    scanf("%f", &amt);

    if(acc->balance - amt < acc->minBalance){
        printf("Withdrawal denied! Minimum balance rule violated.\n");
        return;
    }

    printf("Enter date (DD-MM-YYYY): ");
    scanf("%s", date);

    acc->balance -= amt;

    strcpy(acc->history[acc->transactionCount].date, date);
    strcpy(acc->history[acc->transactionCount].type, "Withdrawal");
    acc->history[acc->transactionCount].amount = amt;
    acc->transactionCount++;

    strcpy(acc->lastTransactionDate, date);

    printf("Withdrawal successful!\n");
}

void display(BankAccount acc){
    printf("\n--- Account Details ---\n");
    printf("Name: %s\n", acc.name);
    printf("Account Type: %s\n", acc.accountType);
    printf("Balance: %.2f\n", acc.balance);
    printf("Interest Rate: %.1f%%\n", acc.interestRate);
    printf("Minimum Balance: %.2f\n", acc.minBalance);
    printf("Account Created On: %s\n", acc.creationDate);
    printf("Last Transaction On: %s\n", acc.lastTransactionDate);

    printf("\nTransaction History:\n");
    printf("Date\t\tType\t\tAmount\n");
    printf("----------------------------------------\n");

    for(int i=0; i<acc.transactionCount; i++){
        printf("%s\t%s\t%.2f\n",
               acc.history[i].date,
               acc.history[i].type,
               acc.history[i].amount);
    }
}

int main(){
    BankAccount acc;
    acc.transactionCount = 0;

    printf("Enter Account Holder Name: ");
    scanf(" %[^\n]", acc.name);
    printf("Enter Account Type (Savings/Current/Fixed): ");
    scanf("%s", acc.accountType);
    setAccountRules(&acc);
    printf("Enter Opening Balance: ");
    scanf("%f", &acc.balance);
    printf("Enter Account Creation Date (DD-MM-YYYY): ");
    scanf("%s", acc.creationDate);
    strcpy(acc.lastTransactionDate, acc.creationDate);

    int choice;
    do {
        printf("\n--- MENU ---\n");
        printf("1. Deposit\n");
        printf("2. Withdraw\n");
        printf("3. Display Account Details\n");
        printf("4. Exit\n");
        printf("Choose option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: deposit(&acc); break;
            case 2: withdraw(&acc); break;
            case 3: display(acc); break;
            case 4: printf("Exiting...\n"); break;
            default: printf("Invalid option!\n");
        }
    }while(choice != 4);

    return 0;
}

