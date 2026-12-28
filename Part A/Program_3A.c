
#include <stdio.h>
#define MAX 20

int stack[MAX];
int top = -1;

void push()
{
    int item;

    if(top == MAX - 1)
    {
        printf("\nStack Overflow!\n");
        return;
    }

    printf("Enter element: ");
    scanf("%d", &item);

    stack[++top] = item;

    printf("\nElement pushed successfully.\n");
}

void pop()
{
    if(top == -1)
    {
        printf("\nStack Underflow!\n");
        return;
    }

    printf("\nDeleted element: %d\n", stack[top--]);
}

void display()
{
    int i;

    if(top == -1)
    {
        printf("\nStack is Empty.\n");
        return;
    }

    printf("\nStack elements are:\n");

    for(i = top; i >= 0; i--)
    {
        printf("%d\n", stack[i]);
    }

    printf("-----\n");
}

int main()
{
    int choice;

    do
    {
        printf("\n----- STACK OPERATIONS -----");
        printf("\n1. Push");
        printf("\n2. Pop");
        printf("\n3. Display");
        printf("\n4. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                push();
                break;

            case 2:
                pop();
                break;

            case 3:
                display();
                break;

            case 4:
                printf("\nExiting program...\n");
                break;

            default:
                printf("\nInvalid choice!\n");
        }

    } while(choice != 4);

    return 0;
}
