//VS-1 Personal Expense Tracker Crud (petc)
/*variable identifiers, some spaces and control string
 may be altered due to vscode features*/
#include <stdio.h>
#include <stdlib.h>
struct expenditure {
    float expen;
    char date[11];
    int nrec;
}ex;
struct userinfo {
    char user[50], occup[50];
    int age;
    float t_income;
}u;

void input(){
    printf("Enter name: ");
    scanf(" %[^\n]", u.user);
    printf("Enter age: ");
    scanf("%d", &u.age);
    printf("Enter occupation: ");
    scanf(" %[^\n]", u.occup);
    printf("Enter total income: ");
    scanf("%f", &u.t_income);
}

void add(){
    FILE *fp = fopen("recordbook.dat", "ab+"); //ab== previous record +new
    if (fp == NULL)
        return;
    int last_id = 0;
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    if (size != 0) {
        fseek(fp, -(long)sizeof(struct expenditure), SEEK_END);
        fread(&ex, sizeof(struct expenditure), 1, fp);
        last_id = ex.nrec; //pahila ko record paxi ko num, duita same nrec nahos
    }
    char ch;
    do {
        printf("\nAdd Record (Enter 000 in Date to abort)\n");
        printf("Enter Date(DD/MM/YYYY): ");
        scanf(" %10s", ex.date);
        if (ex.date[0]=='0' && ex.date[1]=='0'&& ex.date[2]=='0') break;
        printf("Enter Amount: ");
        scanf("%f", &ex.expen);
        ex.nrec = ++last_id;
        fseek(fp, 0, SEEK_END);
        fwrite(&ex, sizeof(struct expenditure), 1, fp);
        printf("Record %d added. Add another? (y/n): ", ex.nrec);
        scanf(" %c", &ch);
    } while (ch=='y' || ch=='Y');
    fclose(fp);
    printf("-------------------------\n");
}

void edit(){
    FILE *fp = fopen("recordbook.dat", "rb+");
    if (fp == NULL) return;
    int id, found = 0;
    printf("\nEnter nrec to edit (0 to abort): ");
    scanf("%d", &id);
    if (id == 0) { fclose(fp); return; }
    while (fread(&ex, sizeof(struct expenditure), 1, fp)) {
        if (ex.nrec == id) {
            found = 1;
            printf("New Date: ");
            scanf(" %10s", ex.date);
            printf("New Amount: ");
            scanf("%f", &ex.expen);
            fseek(fp, -(long)sizeof(struct expenditure), SEEK_CUR);
            fwrite(&ex, sizeof(struct expenditure), 1, fp);
            printf("Record updated.\n");
            break;
        }
    }
    if (!found) printf("Record not found.\n");
    fclose(fp);
        printf("-------------------------\n");
}

void delete(){
    FILE *fp = fopen("recordbook.dat", "rb");
    if (fp == NULL) return;
    FILE *ft = fopen("temp.dat", "wb");
    if (ft == NULL) {
        fclose(fp);
        return;
    }
    int id, found = 0;
    printf("\nEnter nrec to delete (0 to abort): ");
    scanf("%d", &id);
    if (id == 0) {
        fclose(fp);
        fclose(ft);
        remove("temp.dat");
        return;
    }
    while (fread(&ex, sizeof(struct expenditure), 1, fp) == 1) {
        if (ex.nrec == id) {
            found = 1;
            continue;
        }
        fwrite(&ex, sizeof(struct expenditure), 1, ft);
    }
    fclose(fp);
    fclose(ft);

    if (found) {
        remove("recordbook.dat");
        rename("temp.dat", "recordbook.dat");
        printf("Record deleted.\n");
    } else {
        remove("temp.dat");
        printf("Record not found.\n");
    }
    printf("-------------------------\n");
}

void display() {
    FILE *fp = fopen("recordbook.dat", "rb");
    if (fp == NULL) {
        printf("\nNo records found or unable to open file.\n");
        return;
    }
    float total_exp = 0.0;
    int record_count = 0;
    printf("\nExpense Records \n");
    while (fread(&ex, sizeof(struct expenditure), 1, fp)) {
        printf("ID: %d | Date: %s | Amount: %.2f\n", ex.nrec, ex.date, ex.expen);
        total_exp += ex.expen;
        record_count++;
    }
    fclose(fp);
    if (record_count == 0) {
        printf("No data to display.\n");
        return;
    }
    float rem_income = u.t_income - total_exp;
    float pct_use = 0.0;
    if (u.t_income > 0) {
        pct_use = (total_exp / u.t_income) * 100.0;
    }

    printf("\n Financial Summary\n");
    printf("User: %s | Total Income: %.2f\n", u.user, u.t_income);
    printf("Total Expenditure: %.2f\n", total_exp);
    printf("Remaining Income: %.2f\n", rem_income);
    printf("Percentage Rate of Use: %.2f%%\n", pct_use);
    printf("\n Yearly Projection \n");
    if(rem_income >= 0)
        printf("Estimated Yearly Savings: %.2f\n", rem_income);
    
    else
        printf("Estimated Yearly Debt: %.2f\n", rem_income*(-1)); 
    
    printf("-------------------------\n");
}

int main() {
    int ch;
    input();
    while (1) {
        printf("\n1)Add 2)Delete 3)Edit 4)Display 5)Exit: \n");
        scanf("%d", &ch);
        if (ch == 5) break;
        switch (ch) {
            case 1: 
                add(); 
                break;
            case 2: 
                delete(); 
                break;
            case 3: 
                edit(); 
                break;
            case 4: 
                display(); 
                break;
            default: 
                printf("Invalid choice.\n");
        }
        printf("-------------------------\n");
    }
    return 0;
}