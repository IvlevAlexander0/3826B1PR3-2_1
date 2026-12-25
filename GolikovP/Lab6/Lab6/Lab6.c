#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <math.h>

typedef double (*FuncPtr)(double x, double eps, int max_n);

int last_terms = 0;

double my_exp(double x, double eps, int max_n) {
    double sum = 0.0, term = 1.0;
    last_terms = 0;
    for (int i = 0; i < max_n; i++) {
        sum += term;
        last_terms++;
        if (fabs(term) < eps) break;
        term = term * x / (i + 1);
    }
    return sum;
}

double my_sin(double x, double eps, int max_n) {
    double sum = 0.0, term = x;
    last_terms = 0;
    for (int i = 0; i < max_n; i++) {
        sum += term;
        last_terms++;
        if (fabs(term) < eps) break;
        term = -term * x * x / ((2 * i + 2) * (2 * i + 3));
    }
    return sum;
}

double my_cos(double x, double eps, int max_n) {
    double sum = 0.0, term = 1.0;
    last_terms = 0;
    for (int i = 0; i < max_n; i++) {
        sum += term;
        last_terms++;
        if (fabs(term) < eps) break;
        term = -term * x * x / ((2 * i + 1) * (2 * i + 2));
    }
    return sum;
}

int main() {
    int mode, func_choice;
    FuncPtr calc_func;
    double (*math_func)(double);

    while (1) {
        printf("0 - Exit, 1 - Single, 2 - Series:");
        scanf("%d", &mode);

        if (mode == 0) {
            break;
        }

        if (mode != 1 && mode != 2) {
            continue;
        }

        printf("1 - sin, 2 - cos, 3 - exp:");
        scanf("%d", &func_choice);

        if (func_choice == 1) {
            calc_func = my_sin;
            math_func = sin;
        }
        else if (func_choice == 2) {
            calc_func = my_cos;
            math_func = cos;
        }
        else if (func_choice == 3) {
            calc_func = my_exp;
            math_func = exp;
        }
        else {
            continue;
        }

        double x;
        printf("x:");
        scanf("%lf", &x);

        if (mode == 1) {
            double eps = 0.0;
            int n = 0;

            while (eps < 0.000001) {
                printf("Enter eps that bigger or equals 0.000001:");
                scanf("%lf", &eps);
            }

            while (n < 1 || n > 1000) {
                printf("Enter N from 1 to 1000:");
                scanf("%d", &n);
            }

            double res = calc_func(x, eps, n);
            double ref = math_func(x);

            printf("Reference: %lf\n", ref);
            printf("Estimate: %lf\n", res);
            printf("Diff: %lf\n", fabs(res - ref));
            printf("Terms: %d\n", last_terms);
        }
        else if (mode == 2) {
            int n_max = 0;

            while (n_max < 1 || n_max > 25) {
                printf("Enter NMax from 1 to 25:");
                scanf("%d", &n_max);
            }

            double ref = math_func(x);
            printf("Reference: %lf\n", ref);
            printf("Terms Estimate Diff\n");

            for (int i = 1; i <= n_max; i++) {
                double res = calc_func(x, 0.0, i);
                printf("%d %lf %lf\n", i, res, fabs(res - ref));
            }
        }
    }

    return 0;
}
