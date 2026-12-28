
#include <stdio.h>
#define MAX 5

int queue[MAX];
int front = -1, rear = -1;

void addJob()
{
    int job;

    if(rear == MAX - 1)
    {
        printf("\nQueue Overflow!\n");
        return;
    }

    printf("Enter Print Job ID: ");
    scanf("%d", &job);

    if(front == -1)
        front = 0;

    queue[++rear] = job;

    printf("\nPrint job added successfully.\n");
}

void processJob()
{
    if(front == -1 || front > rear)
    {
        printf("\nQueue Underflow!\n");
        return;
    }

    printf("\nProcessing Print Job: %d\n", queue[front]);

    if(front == rear)
    {
        front = rear = -1;
    }
    else
    {
        front++;
    }
}

void displayCount()
{
    if(front == -1)
    {
        printf("\nNo print jobs waiting.\n");
    }
    else
    {
        printf("\nNumber of print jobs waiting: %d\n",
               rear - front + 1);
    }
}

void display()
{
    int i;

    if(front == -1)
    {
        printf("\nPrinter Queue is Empty.\n");
        return;
    }

    printf("\nPrint Jobs in Queue:\n");

    for(i = front; i <= rear; i++)
    {
        printf("%d ", queue[i]);
    }

    printf("\n");
}

int main()
{
    int choice;

    do
    {
        printf("\n----- PRINTER QUEUE -----");
        printf("\n1. Add Print Job");
        printf("\n2. Process Print Job");
        printf("\n3. Display Number of Waiting Jobs");
        printf("\n4. Display Queue");
        printf("\n5. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                addJob();
                break;

            case 2:
                processJob();
                break;

            case 3:
                displayCount();
                break;

            case 4:
                display();
                break;

            case 5:
                printf("\nExiting Printer Queue...\n");
                break;

            default:
                printf("\nInvalid Choice!\n");
        }

    } while(choice != 5);

    return 0;
}
