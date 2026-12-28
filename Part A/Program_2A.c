
#include <stdio.h>

struct sparse
{
    int row;
    int col;
    int value;
};

void read(struct sparse a[], int r, int c)
{
    int i, j, k = 1, x;

    a[0].row = r;
    a[0].col = c;

    printf("Enter matrix elements:\n");

    for(i = 0; i < r; i++)
    {
        for(j = 0; j < c; j++)
        {
            scanf("%d", &x);

            if(x != 0)
            {
                a[k].row = i;
                a[k].col = j;
                a[k].value = x;
                k++;
            }
        }
    }

    a[0].value = k - 1;
}

void display(struct sparse a[])
{
    int i;

    printf("\nRow\tColumn\tValue\n");

    for(i = 0; i <= a[0].value; i++)
    {
        printf("%d\t%d\t%d\n",
        a[i].row, a[i].col, a[i].value);
    }
}

void transpose(struct sparse a[], struct sparse t[])
{
    int i, j, k = 1;

    t[0].row = a[0].col;
    t[0].col = a[0].row;
    t[0].value = a[0].value;

    for(i = 0; i < a[0].col; i++)
    {
        for(j = 1; j <= a[0].value; j++)
        {
            if(a[j].col == i)
            {
                t[k].row = a[j].col;
                t[k].col = a[j].row;
                t[k].value = a[j].value;
                k++;
            }
        }
    }
}

void add(struct sparse a[], struct sparse b[],
         struct sparse sum[])
{
    int i = 1, j = 1, k = 1;

    if(a[0].row != b[0].row ||
       a[0].col != b[0].col)
    {
        printf("\nAddition not possible.\n");
        return;
    }

    sum[0].row = a[0].row;
    sum[0].col = a[0].col;

    while(i <= a[0].value && j <= b[0].value)
    {
        if(a[i].row < b[j].row ||
          (a[i].row == b[j].row &&
           a[i].col < b[j].col))
        {
            sum[k++] = a[i++];
        }
        else if(b[j].row < a[i].row ||
               (b[j].row == a[i].row &&
                b[j].col < a[i].col))
        {
            sum[k++] = b[j++];
        }
        else
        {
            int x = a[i].value + b[j].value;

            if(x != 0)
            {
                sum[k] = a[i];
                sum[k].value = x;
                k++;
            }

            i++;
            j++;
        }
    }

    while(i <= a[0].value)
        sum[k++] = a[i++];

    while(j <= b[0].value)
        sum[k++] = b[j++];

    sum[0].value = k - 1;
}

int main()
{
    struct sparse a[100], b[100];
    struct sparse t[100], sum[200];

    int r, c;

    printf("Enter rows and columns (1-10): ");
    if(scanf("%d%d", &r, &c) != 2 || r <= 0 || c <= 0 || r > 10 || c > 10)
    { printf("Invalid matrix dimensions.\n"); return 1; }

    printf("\nEnter first matrix:\n");
    read(a, r, c);

    printf("\nFirst Sparse Matrix:");
    display(a);

    transpose(a, t);

    printf("\nTranspose of First Matrix:");
    display(t);

    printf("\nEnter second matrix:\n");
    read(b, r, c);

    printf("\nSecond Sparse Matrix:");
    display(b);

    printf("\nAddition of Two Matrices:");
    add(a, b, sum);

    if(a[0].row == b[0].row &&
       a[0].col == b[0].col)
    {
        display(sum);
    }

    return 0;
}
