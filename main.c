#include <stdio.h>
#include <stdlib.h>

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

void updateBalance(float *bal, int *amt){
    (*bal) += (*amt);

    printf("In FUnction: Balance Updated = %.2f\n", (*bal));

    FILE *fpbw = fopen("balance.txt", "w");
    fprintf(fpbw, "%f", *bal);
    printf("File Updated Successfully\n");
    fclose(fpbw);
}

void newRecord(Record *r){
    FILE *fpar = fopen("expenses.txt", "a");

    fprintf(fpar, "%d %d %s %.2f\n", r->month, r->date, r->item, r->price);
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

int main(){
    FILE *fpbr = fopen("balance.txt", "r");
    float balance;
    fscanf(fpbr, "%f", &balance);
    float *bal = &balance; 
    int exit = 0;
    int choice;
    while(!exit){
        printf("-----SPENDING TRACKER-----\n");
        printf("1. New Record\n");
        printf("2. New Daily Balance Update\n");
        printf("3. Balance Check\n");
        printf("4. Monthly Spending\n");
        printf("5. Semester Spending\n");
        printf("0. Exit\n");

        printf("Enter your Choice (0-5): ");
        scanf("%d", &choice);
        switch(choice){
            case 0:
                exit = 1;
                break;
            
            case 1:
                Record *rec = (Record *) calloc (1, sizeof(Record));
                if(rec == NULL){
                    printf("Memory Allocation Failed!\n");
                    return 0;
                }
                else printf("Memory Allocated for new Record\n");

                rec->month = getMonth();
                rec->date = getDate();
            
            case 2:
                printf("\n-----Balance Update-----\n");
                printf("Enter Balance to Add: ");
                int *pkt_mny = (int *) calloc (1, sizeof(int));
                
                if(pkt_mny == NULL){
                    printf("Memory Allocation for Pocket Money Failed!\n");
                    return 0;
                }

                scanf("%d", pkt_mny);
                updateBalance(bal, pkt_mny);
                printf("Balance Updated\n");
                printf("Updated Balance: %.2f\n", balance);
                free(pkt_mny);
                delay(10000);
                break;
            
            case 3:

        }
    }
}