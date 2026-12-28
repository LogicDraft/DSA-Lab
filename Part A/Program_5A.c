
#include <stdio.h>
#include <stdlib.h>

struct node
{
    int coeff;
    int pow;
    struct node *next;
};

struct node *create()
{
    struct node *head, *temp, *newnode;
    int n, i;

    head = (struct node *)malloc(sizeof(struct node));
    head->next = head;

    temp = head;

    printf("Enter degree of polynomial: ");
    scanf("%d", &n);

    for(i = n; i >= 0; i--)
    {
        int c;

        printf("Enter coefficient of x^%d: ", i);
        scanf("%d", &c);

        if(c != 0)
        {
            newnode = (struct node *)malloc(sizeof(struct node));

            newnode->coeff = c;
            newnode->pow = i;

            newnode->next = head;
            temp->next = newnode;
            temp = newnode;
        }
    }

    return head;
}

void display(struct node *head)
{
    struct node *temp = head->next;

    if(temp == head)
    {
        printf("0");
        return;
    }

    while(temp != head)
    {
        printf("%dx^%d", temp->coeff, temp->pow);

        temp = temp->next;

        if(temp != head)
            printf(" + ");
    }
}

struct node *add(struct node *p1, struct node *p2)
{
    struct node *sum, *temp, *newnode;
    int c;

    sum = (struct node *)malloc(sizeof(struct node));
    sum->next = sum;
    temp = sum;

    p1 = p1->next;
    p2 = p2->next;

    while(p1 != NULL && p2 != NULL)
    {
        if(p1->pow == p2->pow)
        {
            c = p1->coeff + p2->coeff;

            if(c != 0)
            {
                newnode = (struct node *)malloc(sizeof(struct node));

                newnode->coeff = c;
                newnode->pow = p1->pow;

                newnode->next = sum;
                temp->next = newnode;
                temp = newnode;
            }

            p1 = p1->next;
            p2 = p2->next;
        }
        else if(p1->pow > p2->pow)
        {
            newnode = (struct node *)malloc(sizeof(struct node));

            newnode->coeff = p1->coeff;
            newnode->pow = p1->pow;

            newnode->next = sum;
            temp->next = newnode;
            temp = newnode;

            p1 = p1->next;
        }
        else
        {
            newnode = (struct node *)malloc(sizeof(struct node));

            newnode->coeff = p2->coeff;
            newnode->pow = p2->pow;

            newnode->next = sum;
            temp->next = newnode;
            temp = newnode;

            p2 = p2->next;
        }
    }

    while(p1 != NULL && p1->pow >= 0)
    {
        newnode = (struct node *)malloc(sizeof(struct node));

        newnode->coeff = p1->coeff;
        newnode->pow = p1->pow;

        newnode->next = sum;
        temp->next = newnode;
        temp = newnode;

        p1 = p1->next;

        if(p1 == sum)
            break;
    }

    while(p2 != NULL && p2->pow >= 0)
    {
        newnode = (struct node *)malloc(sizeof(struct node));

        newnode->coeff = p2->coeff;
        newnode->pow = p2->pow;

        newnode->next = sum;
        temp->next = newnode;
        temp = newnode;

        p2 = p2->next;

        if(p2 == sum)
            break;
    }

    return sum;
}

int main()
{
    struct node *POLY1, *POLY2, *POLYSUM;

    printf("\nEnter First Polynomial:\n");
    POLY1 = create();

    printf("\nEnter Second Polynomial:\n");
    POLY2 = create();

    printf("\nPOLY1 = ");
    display(POLY1);

    printf("\nPOLY2 = ");
    display(POLY2);

    POLYSUM = add(POLY1, POLY2);

    printf("\n\nSum of Two Polynomials:\n");
    printf("POLYSUM = ");
    display(POLYSUM);

    printf("\n");

    return 0;
}
