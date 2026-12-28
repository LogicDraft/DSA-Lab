
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct student
{
    char usn[20];
    char name[50];
    int sem;
    char dept[20];
    struct student *next;
};

struct student *head = NULL;

void create()
{
    struct student *newnode, *temp;
    int n, i;

    printf("Enter number of students: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++)
    {
        newnode = (struct student *)malloc(sizeof(struct student));

        printf("\nEnter USN: ");
        scanf("%s", newnode->usn);

        printf("Enter Name: ");
        scanf(" %[^\n]", newnode->name);

        printf("Enter Semester: ");
        scanf("%d", &newnode->sem);

        printf("Enter Department: ");
        scanf("%s", newnode->dept);

        newnode->next = NULL;

        if(head == NULL)
        {
            head = newnode;
        }
        else
        {
            temp = head;

            while(temp->next != NULL)
                temp = temp->next;

            temp->next = newnode;
        }
    }

    printf("\nStudent records created successfully.\n");
}

void display()
{
    struct student *temp = head;

    if(head == NULL)
    {
        printf("\nList is Empty.\n");
        return;
    }

    printf("\nUSN\tName\tSemester\tDepartment\n");

    while(temp != NULL)
    {
        printf("%s\t%s\t%d\t\t%s\n",
               temp->usn, temp->name,
               temp->sem, temp->dept);

        temp = temp->next;
    }
}

void displaySemester()
{
    struct student *temp = head;
    int sem, found = 0;

    printf("Enter Semester: ");
    scanf("%d", &sem);

    if(sem < 1 || sem > 8)
    {
        printf("\nInvalid Semester.\n");
        return;
    }

    while(temp != NULL)
    {
        if(temp->sem == sem)
        {
            printf("\nUSN: %s", temp->usn);
            printf("\nName: %s", temp->name);
            printf("\nSemester: %d", temp->sem);
            printf("\nDepartment: %s\n", temp->dept);

            found = 1;
        }

        temp = temp->next;
    }

    if(!found)
        printf("\nNo students found in this semester.\n");
}

void insertAfter()
{
    struct student *temp, *newnode;
    char searchName[50];

    printf("Enter student name after which to insert: ");
    scanf(" %[^\n]", searchName);

    temp = head;

    while(temp != NULL &&
          strcmp(temp->name, searchName) != 0)
    {
        temp = temp->next;
    }

    if(temp == NULL)
    {
        printf("\nStudent not found.\n");
        return;
    }

    newnode = (struct student *)malloc(sizeof(struct student));

    printf("Enter USN: ");
    scanf("%s", newnode->usn);

    printf("Enter Name: ");
    scanf(" %[^\n]", newnode->name);

    printf("Enter Semester: ");
    scanf("%d", &newnode->sem);

    printf("Enter Department: ");
    scanf("%s", newnode->dept);

    if(newnode->sem < 1 || newnode->sem > 8)
    {
        printf("\nInvalid Semester.\n");
        free(newnode);
        return;
    }

    newnode->next = temp->next;
    temp->next = newnode;

    printf("\nStudent inserted successfully.\n");
}

void deleteStudent()
{
    struct student *temp, *prev;
    char usn[20];

    if(head == NULL)
    {
        printf("\nList is Empty.\n");
        return;
    }

    printf("Enter USN to delete: ");
    scanf("%s", usn);

    temp = head;
    prev = NULL;

    while(temp != NULL && strcmp(temp->usn, usn) != 0)
    {
        prev = temp;
        temp = temp->next;
    }

    if(temp == NULL)
    {
        printf("\nStudent not found.\n");
        return;
    }

    if(prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;

    free(temp);

    printf("\nStudent record deleted successfully.\n");
}

int main()
{
    int choice;

    do
    {
        printf("\n===== STUDENT RECORD MANAGEMENT =====");
        printf("\n1. Create Student Records");
        printf("\n2. Display All Student Records");
        printf("\n3. Display Students by Semester");
        printf("\n4. Insert Student After Given Name");
        printf("\n5. Delete Student by USN");
        printf("\n6. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                create();
                break;

            case 2:
                display();
                break;

            case 3:
                displaySemester();
                break;

            case 4:
                insertAfter();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                printf("\nExiting Program...\n");
                break;

            default:
                printf("\nInvalid Choice!\n");
        }

    } while(choice != 6);

    return 0;
}
