
#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    long long coeff;
    int exp;
} Term;

// Sort terms in descending order of exponent
int compare(const void *a, const void *b)
{
    Term *t1 = (Term *)a;
    Term *t2 = (Term *)b;

    if (t1->exp < t2->exp)
        return 1;
    if (t1->exp > t2->exp)
        return -1;

    return 0;
}

// Input and normalize a polynomial
int inputPolynomial(Term **p)
{
    int n, i, j;

    printf("Enter number of terms: ");
    if (scanf("%d", &n) != 1 || n < 0)
        return -1;

    if (n == 0)
    {
        *p = NULL;
        return 0;
    }

    *p = (Term *)malloc(n * sizeof(Term));

    if (*p == NULL)
        return -1;

    printf("Enter coefficient and exponent of each term:\n");

    for (i = 0; i < n; i++)
    {
        printf("Term %d: ", i + 1);

        if (scanf("%lld %d",
                  &(*p)[i].coeff,
                  &(*p)[i].exp) != 2 ||
            (*p)[i].exp < 0)
        {
            free(*p);
            *p = NULL;
            return -1;
        }
    }

    // Sort terms by exponent
    qsort(*p, n, sizeof(Term), compare);

    // Combine terms having equal exponents
    j = 0;

    for (i = 0; i < n; i++)
    {
        if (j > 0 && (*p)[j - 1].exp == (*p)[i].exp)
        {
            (*p)[j - 1].coeff += (*p)[i].coeff;
        }
        else
        {
            (*p)[j] = (*p)[i];
            j++;
        }
    }

    // Remove zero coefficients
    int k = 0;

    for (i = 0; i < j; i++)
    {
        if ((*p)[i].coeff != 0)
        {
            (*p)[k++] = (*p)[i];
        }
    }

    return k;
}

// Display polynomial
void displayPolynomial(Term p[], int n)
{
    int i;

    if (n == 0)
    {
        printf("0");
        return;
    }

    for (i = 0; i < n; i++)
    {
        long long c = p[i].coeff;

        // Safe magnitude calculation
        unsigned long long mag =
            c < 0 ? 0ULL - (unsigned long long)c
                  : (unsigned long long)c;

        if (i == 0)
        {
            if (c < 0)
                printf("-");
        }
        else
        {
            printf(c < 0 ? " - " : " + ");
        }

        if (p[i].exp == 0)
        {
            printf("%llu", mag);
        }
        else
        {
            if (mag != 1)
                printf("%llu", mag);

            printf("x");

            if (p[i].exp != 1)
                printf("^%d", p[i].exp);
        }
    }
}

// Optimized polynomial addition
int addPolynomial(
    Term p1[], int n1,
    Term p2[], int n2,
    Term **result)
{
    int i = 0, j = 0, k = 0;

    *result = NULL;

    if (n1 + n2 == 0)
        return 0;

    *result = (Term *)malloc((n1 + n2) * sizeof(Term));

    if (*result == NULL)
        return -1;

    while (i < n1 && j < n2)
    {
        if (p1[i].exp > p2[j].exp)
        {
            (*result)[k++] = p1[i++];
        }
        else if (p1[i].exp < p2[j].exp)
        {
            (*result)[k++] = p2[j++];
        }
        else
        {
            long long sum = p1[i].coeff + p2[j].coeff;

            if (sum != 0)
            {
                (*result)[k].coeff = sum;
                (*result)[k].exp = p1[i].exp;
                k++;
            }

            i++;
            j++;
        }
    }

    // Copy remaining terms
    while (i < n1)
        (*result)[k++] = p1[i++];

    while (j < n2)
        (*result)[k++] = p2[j++];

    return k;
}

int main()
{
    Term *p1 = NULL, *p2 = NULL, *sum = NULL;

    int n1, n2, n3;

    printf("\n===== POLYNOMIAL CALCULATOR =====\n");

    printf("\nEnter First Polynomial:\n");
    n1 = inputPolynomial(&p1);

    if (n1 < 0)
    {
        printf("Invalid input or memory allocation failed.\n");
        return 1;
    }

    printf("\nEnter Second Polynomial:\n");
    n2 = inputPolynomial(&p2);

    if (n2 < 0)
    {
        printf("Invalid input or memory allocation failed.\n");
        free(p1);
        return 1;
    }

    printf("\nFirst Polynomial: ");
    displayPolynomial(p1, n1);

    printf("\nSecond Polynomial: ");
    displayPolynomial(p2, n2);

    n3 = addPolynomial(p1, n1, p2, n2, &sum);

    if (n3 < 0)
    {
        printf("\nMemory allocation failed.\n");
        free(p1);
        free(p2);
        return 1;
    }

    printf("\n\nAddition Result: ");
    displayPolynomial(sum, n3);

    printf("\n");

    free(p1);
    free(p2);
    free(sum);

    return 0;
}

