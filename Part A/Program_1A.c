#include <stdio.h>
#include <stdlib.h>

struct Book
{
    int Book_ID;
    char Title[50];
    char Author[50];
    float Price;
    int Status; // 1 = Available, 0 = Issued
};

/* Function to create book records */
struct Book* create(int n)
{
    int i;
    struct Book *books;

    /* Dynamically allocate memory */
    books = (struct Book*)malloc(n * sizeof(struct Book));
    if (books == NULL)
    {
        printf("Memory allocation failed.\n");
        return NULL;
    }

    for (i = 0; i < n; i++)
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
        books[i].Status = 1; // Default to Available
    }

    return books;
}

/* Function to display all book records */
void display(struct Book books[], int n)
{
    int i;
    printf("\n---- BOOK RECORDS -----------\n");
    for (i = 0; i < n; i++)
    {
        printf("\nBook ID             : %d", books[i].Book_ID);
        printf("\nTitle               : %s", books[i].Title);
        printf("\nAuthor              : %s", books[i].Author);
        printf("\nPrice               : %.2f", books[i].Price);
        if (books[i].Status == 1)
            printf("\nAvailability Status : Available\n");
        else
            printf("\nAvailability Status : Issued\n");
    }
}

/* Function to search a book using Book ID */
void search(struct Book books[], int n)
{
    int id;
    int i;

    printf("\nEnter Book ID to search: ");
    scanf("%d", &id);

    for (i = 0; i < n; i++)
    {
        if (books[i].Book_ID == id)
        {
            printf("\nBook Found!\n");
            printf("Book ID             : %d\n", books[i].Book_ID);
            printf("Title               : %s\n", books[i].Title);
            printf("Author              : %s\n", books[i].Author);
            printf("Price               : %.2f\n", books[i].Price);
            if (books[i].Status == 1)
                printf("Availability Status : Available\n");
            else
                printf("Availability Status : Issued\n");
            return;
        }
    }

    printf("Book not found.\n");
}

/* Function to issue a book */
void issueBook(struct Book books[], int n)
{
    int id;
    int i;

    printf("\nEnter Book ID to issue: ");
    scanf("%d", &id);

    for (i = 0; i < n; i++)
    {
        if (books[i].Book_ID == id)
        {
            if (books[i].Status == 1)
            {
                books[i].Status = 0;
                printf("Book issued successfully.\n");
            }
            else
            {
                printf("Book is already issued.\n");
            }
            return;
        }
    }

    printf("Book not found.\n");
}

/* Function to return a book */
void returnBook(struct Book books[], int n)
{
    int id;
    int i;

    printf("\nEnter Book ID to return: ");
    scanf("%d", &id);

    for (i = 0; i < n; i++)
    {
        if (books[i].Book_ID == id)
        {
            if (books[i].Status == 0)
            {
                books[i].Status = 1;
                printf("Book returned successfully.\n");
            }
            else
            {
                printf("Book is not currently issued.\n");
            }
            return;
        }
    }

    printf("Book not found.\n");
}

/* Main function */
int main()
{
    struct Book *books = NULL;
    int n;
    int choice;

    printf("Enter the number of books: ");
    if (scanf("%d", &n) != 1 || n <= 0)
    {
        printf("Invalid number of books.\n");
        return 1;
    }

    /* Menu-driven program */
    do
    {
        printf("\n========== LIBRARY MENU ==========\n");
        printf("1. Add Book Records\n");
        printf("2. Display All Book Records\n");
        printf("3. Search Book by Book ID\n");
        printf("4. Issue a Book\n");
        printf("5. Return a Book\n");
        printf("6. Exit\n");
        printf("==================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                if (books != NULL)
                {
                    free(books);
                }
                books = create(n);
                if (books != NULL)
                {
                    printf("\nBook records added successfully.\n");
                }
                break;

            case 2:
                if (books == NULL)
                {
                    printf("\nPlease add book records first.\n");
                }
                else
                {
                    display(books, n);
                }
                break;

            case 3:
                if (books == NULL)
                {
                    printf("\nPlease add book records first.\n");
                }
                else
                {
                    search(books, n);
                }
                break;

            case 4:
                if (books == NULL)
                {
                    printf("\nPlease add book records first.\n");
                }
                else
                {
                    issueBook(books, n);
                }
                break;

            case 5:
                if (books == NULL)
                {
                    printf("\nPlease add book records first.\n");
                }
                else
                {
                    returnBook(books, n);
                }
                break;

            case 6:
                printf("\nExiting the program...\n");
                break;

            default:
                printf("\nInvalid choice.\n");
        }
    } while (choice != 6);

    /* Release dynamically allocated memory */
    if (books != NULL)
    {
        free(books);
    }

    return 0;
}