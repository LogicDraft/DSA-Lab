
#include <stdio.h>
#include <stdlib.h>

struct node
{
    int key;
    struct node *left;
    struct node *right;
};

struct node *root = NULL;

struct node *createNode(int key)
{
    struct node *newnode;

    newnode = (struct node *)malloc(sizeof(struct node));

    newnode->key = key;
    newnode->left = NULL;
    newnode->right = NULL;

    return newnode;
}

struct node *insert(struct node *root, int key)
{
    if(root == NULL)
        return createNode(key);

    if(key < root->key)
        root->left = insert(root->left, key);

    else if(key > root->key)
        root->right = insert(root->right, key);

    else
        printf("\nDuplicate key not allowed.\n");

    return root;
}

void inorder(struct node *root)
{
    if(root != NULL)
    {
        inorder(root->left);
        printf("%d ", root->key);
        inorder(root->right);
    }
}

void preorder(struct node *root)
{
    if(root != NULL)
    {
        printf("%d ", root->key);
        preorder(root->left);
        preorder(root->right);
    }
}

void postorder(struct node *root)
{
    if(root != NULL)
    {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->key);
    }
}

struct node *search(struct node *root, int key)
{
    if(root == NULL || root->key == key)
        return root;

    if(key < root->key)
        return search(root->left, key);

    return search(root->right, key);
}

int main()
{
    int choice, key;
    struct node *temp;

    do
    {
        printf("\n\n===== BINARY SEARCH TREE =====");
        printf("\n1. Insert Information");
        printf("\n2. Display Inorder");
        printf("\n3. Display Preorder");
        printf("\n4. Display Postorder");
        printf("\n5. Search Information");
        printf("\n6. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                printf("Enter numeric key: ");
                scanf("%d", &key);

                if(search(root, key) != NULL) printf("\nDuplicate key not inserted.\n");
                else { root = insert(root, key); printf("\nInformation inserted successfully.\n"); }
                break;

            case 2:
                if(root == NULL)
                    printf("\nTree is Empty.\n");
                else
                {
                    printf("\nInorder Traversal: ");
                    inorder(root);
                }
                break;

            case 3:
                if(root == NULL)
                    printf("\nTree is Empty.\n");
                else
                {
                    printf("\nPreorder Traversal: ");
                    preorder(root);
                }
                break;

            case 4:
                if(root == NULL)
                    printf("\nTree is Empty.\n");
                else
                {
                    printf("\nPostorder Traversal: ");
                    postorder(root);
                }
                break;

            case 5:
                printf("Enter key to search: ");
                scanf("%d", &key);

                temp = search(root, key);

                if(temp == NULL)
                    printf("\nKey not found.\n");
                else
                    printf("\nKey found: %d\n", temp->key);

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
