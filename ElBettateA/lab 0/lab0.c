#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>

#define EPS 1e-9

int main()
{
    double x1, y1, r1;
    double x2, y2, r2;
    double d;
    double sum, diff;
    int choice;

    do
    {
        printf("\n========== CIRCLES MENU ==========\n");
        printf("1. Check circles\n");
        printf("2. Exit\n");
        printf("Choose your option: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input.\n");
            return 1;
        }

        if (choice == 1)
        {
            printf("Enter first circle (X1 Y1 R1): ");

            if (scanf("%lf %lf %lf", &x1, &y1, &r1) != 3)
            {
                printf("Invalid input.\n");
                return 1;
            }

            printf("Enter second circle (X2 Y2 R2): ");

            if (scanf("%lf %lf %lf", &x2, &y2, &r2) != 3)
            {
                printf("Invalid input.\n");
                return 1;
            }

            if (r1 <= 0 || r2 <= 0)
            {
                printf("Radius must be positive.\n");
                continue;
            }

            d = sqrt((x2 - x1) * (x2 - x1) +
                (y2 - y1) * (y2 - y1));

            sum = r1 + r2;
            diff = fabs(r1 - r2);

            if (d <= EPS && fabs(r1 - r2) <= EPS)
            {
                printf("The circles are identical.\n");
            }
            else if (fabs(d - sum) <= EPS ||
                fabs(d - diff) <= EPS)
            {
                printf("The circles touch.\n");
            }
            else if (d > diff && d < sum)
            {
                printf("The circles intersect.\n");
            }
            else
            {
                printf("The circles do not intersect.\n");
            }
        }
        else if (choice == 2)
        {
            printf("Goodbye!\n");
        }
        else
        {
            printf("Invalid choice. Please enter 1 or 2.\n");
        }

    } while (choice != 2);

    return 0;
}
