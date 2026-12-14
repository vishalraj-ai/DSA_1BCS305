#include <stdio.h>

#define MAX 50

typedef struct
{
    int row, col, value;
} term;

void fast_transpose(term a[], term b[])
{
    int row_terms[MAX], starting_pos[MAX];
    int i, j, num_cols = a[0].col;
    int num_terms = a[0].value;

    b[0].row = a[0].col;
    b[0].col = a[0].row;
    b[0].value = num_terms;

    if (num_terms > 0)
    {
        for (i = 0; i < num_cols; i++)
            row_terms[i] = 0;

        for (i = 1; i <= num_terms; i++)
            row_terms[a[i].col]++;

        starting_pos[0] = 1;

        for (i = 1; i < num_cols; i++)
            starting_pos[i] = starting_pos[i-1]
                              + row_terms[i-1];

        printf("\nrow_terms[]: ");
        for (i = 0; i < num_cols; i++)
            printf("%d ", row_terms[i]);

        printf("\nstarting_pos[]: ");
        for (i = 0; i < num_cols; i++)
            printf("%d ", starting_pos[i]);

        for (i = 1; i <= num_terms; i++)
        {
            j = starting_pos[a[i].col]++;

            b[j].row = a[i].col;
            b[j].col = a[i].row;
            b[j].value = a[i].value;
        }
    }
    else
    {
        printf("\nrow_terms[]: 0 0 0");
        printf("\nstarting_pos[]: 1 1 1");
    }
}

void display(term a[])
{
    int i;

    printf("\nRow\tCol\tValue\n");

    for (i = 0; i <= a[0].value; i++)
        printf("%d\t%d\t%d\n",
               a[i].row, a[i].col, a[i].value);
}

int main()
{
    term a[MAX], b[MAX];
    int rows, cols, i, j, k = 1;
    int value;

    printf("Enter rows and columns: ");
    scanf("%d%d", &rows, &cols);

    a[0].row = rows;
    a[0].col = cols;
    a[0].value = 0;

    printf("Enter matrix elements:\n");

    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < cols; j++)
        {
            scanf("%d", &value);

            if (value != 0)
            {
                a[k].row = i;
                a[k].col = j;
                a[k].value = value;
                k++;
            }
        }
    }

    a[0].value = k - 1;

    printf("\nOriginal Matrix Triples:");
    display(a);

    fast_transpose(a, b);

    printf("\n\nTransposed Matrix Triples:");
    display(b);

    printf("\nTriples are already in row-major order.\n");

    return 0;
}
