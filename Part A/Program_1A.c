
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book
{
    int Book_ID;
    char Title[50];
    char Author[50];
    float Price;
    int Status;
};

struct Book *books;
int N = 0;

void create()
{
    int i;

    printf("Enter number of books: ");
    if(scanf("%d", &N) != 1 || N <= 0) { printf("Invalid number of books.\n"); N = 0; return; }
    free(books);
    books = (struct Book *)malloc(N * sizeof(struct Book));
    if(books == NULL) { printf("Memory allocation failed.\n"); N = 0; return; }

    for(i = 0; i < N; i++)
    {
        printf("\nEnter details of Book %d\n", i + 1);

        printf("Book ID: ");
        scanf("%d", &books[i].Book_ID);

        printf("Title: ");
        scanf(" %[^\n]", books[i].Title);

        printf("Author: ");
        scanf(" %[^\n]", books[i].Author);

        printf("Price: ");
        scanf("%f", &books[i].Price);

        books[i].Status = 1;
    }
}

void display()
{
    int i;

    if(N == 0)
    {
        printf("\nNo books available.\n");
        return;
    }

    for(i = 0; i < N; i++)
    {
        if(books[i].Status != 1) continue;
        printf("\nBook ID: %d", books[i].Book_ID);
        printf("\nTitle: %s", books[i].Title);
        printf("\nAuthor: %s", books[i].Author);
        printf("\nPrice: %.2f", books[i].Price);

        if(books[i].Status == 1)
            printf("\nStatus: Available\n");
        else
            printf("\nStatus: Issued\n");
    }
}

void search()
{
    int id, i;

    printf("Enter Book ID to search: ");
    scanf("%d", &id);

    for(i = 0; i < N; i++)
    {
        if(books[i].Book_ID == id)
        {
            printf("\nBook Found!");
            printf("\nTitle: %s", books[i].Title);
            printf("\nAuthor: %s", books[i].Author);
            printf("\nPrice: %.2f", books[i].Price);

            if(books[i].Status == 1)
                printf("\nStatus: Available\n");
            else
                printf("\nStatus: Issued\n");

            return;
        }
    }

    printf("\nBook not found.\n");
}

void issueBook()
{
    int id, i;

    printf("Enter Book ID to issue: ");
    scanf("%d", &id);

    for(i = 0; i < N; i++)
    {
        if(books[i].Book_ID == id)
        {
            if(books[i].Status == 1)
            {
                books[i].Status = 0;
                printf("\nBook issued successfully.\n");
            }
            else
                printf("\nBook is already issued.\n");

            return;
        }
    }

    printf("\nBook not found.\n");
}

void returnBook()
{
    int id, i;

    printf("Enter Book ID to return: ");
    scanf("%d", &id);

    for(i = 0; i < N; i++)
    {
        if(books[i].Book_ID == id)
        {
            if(books[i].Status == 0)
            {
                books[i].Status = 1;
                printf("\nBook returned successfully.\n");
            }
            else
                printf("\nBook is already available.\n");

            return;
        }
    }

    printf("\nBook not found.\n");
}

int main()
{
    int choice;

    do
    {
        printf("\n===== LIBRARY MANAGEMENT SYSTEM =====");
        printf("\n1. Add Book Records");
        printf("\n2. Display All Book Records");
        printf("\n3. Search Book by Book ID");
        printf("\n4. Issue a Book");
        printf("\n5. Return a Book");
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
                search();
                break;

            case 4:
                issueBook();
                break;

            case 5:
                returnBook();
                break;

            case 6:
                printf("\nExiting program...\n");
                break;

            default:
                printf("\nInvalid choice.\n");
        }

    } while(choice != 6);

    free(books);

    return 0;
}
