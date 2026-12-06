#include <stdio.h>
#include <stdlib.h>

typedef struct{
    int month;
    int date;
    char item[51];
    int price;
}Record;

void newDay(int *bal, int *amt){
    (*bal) += (*amt);
}

//void newRecord(Record *r){
//    FILE *fpar = fopen("")
//}

int main(){

    int exit = 0;
    int choice;
    while(!exit){
        printf("-----SPENDING TRACKER-----\n");
        printf("1. New Record\n");
        printf("2. New Daily Balance Update\n");
        printf("3. New Monthly Balance Update\n");
        printf("4. Balance Check\n");
        printf("5. Monthly Spending\n");
        printf("6. Semester Spending\n");
        printf("0. Exit\n");

        printf("Enter your Choice (0-6): ");
        scanf("%d", &choice);
        switch(choice){
            case 0:
                exit = 1;
                break;
            
            case 1:
            
            case 2:
                printf("\n----- New Daily Balance Update-----\n");
                printf("Enter Balance to Add: ");
                int *pkt_mny = (int *) calloc (1, sizeof(int));
                scanf("%d", pkt_mny);
                newDay(&bal, &pkt_mny);
                printf("Balance Updated\n")
                break;
        }
    }
}