
#include <stdio.h>

void addition(int a[10][10], int b[10][10], int r, int c)
{
    int i, j;

    printf("\nMatrix Addition:\n");

    for(i = 0; i < r; i++)
    {
        for(j = 0; j < c; j++)
            printf("%d ", a[i][j] + b[i][j]);

        printf("\n");
    }
}

void multiplication(int a[10][10], int b[10][10],
                    int r1, int c1, int c2)
{
    int i, j, k, sum;

    printf("\nMatrix Multiplication:\n");

    for(i = 0; i < r1; i++)
    {
        for(j = 0; j < c2; j++)
        {
            sum = 0;

            for(k = 0; k < c1; k++)
                sum += a[i][k] * b[k][j];

            printf("%d ", sum);
        }

        printf("\n");
    }
}

void transpose(int a[10][10], int r, int c)
{
    int i, j;

    printf("\nTranspose of Matrix:\n");

    for(i = 0; i < c; i++)
    {
        for(j = 0; j < r; j++)
            printf("%d ", a[j][i]);

        printf("\n");
    }
}

int main()
{
    int a[10][10], b[10][10];
    int r1, c1, r2, c2;
    int i, j;

    printf("Enter rows and columns of Matrix A: ");
    scanf("%d %d", &r1, &c1);

    printf("Enter Matrix A:\n");

    for(i = 0; i < r1; i++)
        for(j = 0; j < c1; j++)
            scanf("%d", &a[i][j]);

    printf("Enter rows and columns of Matrix B: ");
    scanf("%d %d", &r2, &c2);

    printf("Enter Matrix B:\n");

    for(i = 0; i < r2; i++)
        for(j = 0; j < c2; j++)
            scanf("%d", &b[i][j]);

    if(r1 == r2 && c1 == c2)
        addition(a, b, r1, c1);
    else
        printf("\nAddition not possible\n");

    if(c1 == r2)
        multiplication(a, b, r1, c1, c2);
    else
        printf("\nMultiplication not possible\n");

    transpose(a, r1, c1);

    return 0;
}
