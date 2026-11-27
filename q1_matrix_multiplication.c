/*
 * Q1: Multiplication of two matrices using arrays
 * Rule: A (r1 x c1) can be multiplied with B (r2 x c2) only if c1 == r2.
 * Result C is (r1 x c2), where C[i][j] = sum over k of A[i][k] * B[k][j]
 */
#include <stdio.h>

#define MAX 10

int main(void)
{
    int a[MAX][MAX], b[MAX][MAX], c[MAX][MAX];
    int r1, c1, r2, c2;
    int i, j, k;

    printf("Enter rows and columns of Matrix A: ");
    if (scanf("%d %d", &r1, &c1) != 2) {
        printf("Invalid input.\n");
        return 1;
    }
    printf("Enter rows and columns of Matrix B: ");
    if (scanf("%d %d", &r2, &c2) != 2) {
        printf("Invalid input.\n");
        return 1;
    }

    /* Validate multiplication condition and array bounds */
    if (c1 != r2) {
        printf("Multiplication not possible: columns of A (%d) != rows of B (%d).\n", c1, r2);
        return 1;
    }
    if (r1 > MAX || c1 > MAX || r2 > MAX || c2 > MAX || r1 < 1 || c1 < 1 || c2 < 1) {
        printf("Dimensions must be between 1 and %d.\n", MAX);
        return 1;
    }

    printf("\nEnter elements of Matrix A (%d x %d):\n", r1, c1);
    for (i = 0; i < r1; i++)
        for (j = 0; j < c1; j++)
            if (scanf("%d", &a[i][j]) != 1) {
                printf("Invalid input.\n");
                return 1;
            }

    printf("\nEnter elements of Matrix B (%d x %d):\n", r2, c2);
    for (i = 0; i < r2; i++)
        for (j = 0; j < c2; j++)
            if (scanf("%d", &b[i][j]) != 1) {
                printf("Invalid input.\n");
                return 1;
            }

    /* Multiply */
    for (i = 0; i < r1; i++) {
        for (j = 0; j < c2; j++) {
            c[i][j] = 0;
            for (k = 0; k < c1; k++)
                c[i][j] += a[i][k] * b[k][j];
        }
    }

    printf("\nResultant Matrix C = A x B (%d x %d):\n", r1, c2);
    for (i = 0; i < r1; i++) {
        for (j = 0; j < c2; j++)
            printf("%6d", c[i][j]);
        printf("\n");
    }

    return 0;
}
