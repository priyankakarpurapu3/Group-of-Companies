#include<stdio.h>
#include<string.h>
#include<stdlib.h>
//Structure
struct Company{
    char name[30];
    int workers,projects;
    float hours,salary,budget,revenue,profit;
};
//function to calculate profit
void calculateProfit(struct Company *c){
    float totalSalary=c->workers*c->salary;
    c->profit=c->revenue-(c->budget+totalSalary);
}
//function to add company details
void addCompany(struct Company company[],int *count){
    printf("\nEnter company name:");
    gets(company[*count].name,sizeof(company[*count].name),stdin);company[*count].name[strcspn(company[*count].name,"\n")]='\0';
    printf("Enter number of workers:");
    scanf("%d",&company[*count].workers);
    printf("Enter working hours per week:");
    scanf("%.2f",&company[*count].hours);
    printf("Enter number of projects:");
    scanf("%d",&company[*count].projects);
    printf("Enter salary per worker:");
    scanf("%.2f",&company[*count].salary);
    printf("Enter  company budget:");
    scanf("%.2f",&company[*count].budget);
    printf("Enetr total revenue:");
    scanf("%.2f",&company[*count].revenue);
    calculateProfit(&company[*count]);
    (*count)++;
    printf("Ocmpany added successfully!\n");
}
//Function to display all company details
void displayCompanies(struct Company company[],int count){
    if(count==0){
        printf("\nNo companies to display\n");
        return;
    }
    printf("\n====== COMPANY DETAILS ======\n");
    for(int i=0;i<count;i++){
        printf("\nComapny %d\n",i+1);
        printf("Name      :%s\n",company[i].name);
        printf("Workers   :%d\n",company[i].workers);
        printf("Hours     :%.2f\n",company[i].hours);
        printf("Projects  :%d\n",company[i].projects);
        printf("Salary    :%.2f\n",company[i].salary);
        printf("Budget    :%.2f\n",company[i].budget);
        printf("Revenue   :%.2f\n",company[i].revenue);
        printf("Profit    :%.2f\n",company[i].profit);
    }
    printf("\nDetails also saved to 'company.txt'.\n");
}
//function to edit an existing company
void editCompany(struct Company company[],int count){
    int index;
    if(count==0){
        printf("\nNo companies to edit!\n");
        return;
    }
    printf("\nEnter company number to edit (1 to %d): ",count);
    scanf("%d",&index);
    getchar();
    if(index < 1 || index > count){
        printf("Invalid company number!\n");
        return;
    }
    index--;
    printf("Editing company:%s\n",company[index].name);
    printf("Enter new number of workers:");
    scanf("%d",&company[index].workers);
    printf("Enter salary per worker:");
    scanf("%f",&company[index].salary);
    printf("Enter  company budget:");
    scanf("%f",&company[index].budget);
    printf("Enetr total revenue:");
    scanf("%f",&company[index].revenue);
    calculateProfit(&company[index]);
    printf("Comapny updated successfully!\n");
}
//function to display all company details
void removeCompany(struct Company company[],int *count){
    int index;
    if(*count==0){
        printf("\nNo companies to remove!\n");
        return;
    }
    printf("\nEnter company number to remove(1 to %d):",*count);
    scanf("%d",&index);
    if(index < 1 || index > *count){
        printf("Invalid number!\n");
        return;
    }
    for(int i=index-1;i<*count-1;i++){
        company[i]=company[i+1];
    }
    (*count)--;
    printf("Comapny removed successfully!\n");
}
//function to save all company details to a text file
void saveToFile(struct Company company[],int count){
    FILE *fp=fopen("companies.txt","w");
    if(fp==NULL){
        printf("Error creating file!\n");
        return;
    }
    fprintf(fp, "====== COMPANY DETAILS ======\n");
    for(int i=0;i<count;i++){
        fprintf(fp,"\nComapny %d\n",i+1);
        fprintf(fp,"Name      :%s\n",company[i].name);
        fprintf(fp,"Workers   :%d\n",company[i].workers);
        fprintf(fp,"Hours     :%.2f\n",company[i].hours);
        fprintf(fp,"Projects  :%d\n",company[i].projects);
        fprintf(fp,"Salary    :%.2f\n",company[i].salary);
        fprintf(fp,"Budget    :%.2f\n",company[i].budget);
        fprintf(fp,"Revenue   :%.2f\n",company[i].revenue);
        fprintf(fp,"Profit    :%.2f\n",company[i].profit);  
    }
    fclose(fp);
}
// Main function
int main(){
    struct Company company[15];
    int count=0;
    int choice;
    do{
        printf("\n======COMPANY MANAGEMENT SYSTEM ======\n");
        printf("1. Add Company\n");
        printf("2. Display Companies\n");
        printf("3. Edit Company\n");
        printf("4. Remove Company\n");
        printf("5.Exit\n");
        printf("Enter your choice:");
        scanf("%d",&choice);
        getchar();
        switch(choice){
            case 1: addCompany(company,&count); break;
            case 2: displayCompanies(company,count);  saveToFile(company,count);  break;
            case 3: editCompany(company,count); break;
            case 4: removeCompany(company,&count);  break;
            case 5: printf("Exit"); break;
            default: printf("Invalid choice! Please try again.\n");
        }
    }while(choice!=5);
}