#include <stdio.h>
#include <string.h>

struct account
{
    int accNo;
    char name[30];
    float balance;
};

int main() 
{
    struct account a;
    FILE *fp, *temp;
    int choice, acc, found = 0;
    float amount;
    char name[30];

    do 
    {
        printf("\n===== BANKING SYSTEM =====\n");

        printf("1. Create Account\n");
        printf("2. View All Accounts\n");
        printf("3. Deposit Money\n");
        printf("4. Withdraw Money\n");
        printf("5. Check Balance\n");
        printf("6. Transfer Money\n");
        printf("7. Search Account\n");
        printf("8. Delete Account\n");
        printf("9. Exit\n");
        printf("Enter choice: ");

        scanf("%d", &choice);

        switch(choice) 
        {

        case 1:
            fp = fopen("bank.txt", "a");
            printf("Enter Account No: ");
            scanf("%d", &a.accNo);
            printf("Enter Name: ");
            scanf("%s", a.name);
            printf("Enter Balance: ");
            scanf("%f", &a.balance);
            fprintf(fp, "%d %s %.2f\n", a.accNo, a.name, a.balance);
            fclose(fp);
            printf("✅ Account Created\n");
            break;

        case 2:
            fp = fopen("bank.txt", "r");
            printf("\nAccNo  Name  Balance\n");
            while(fscanf(fp, "%d %s %f", &a.accNo, a.name, &a.balance) != EOF) 
            {
                printf("%d  %s  %.2f\n", a.accNo, a.name, a.balance);
            }
            fclose(fp);
            break;

        case 3:
            printf("Enter Account No: ");
            scanf("%d", &acc);
            printf("Enter Amount: ");
            scanf("%f", &amount);

            fp = fopen("bank.txt", "r");
            temp = fopen("temp.txt", "w");

            while(fscanf(fp, "%d %s %f", &a.accNo, a.name, &a.balance) != EOF)
            {
                if(a.accNo == acc)
                {
                    a.balance += amount;
                    found = 1;
                }
                fprintf(temp, "%d %s %.2f\n", a.accNo, a.name, a.balance);
            }
            fclose(fp);
            fclose(temp);
            remove("bank.txt");
            rename("temp.txt", "bank.txt");

            if(found) printf("✅ Deposit Successful\n");
            else printf("❌ Account Not Found\n");
            found = 0;
            break;

        case 4:
            printf("Enter Account No: ");
            scanf("%d", &acc);
            printf("Enter Amount: ");
            scanf("%f", &amount);

            fp = fopen("bank.txt", "r");
            temp = fopen("temp.txt", "w");

            while(fscanf(fp, "%d %s %f", &a.accNo, a.name, &a.balance) != EOF)
            {
                if(a.accNo == acc && a.balance >= amount)
                {
                    a.balance -= amount;
                    found = 1;
                }
                fprintf(temp, "%d %s %.2f\n", a.accNo, a.name, a.balance);
            }
            fclose(fp);
            fclose(temp);
            remove("bank.txt");
            rename("temp.txt", "bank.txt");

            if(found) printf("✅ Withdrawal Successful\n");
            else printf("❌ Insufficient Balance / Invalid Account\n");
            found = 0;
            break;

        case 5:
            printf("Enter Account No: ");
            scanf("%d", &acc);
            fp = fopen("bank.txt", "r");
            while(fscanf(fp, "%d %s %f", &a.accNo, a.name, &a.balance) != EOF)
            {
                if(a.accNo == acc)
                {
                    printf("Balance: %.2f\n", a.balance);
                    found = 1;
                }
            }
            fclose(fp);
            if(!found) printf("❌ Account Not Found\n");
            found = 0;
            break;

        case 6:
        {
            int to;
            printf("From Account: ");
            scanf("%d", &acc);
            printf("To Account: ");
            scanf("%d", &to);
            printf("Amount: ");
            scanf("%f", &amount);

            fp = fopen("bank.txt", "r");
            temp = fopen("temp.txt", "w");

            while(fscanf(fp, "%d %s %f", &a.accNo, a.name, &a.balance) != EOF)
            {
                if(a.accNo == acc && a.balance >= amount)
                    a.balance -= amount;
                else if(a.accNo == to)
                    a.balance += amount;
                fprintf(temp, "%d %s %.2f\n", a.accNo, a.name, a.balance);
            }

            fclose(fp);
            fclose(temp);
            remove("bank.txt");
            rename("temp.txt", "bank.txt");

            printf("✅ Transfer Completed\n");
            break;
        }

        case 7:
            printf("Enter Name: ");
            scanf("%s", name);
            fp = fopen("bank.txt", "r");
            while(fscanf(fp, "%d %s %f", &a.accNo, a.name, &a.balance) != EOF)
            {
                if(strcmp(a.name, name) == 0)
                {
                    printf("%d %s %.2f\n", a.accNo, a.name, a.balance);
                    found = 1;
                }
            }
            fclose(fp);
            if(!found) printf("❌ No Record Found\n");
            found = 0;
            break;

        case 8:
            printf("Enter Account No to Delete: ");
            scanf("%d", &acc);

            fp = fopen("bank.txt", "r");
            temp = fopen("temp.txt", "w");

            while(fscanf(fp, "%d %s %f", &a.accNo, a.name, &a.balance) != EOF)
            {
                if(a.accNo != acc)
                    fprintf(temp, "%d %s %.2f\n", a.accNo, a.name, a.balance);
                else
                    found = 1;
            }

            fclose(fp);
            fclose(temp);
            remove("bank.txt");
            rename("temp.txt", "bank.txt");

            if(found) printf("✅ Account Deleted\n");
            else printf("❌ Account Not Found\n");
            found = 0;
            break;

        case 9:
            printf("Thank You!\n");
            break;

        default:
            printf("❌ Invalid Choice\n");
        }

    } while(choice != 9);

    return 0;
}