
#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *left;
    struct node *right;
};

struct node *createTree()
{
    struct node *root, *temp, *newnode;
    struct node *queue[100];
    int front = 0, rear = 0;
    int n, i;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    if(n <= 0)
        return NULL;

    root = (struct node *)malloc(sizeof(struct node));

    printf("Enter root element: ");
    scanf("%d", &root->data);

    root->left = NULL;
    root->right = NULL;

    queue[rear++] = root;

    for(i = 1; i < n; i++)
    {
        temp = queue[front++];

        newnode = (struct node *)malloc(sizeof(struct node));

        printf("Enter left child of %d: ", temp->data);
        scanf("%d", &newnode->data);

        newnode->left = NULL;
        newnode->right = NULL;

        temp->left = newnode;
        queue[rear++] = newnode;

        i++;

        if(i < n)
        {
            newnode = (struct node *)malloc(sizeof(struct node));

            printf("Enter right child of %d: ", temp->data);
            scanf("%d", &newnode->data);

            newnode->left = NULL;
            newnode->right = NULL;

            temp->right = newnode;
            queue[rear++] = newnode;
        }
    }

    return root;
}

void preorder(struct node *root)
{
    if(root != NULL)
    {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

void inorder(struct node *root)
{
    if(root != NULL)
    {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

void postorder(struct node *root)
{
    if(root != NULL)
    {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->data);
    }
}

int main()
{
    struct node *root = NULL;
    int choice;

    do
    {
        printf("\n\n----- BINARY TREE OPERATIONS -----");
        printf("\n1. Create Binary Tree");
        printf("\n2. Preorder Traversal");
        printf("\n3. Inorder Traversal");
        printf("\n4. Postorder Traversal");
        printf("\n5. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                root = createTree();
                printf("\nBinary Tree Created Successfully.\n");
                break;

            case 2:
                if(root == NULL)
                    printf("\nTree is Empty.\n");
                else
                {
                    printf("\nPreorder Traversal: ");
                    preorder(root);
                }
                break;

            case 3:
                if(root == NULL)
                    printf("\nTree is Empty.\n");
                else
                {
                    printf("\nInorder Traversal: ");
                    inorder(root);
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
                printf("\nExiting Program...\n");
                break;

            default:
                printf("\nInvalid Choice!\n");
        }

    } while(choice != 5);

    return 0;
}
