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

int loadData(Record **recs, int *cap, int *count){
    FILE *fprr = fopen("expenses.txt", "r");
    //VALIDITY CHECK
    if(fprr == NULL){
        printf("ERROR: Couldn't Open Expenses.txt to Read\nexpenses.txt does not exist\nTIP: Add a New record to create expenses.txt\n");
        return 0;
    }
    
    while(1){
        Record r;

        // IF READ ERROR
        if(fscanf(fprr, "%d,%d,%50[^,],%f", &r.month, &r.date, r.item, &r.price) != 4){
            break;
        }

        // IF FULL, REALLOC
        if(*count == *cap){
            int newCap = *cap * 2;
            Record *temp = (Record *) realloc (*recs, newCap * sizeof(Record));
            if(temp == NULL){
                printf("ERROR: Memory Reallocation for Additional Data Read Failed. Only Read %d Records\n", *cap);
                return 2;
            }
            else{
                *recs = temp;
                *cap = newCap;
            }
        }

        // READ AND APPEND
        (*recs)[*count] = r;
        (*count) ++;
    }
    fclose(fprr);
    return 0;
}

void writeBalance(float bal){

    // OPEN FILE AND VALIDATE
    FILE *fpbw = fopen("balance.txt", "w");
    if(fpbw == NULL){
        printf("File Could not be Opened\n");
        return;
    }

    // WRITE DATA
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


// INPUT MONTH AND VALIDATE
int getMonth(){
    int mon;
    do{
        printf("Enter the Month of the expense: ");
        scanf("%d", &mon);
        if(mon < 1 || mon > 12) printf("Invalid Month. Enter 1-12\n");
    }
    while(mon < 1 || mon > 12);
    return mon;
}

// INOUT DATE AND VALIDATE
int getDate(){
    int date;
    do{
        printf("Enter the Date of the Expense: ");
        scanf("%d", &date);
        if(date < 1 || date > 31) printf("Invalid Date. Enter 1-31\n");
    }
    while(date < 1 || date > 31);
    return date;
}

// INPUT A FULL RECORD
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

    // FOR RECORDS ARRAY
    int cap = 25;
    int count = 0;
    Record *recs = (Record *) calloc (cap, sizeof(Record));
    if(recs == NULL){
        printf("ERROR: Could Not Allocate Memory for Records Array\n");
        return 1;   
    }
    if(loadData(&recs, &cap, &count)!=0){
        printf("Error Occurred in Loading the Expenses. Exiting\n");
        exit(0);
    }
    else{
        printf("Loaded %d Expense Records\n", count);
    }


    // READ BALANCE TO VARIABLE
    float balance;
    FILE *fpbr = fopen("balance.txt", "r");
    if(fpbr == NULL){
        printf("Unable to Open the Balance File\n");
        balance = 0;
    }
    else{
        fscanf(fpbr, "%f", &balance);
        fclose(fpbr);
    }
    float *bal = &balance; 

    // MAIN MENU LOOP
    int choice;
    while(1){
        printf("\n-----SPENDING TRACKER-----\n\n");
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
                // EXIT CASE
                free(recs);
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

                // ADDING TO THE ARRAY ASWELL
                if(count == cap){
                    int newCap = cap + 10;
                    Record *temp = (Record *) realloc (recs, newCap * sizeof(Record));
                    if(temp == NULL){
                        printf("ERROR: Mmemory Allocation for Additional Record Failed");
                        return 1;
                    }
                    else{
                        recs = temp;
                        cap = newCap;
                    }
                }
                recs[count] = *rec;
                count++;

                // CUT FROM BALANCE THE EXPENSE
                removeBalance(bal, rec->price);
                free(rec);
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
                // CURRENT BALANCE CASE
                printf("\nCurrent Balance: %.2f\n\n", balance);
                break;

            case 4:
                // CALCULTE SPENDING FOR A MONTH CASE
                printf("-----MONTH-WISE SPENDING CHECK-----\n");
                int mon;
                int count_of_expenses = 0;
                float tot_mon_exp = 0;
                mon = getMonth();
                for(int i=0 ; i<count ; i++){
                    if(recs[i].month == mon){
                        count_of_expenses++;
                        tot_mon_exp += recs[i].price;
                    }
                }
                printf("%d expenses for the Month %d\n", count_of_expenses, mon);
                printf("Total Spending: %.2f\n", tot_mon_exp);
                break;

            case 5:
                printf("-----FULL SEMESTER SPENDING CHECK-----\n");
                float tot_exp = 0;
                for(int i=0 ; i<count ; i++){
                    tot_exp += recs[i].price;
                }
                printf("Total Spending for this Semester: %.2f\n", tot_exp);
                break;

            default:
                printf("ERROR: Invalid Choice Entry. Enter a Value from 0 to 6\n");
        }
    }
    return 0;
}