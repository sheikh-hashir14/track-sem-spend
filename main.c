#include <stdio.h>
#include <stdlib.h>

typedef struct{
    int month;
    int date;
    char item[51];
    int price;
}Record;

void delay(int d){
    for(int i=0 ; i<d ; i++){
        for(int j=0 ; j<d ; j++) NULL;
    }
}

void updateBalance(int *bal, int *amt){
    (*bal) += (*amt);
}

//void newRecord(Record *r){
//    FILE *fpar = fopen("")
//}

int main(){
    int balance = 0;
    int *bal = &balance; 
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
            
            case 2:
                printf("\n-----Balance Update-----\n");
                printf("Enter Balance to Add: ");
                int *pkt_mny = (int *) calloc (1, sizeof(int));
                scanf("%d", pkt_mny);
                updateBalance(bal, pkt_mny);
                printf("Balance Updated\n");
                printf("Updated Balance: %d\n", balance);
                free(pkt_mny);
                delay(10000);
                break;
            
            case 3:
            
        }
    }
}