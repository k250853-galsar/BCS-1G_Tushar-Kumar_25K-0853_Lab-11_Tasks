#include <stdio.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
    char department[20];
    char designation[20];
    float salary;
    int joinYear;
    char phone[20];
    char email[50];
} Employee;

int calculateExperience(int joinYear){
    int currentYear=2025;
    return currentYear-joinYear;
}

void displayEmployee(Employee e){
    printf("\nID: %d\n", e.id);
    printf("Name: %s\n", e.name);
    printf("Department: %s\n", e.department);
    printf("Designation: %s\n", e.designation);
    printf("Salary: %.2f\n", e.salary);
    printf("Joining Year: %d\n", e.joinYear);
    printf("Experience: %d years\n", calculateExperience(e.joinYear));
    printf("Phone: %s\n", e.phone);
    printf("Email: %s\n", e.email);
}

void departmentSalaryStats(Employee emp[], int n) {
    float it=0, hr=0, finance=0, marketing=0, ops=0;

    for(int i=0; i<n; i++){
        if(strcmp(emp[i].department, "IT")==0) it+=emp[i].salary;
        else if(strcmp(emp[i].department, "HR")==0) hr+=emp[i].salary;
        else if(strcmp(emp[i].department, "Finance")==0) finance+=emp[i].salary;
        else if(strcmp(emp[i].department, "Marketing")==0) marketing+=emp[i].salary;
        else if(strcmp(emp[i].department, "Operations")==0) ops+=emp[i].salary;
    }

    printf("\nDepartment-wise Salary Statistics:\n");
    printf("IT: %.2f\n", it);
    printf("HR: %.2f\n", hr);
    printf("Finance: %.2f\n", finance);
    printf("Marketing: %.2f\n", marketing);
    printf("Operations: %.2f\n", ops);
}

void appraisal(Employee emp[], int n){
    int id, percent;
    printf("Enter Employee ID for appraisal: ");
    scanf("%d", &id);

    printf("Enter performance increment (5-15%%): ");
    scanf("%d", &percent);

    if(percent<5 || percent>15) {
        printf("Invalid increment!\n");
        return;
    }

    for(int i=0; i<n; i++){
        if(emp[i].id == id){
            emp[i].salary+=emp[i].salary*percent/100.0;
            printf("Salary updated successfully!\n");
            return;
        }
    }
    printf("Employee not found!\n");
}

void searchByDepartment(Employee emp[], int n){
    char dept[20];
    printf("Enter department: ");
    scanf("%s", dept);

    printf("\nEmployees in %s Department:\n", dept);
    for(int i=0; i<n; i++){
        if(strcmp(emp[i].department, dept)==0)
            displayEmployee(emp[i]);
    }
}

void searchByDesignation(Employee emp[], int n){
    char desig[20];
    printf("Enter designation: ");
    scanf("%s", desig);

    printf("\nEmployees with designation %s:\n", desig);
    for (int i=0; i<n; i++){
        if(strcmp(emp[i].designation, desig)==0)
            displayEmployee(emp[i]);
    }
}

void searchByExperience(Employee emp[], int n) {
    int exp;
    printf("Enter minimum years of experience: ");
    scanf("%d", &exp);

    printf("\nEmployees with >= %d years experience:\n", exp);
    for (int i=0; i<n; i++){
        if(calculateExperience(emp[i].joinYear)>=exp)
            displayEmployee(emp[i]);
    }
}

void promotionEligible(Employee emp[], int n){
    printf("\nEmployees eligible for promotion (>3 years experience):\n");
    for(int i=0; i<n; i++){
        if(calculateExperience(emp[i].joinYear)>3)
            displayEmployee(emp[i]);
    }
}

int main(){
    Employee emp[100];
    int n;

    printf("Enter number of employees: ");
    scanf("%d", &n);

    for (int i=0; i<n; i++) {
        printf("\nEnter details of Employee %d:\n", i+1);
        printf("ID: ");
        scanf("%d", &emp[i].id);
        printf("Name: ");
        scanf(" %[^\n]", emp[i].name);
        printf("Department (IT/HR/Finance/Marketing/Operations): ");
        scanf("%s", emp[i].department);
        printf("Designation (Intern/Junior/Senior/Manager/Director): ");
        scanf("%s", emp[i].designation);
        printf("Salary: ");
        scanf("%f", &emp[i].salary);
        printf("Joining Year: ");
        scanf("%d", &emp[i].joinYear);
        printf("Phone: ");
        scanf("%s", emp[i].phone);
        printf("Email: ");
        scanf("%s", emp[i].email);
    }

    int choice;
    do {
        printf("\n========= MENU =========\n");
        printf("1. Department-wise Salary Stats\n");
        printf("2. Annual Appraisal\n");
        printf("3. Search by Department\n");
        printf("4. Search by Designation\n");
        printf("5. Search by Experience\n");
        printf("6. Promotion Eligibility\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice){
            case 1: departmentSalaryStats(emp, n); break;
            case 2: appraisal(emp, n); break;
            case 3: searchByDepartment(emp, n); break;
            case 4: searchByDesignation(emp, n); break;
            case 5: searchByExperience(emp, n); break;
            case 6: promotionEligible(emp, n); break;
            case 7: printf("Exiting...\n"); break;
            default: printf("Invalid option!\n");
        }
    }while(choice!=7);

    return 0;
}

