#include <stdio.h>

typedef struct
{
    int degree;
    float coef[101];
} polynomial;

polynomial add(polynomial a, polynomial b)
{
    polynomial c;
    int i;

    c.degree = (a.degree > b.degree) ? a.degree : b.degree;

    for (i = 0; i <= c.degree; i++)
    {
        int exp = c.degree - i;

        float x = (exp <= a.degree) ?
                  a.coef[a.degree - exp] : 0;

        float y = (exp <= b.degree) ?
                  b.coef[b.degree - exp] : 0;

        c.coef[i] = x + y;
    }

    return c;
}

void display(polynomial p)
{
    int i, exp, first = 1;

    for (i = 0; i <= p.degree; i++)
    {
        exp = p.degree - i;

        if (p.coef[i] != 0)
        {
            if (!first)
            {
                if (p.coef[i] > 0)
                    printf(" + ");
                else
                    printf(" - ");
            }
            else if (p.coef[i] < 0)
                printf("-");

            printf("%.0f", (p.coef[i] < 0) ?
                   -p.coef[i] : p.coef[i]);

            if (exp > 1)
                printf("x^%d", exp);
            else if (exp == 1)
                printf("x");

            first = 0;
        }
    }

    if (first)
        printf("0");
}

int main()
{
    polynomial a, b, c;
    int i;

    printf("Enter degree of first polynomial: ");
    scanf("%d", &a.degree);

    printf("Enter coefficients of first polynomial:\n");

    for (i = 0; i <= a.degree; i++)
        scanf("%f", &a.coef[i]);

    printf("Enter degree of second polynomial: ");
    scanf("%d", &b.degree);

    printf("Enter coefficients of second polynomial:\n");

    for (i = 0; i <= b.degree; i++)
        scanf("%f", &b.coef[i]);

    printf("\nFirst Polynomial: ");
    display(a);

    printf("\nSecond Polynomial: ");
    display(b);

    c = add(a, b);

    printf("\nSum of Polynomials: ");
    display(c);

    return 0;
}
