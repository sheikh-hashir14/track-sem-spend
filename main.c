#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct{
    int month;
    int date;
    char item[51];
    float price;
}Record;

void delay(int d){
    for(int i=0 ; i<d ; i++){
        for(int j=0 ; j<d ; j++) NULL;
    }
}

void writeBalance(float bal){
    FILE *fpbw = fopen("balance.txt", "w");
    if(fpbw == NULL){
        printf("File Could not be Opened\n");
        return;
    }
    fprintf(fpbw, "%f", bal);
    printf("File Updated Successfully\n");
    fclose(fpbw);
}

void addBalance(float *bal, int *amt){
    (*bal) += (*amt);
    //printf("In Function: Balance Updated = %.2f\n", (*bal));
    writeBalance(*bal);
}

void removeBalance(float *bal, float amt){
    (*bal) -= amt;
    writeBalance(*bal);
}

int getMonth(){
    int mon;
    do{
        printf("Enter the Month of the expense: ");
        scanf("%d", &mon);
    }
    while(mon < 1 || mon > 12);
    return mon;
}

int getDate(){
    int date;
    do{
        printf("Enter the Date of the Expense: ");
        scanf("%d", &date);
    }
    while(date < 1 || date > 31);
    return date;
}

void getRecord(Record *r){
    r->month = getMonth();
    r->date = getDate();
    printf("Enter the Item name: ");
    while(getchar() != '\n');
    fgets(r->item, sizeof(r->item), stdin);
    r->item[strcspn(r->item, "\n")] = '\0';
    printf("Enter the Expense Cost: ");
    scanf("%f", &r->price);
}

void addRecord(Record *r){
    FILE *fpar = fopen("expenses.txt", "a");

    fprintf(fpar, "%d,%d,%s,%.2f\n", r->month, r->date, r->item, r->price);
    printf("Data Written Successfully\n");
    fclose(fpar);
}

int main(){
    float balance;
    FILE *fpbr = fopen("balance.txt", "r");
    if(fpbr == NULL){
        printf("Unable to Open the Balance File\n");
        balance = 0;
    }
    fscanf(fpbr, "%f", &balance);
    float *bal = &balance; 
    int choice;
    while(1){
        printf("-----SPENDING TRACKER-----\n\n");
        printf("1. New Expense Record\n");
        printf("2. Add Balance\n");
        printf("3. Balance Check\n");
        printf("4. Monthly Spending\n");
        printf("5. Semester Spending\n");
        printf("0. Exit\n");

        printf("Enter your Choice (0-5): ");
        scanf("%d", &choice);
        switch(choice){
            case 0:
                exit(0);
                break;
            
            case 1:{
                printf("-----New Expense Record-----\n");

                Record *rec = (Record *) calloc (1, sizeof(Record));
                if(rec == NULL){
                    printf("Memory Allocation Failed!\n");
                    break;
                }
                else printf("Memory Allocated for new Record\n");

                getRecord(rec);
                addRecord(rec);
                removeBalance(bal, rec->price);
                break;
            }
            
            case 2:
                printf("\n-----Add Balance-----\n");
                printf("Enter Balance to Add: ");
                int *pkt_mny = (int *) calloc (1, sizeof(int));
                
                if(pkt_mny == NULL){
                    printf("Memory Allocation for Pocket Money Failed!\n");
                    return 0;
                }

                scanf("%d", pkt_mny);
                addBalance(bal, pkt_mny);
                printf("Balance Updated\n");
                printf("Updated Balance: %.2f\n\n", balance);
                free(pkt_mny);
                delay(10000);
                break;
            
            case 3:
                printf("\nCurrent Balance: %.2f\n\n", balance);
                break;

            case 4:
                
        }
    }
}