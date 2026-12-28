
#include <stdio.h>
#define MAX 5

int queue[MAX];
int front = -1, rear = -1, count = 0;

void addJob()
{
    int job;

    if(count == MAX)
    {
        printf("\nQueue Overflow!\n");
        return;
    }

    printf("Enter Print Job ID: ");
    scanf("%d", &job);

    if(front == -1)
        front = 0;

    rear = (rear + 1) % MAX;
    queue[rear] = job;
    count++;

    printf("\nPrint job added successfully.\n");
}

void processJob()
{
    if(count == 0)
    {
        printf("\nQueue Underflow!\n");
        return;
    }

    printf("\nProcessing Print Job: %d\n", queue[front]);

    if(count == 1) front = rear = -1;
    else front = (front + 1) % MAX;
    count--;
}

void displayCount()
{
    printf("\nNumber of print jobs waiting: %d\n", count);
}

void display()
{
    int i;

    int index;
    if(count == 0) { printf("\nPrinter Queue is Empty.\n"); return; }
    printf("\nPrint Jobs in Queue:\n");
    index = front;
    for(i = 0; i < count; i++) { printf("%d ", queue[index]); index = (index + 1) % MAX; }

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
