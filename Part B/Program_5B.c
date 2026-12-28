
#include <stdio.h>
#include <string.h>

struct Employee
{
    int emp_no;
    char name[30];
    char designation[30];
    char department[30];
    int active;
};

struct Index
{
    int emp_no;
    int position;
};

struct Employee e[100];
struct Index idx[100];

int n = 0, count = 0;

// Add new employee
void addEmployee()
{
    int i, no;

    printf("Enter Employee Number: ");
    scanf("%d", &no);

    for(i = 0; i < count; i++)
    {
        if(idx[i].emp_no == no)
        {
            printf("Employee already exists!\n");
            return;
        }
    }

    e[n].emp_no = no;

    printf("Enter Name: ");
    scanf(" %[^\n]", e[n].name);

    printf("Enter Designation: ");
    scanf(" %[^\n]", e[n].designation);

    printf("Enter Department: ");
    scanf(" %[^\n]", e[n].department);

    e[n].active = 1;

    idx[count].emp_no = no;
    idx[count].position = n;

    n++;
    count++;

    printf("Employee added successfully!\n");
}

// Search employee using index
void searchEmployee()
{
    int no, i;

    printf("Enter Employee Number to search: ");
    scanf("%d", &no);

    for(i = 0; i < count; i++)
    {
        if(idx[i].emp_no == no)
        {
            int p = idx[i].position;

            if(e[p].active == 1)
            {
                printf("\nEmployee Found!\n");
                printf("Emp No: %d\n", e[p].emp_no);
                printf("Name: %s\n", e[p].name);
                printf("Designation: %s\n", e[p].designation);
                printf("Department: %s\n", e[p].department);
                return;
            }
        }
    }

    printf("Employee not found!\n");
}

// Delete employee
void deleteEmployee()
{
    int no, i;

    printf("Enter Employee Number to delete: ");
    scanf("%d", &no);

    for(i = 0; i < count; i++)
    {
        if(idx[i].emp_no == no)
        {
            int p = idx[i].position;

            if(e[p].active == 1)
            {
                e[p].active = 0;
                printf("Employee deleted successfully!\n");
                return;
            }
        }
    }

    printf("Employee not found!\n");
}

// Display employees by department
void displayDepartment()
{
    char dept[30];
    int i, found = 0;

    printf("Enter Department: ");
    scanf(" %[^\n]", dept);

    printf("\nEmployees in %s Department:\n", dept);

    for(i = 0; i < n; i++)
    {
        if(e[i].active == 1 &&
           strcmp(e[i].department, dept) == 0)
        {
            printf("\nEmp No: %d", e[i].emp_no);
            printf("\nName: %s", e[i].name);
            printf("\nDesignation: %s\n", e[i].designation);
            found = 1;
        }
    }

    if(found == 0)
        printf("No employees found!\n");
}

// Main function
int main()
{
    int choice;

    while(1)
    {
        printf("\n--- EMPLOYEE MANAGEMENT SYSTEM ---\n");
        printf("1. Add Employee\n");
        printf("2. Search Employee\n");
        printf("3. Delete Employee\n");
        printf("4. Display by Department\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                addEmployee();
                break;

            case 2:
                searchEmployee();
                break;

            case 3:
                deleteEmployee();
                break;

            case 4:
                displayDepartment();
                break;

            case 5:
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}
