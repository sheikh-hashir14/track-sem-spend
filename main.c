#include <stdio.h>
#include <stdlib.h>

#define daily_pocket_money 500

typedef struct{
    int month;
    int date;
    char item[51];
    int price;
}Record;

void newDay(int *bal){
    (*bal) += 500;
}

void newRecord(int)
int main(){

    int exit = 0;
    int choice;
    while(!exit){
        printf("-----SPENDING TRACKER-----\n");
        printf("1. New Record\n");
        printf("2. New Day\n");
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


        }
    }
}