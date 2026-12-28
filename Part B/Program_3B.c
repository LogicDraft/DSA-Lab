
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Part
{
    char partNo[20];
    char partName[30];
    char modelNo[20];
    char description[100];

    struct Part *left;
    struct Part *right;
};

struct Part *root = NULL;

struct Part *createPart()
{
    struct Part *newnode;

    newnode = (struct Part *)malloc(sizeof(struct Part));

    printf("Enter Part Number: ");
    scanf("%s", newnode->partNo);

    printf("Enter Part Name: ");
    scanf(" %[^\n]", newnode->partName);

    printf("Enter Model Number: ");
    scanf("%s", newnode->modelNo);

    printf("Enter Description: ");
    scanf(" %[^\n]", newnode->description);

    newnode->left = NULL;
    newnode->right = NULL;

    return newnode;
}

struct Part *insert(struct Part *root, struct Part *newnode)
{
    if(root == NULL)
        return newnode;

    if(strcmp(newnode->partNo, root->partNo) < 0)
        root->left = insert(root->left, newnode);

    else if(strcmp(newnode->partNo, root->partNo) > 0)
        root->right = insert(root->right, newnode);

    else
    {
        printf("\nPart Number already exists.\n");
        free(newnode);
    }

    return root;
}

void display(struct Part *temp)
{
    if(temp == NULL)
        return;

    printf("\nPart Number: %s", temp->partNo);
    printf("\nPart Name: %s", temp->partName);
    printf("\nModel Number: %s", temp->modelNo);
    printf("\nDescription: %s\n", temp->description);
}

struct Part *searchPart(struct Part *root, char key[])
{
    if(root == NULL)
        return NULL;

    if(strcmp(key, root->partNo) == 0)
        return root;

    if(strcmp(key, root->partNo) < 0)
        return searchPart(root->left, key);

    return searchPart(root->right, key);
}

struct Part *searchModel(struct Part *root, char key[])
{
    struct Part *result;

    if(root == NULL)
        return NULL;

    if(strcmp(key, root->modelNo) == 0)
        return root;

    result = searchModel(root->left, key);

    if(result != NULL)
        return result;

    return searchModel(root->right, key);
}

struct Part *minimum(struct Part *root)
{
    while(root->left != NULL)
        root = root->left;

    return root;
}

struct Part *deletePart(struct Part *root, char key[])
{
    struct Part *temp;

    if(root == NULL)
        return NULL;

    if(strcmp(key, root->partNo) < 0)
        root->left = deletePart(root->left, key);

    else if(strcmp(key, root->partNo) > 0)
        root->right = deletePart(root->right, key);

    else
    {
        if(root->left == NULL)
        {
            temp = root->right;
            free(root);
            return temp;
        }

        else if(root->right == NULL)
        {
            temp = root->left;
            free(root);
            return temp;
        }

        temp = minimum(root->right);

        strcpy(root->partNo, temp->partNo);
        strcpy(root->partName, temp->partName);
        strcpy(root->modelNo, temp->modelNo);
        strcpy(root->description, temp->description);

        root->right = deletePart(root->right, temp->partNo);
    }

    return root;
}

int modelExists(struct Part *temp, const char key[])
{
    if(temp == NULL) return 0;
    if(strcmp(temp->modelNo, key) == 0) return 1;
    return modelExists(temp->left, key) || modelExists(temp->right, key);
}

void addPart()
{
    struct Part *newnode;

    newnode = createPart();
    if(searchPart(root, newnode->partNo) != NULL || modelExists(root, newnode->modelNo))
    {
        printf("\nPart Number or Model Number already exists.\n");
        free(newnode);
        return;
    }
    root = insert(root, newnode);
    printf("\nPart added successfully.\n");
}

void search()
{
    struct Part *temp;
    int choice;
    char key[20];

    printf("\n1. Search by Part Number");
    printf("\n2. Search by Model Number");
    printf("\nEnter choice: ");
    scanf("%d", &choice);

    printf("Enter search value: ");
    scanf("%s", key);

    if(choice == 1)
        temp = searchPart(root, key);
    else if(choice == 2)
        temp = searchModel(root, key);
    else
    {
        printf("\nInvalid choice.\n");
        return;
    }

    if(temp == NULL)
        printf("\nPart not found.\n");
    else
        display(temp);
}

void removePart()
{
    struct Part *temp;
    int choice;
    char key[20];

    printf("\n1. Remove by Part Number");
    printf("\n2. Remove by Model Number");
    printf("\nEnter choice: ");
    scanf("%d", &choice);

    printf("Enter value: ");
    scanf("%s", key);

    if(choice == 1)
    {
        temp = searchPart(root, key);
    }
    else if(choice == 2)
    {
        temp = searchModel(root, key);
    }
    else
    {
        printf("\nInvalid choice.\n");
        return;
    }

    if(temp == NULL)
    {
        printf("\nPart not found.\n");
        return;
    }

    root = deletePart(root, temp->partNo);

    printf("\nPart removed successfully.\n");
}

int main()
{
    int choice;

    do
    {
        printf("\n===== PART INVENTORY SYSTEM =====");
        printf("\n1. Add New Part");
        printf("\n2. Remove Part");
        printf("\n3. Search Part");
        printf("\n4. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                addPart();
                break;

            case 2:
                removePart();
                break;

            case 3:
                search();
                break;

            case 4:
                printf("\nExiting Program...\n");
                break;

            default:
                printf("\nInvalid Choice!\n");
        }

    } while(choice != 4);

    return 0;
}
