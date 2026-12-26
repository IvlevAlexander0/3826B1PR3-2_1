#include <stdio.h>
#include <math.h>

double sint(double x, int n)
{
    double sum = 0;
    double term = x;
    for (int i = 0; i < n; i++) {
        sum += term;
        term = -term * x * x / ((2 * i + 2) * (2 * i + 3));
    }
    return sum;
}
double cost(double x, int n)
{
    double sum = 0;
    double term = 1;
    for (int i = 0; i < n; i++) {
        sum += term;
        term = -term * x * x / ((2 * i + 1) * (2 * i + 2));
    }
    return sum;
}
double expt(double x, int n)
{
    double sum = 0;
    double term = 1;
    for (int i = 0; i < n; i++) {
        sum += term;
        term = term * x / (i + 1);
    }
    return sum;
}
void main()
{
    double x, eps, res, trv;
    int mode, choice, n, nmax, count;
    double (*func)(double, int);
    printf("Function:\n");
    printf("1 - sin(x)\n2 - cos(x)\n3 - exp(x)\n");
    if (scanf_s("%d", &choice) != 1 || choice < 1 || choice > 3) {
        printf("Invalid(1)\n");
        return;
    }
    if (choice == 1) {
        func = sint;
    }
    else if (choice == 2) {
        func = cost;
    }
    else {
        func = expt;
    }
    printf("x:\n");
    if (scanf_s("%lf", &x) != 1) {
        printf("Invalid(2)\n");
        return;
    }
    printf("Mode:\n1 - Single\n2 - Series\n");

    if (scanf_s("%d", &mode) != 1 || mode < 1 || mode > 2) {
        printf("Invalid(3)\n");
        return;
    }
    if (choice == 1) {
        trv = sin(x);
    }
    else if (choice == 2) {
        trv = cos(x);
    }
    else {
        trv = exp(x);
    }

    if (mode == 1) {
        printf("Accuracy:\n");
        if (scanf_s("%lf", &eps) != 1 || eps < 0.000001) {
            printf("Invalid(4)\n");
            return;
        }
        printf("Max:\n");
        if (scanf_s("%d", &n) != 1 || n < 1 || n > 1000) {
            printf("Invalid(5)\n");
            return;
        }
        res = 0;
        count = 0;
        for (int i = 1; i <= n; i++) {
            res = func(x, i);
            count = i;
            if (fabs(res - trv) <= eps) {
                break;
            }
        }
        printf("Exact: %.10lf\n", trv);
        printf("Result: %.10lf\n", res);
        printf("Error: %.10lf\n", fabs(res - trv));
        printf("Terms: %d\n", count);

        if (fabs(res - trv) <= eps) {
            printf("Done\n");
        }
        else {
            printf("Max\n");
        }
    }
    else {
        printf("Experiments:\n");
        if (scanf_s("%d", &nmax) != 1 || nmax < 1 || nmax > 25) {
            printf("Invalid(6)\n");
            return;
        }
        printf("Exact: %.10lf\n", trv);
        printf("N\tResult\t\tError\n");
        for (int i = 1; i <= nmax; i++) {
            res = func(x, i);
            printf("%d\t%.10lf\t%.10lf\n", i, res, fabs(res - trv));
        }
    }
}
