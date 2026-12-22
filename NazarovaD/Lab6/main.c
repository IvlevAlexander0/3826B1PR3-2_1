#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

typedef double (*math_func)(double x);
typedef double (*taylor_func)(double x, int n, double eps, int* count);

void clear() {
	int ch;
	while ((ch = getchar()) != '\n' && ch != EOF) {
	}
}

int read_int() {
	int a;
	while (scanf("%d", &a) != 1) {
		printf("wrong! enter int number: ");
		clear();
	}
	clear();
	return a;
}

double read_double() {
	double a;
	while (scanf("%lf", &a) != 1 || !isfinite(a)) {
		printf("wrong! enter double number: ");
		clear();
	}
	clear();
	return a;
}

double taylor_sin(double x, int n, double eps, int* count) {
	double sum = 0.0;
	double term = x;
	int k = 1;
	int count_terms = 0;
	while (k <= n) {
		sum += term;
		count_terms++;
		if (eps > 0 && fabs(term) < eps) {
			break;
		}
		term = term * (-x * x) / ((2.0 * k) * (2.0 * k + 1.0));
		k++;
	}
	*count = count_terms;;
	return sum;
}

double taylor_cos(double x, int n, double eps, int* count) {
	double sum = 0.0;
	double term = 1.0;
	int k = 1;
	int count_terms = 0;
	while (k <= n) {
		sum += term;
		count_terms++;
		if (eps > 0 && fabs(term) < eps) {
			break;
		}
		term = term * (-x * x) / ((2.0 * k - 1.0) * (2.0 * k));
		k++;
	}
	*count = count_terms;
	return sum;
}

double taylor_exp(double x, int n, double eps, int* count) {
	double sum = 0.0;
	double term = 1.0;
	int k = 1;
	int count_terms = 0;
	while (k <= n) {
		sum += term;
		count_terms++;
		if (eps > 0 && fabs(term) < eps) {
			break;
		}
		term = term * x / k;
		k++;
	}
	*count = count_terms;;
	return sum;
}

int main() {
	math_func ptr_std = sin;
	taylor_func ptr_tay = taylor_sin;

	int mode, choice, n, used;
	double x, eps;
	printf("1 - single calculation\n");
	printf("2 - series experiment\n");
	printf("enter mode: ");
	mode = read_int();
	while (mode < 1 || mode > 2) {
		printf("wrong, enter 1 or 2: ");
		mode = read_int();
	}

	printf("1 - sin(x)\n");
	printf("2 - cos(x)\n");
	printf("3 - exp(x)\n");
	printf("choose function: ");
	choice = read_int();
	while (choice < 1 || choice > 3) {
		printf("wrong, enter 1 or 2 or 3: ");
		choice = read_int();
	}

	if (choice == 1) {
		ptr_std = sin;
		ptr_tay = taylor_sin;
	}
	else if (choice == 2) {
		ptr_std = cos;
		ptr_tay = taylor_cos;
	}
	else {
		ptr_std = exp;
		ptr_tay = taylor_exp;
	}

	printf("enter x: ");
	x = read_double();

	if (mode == 1) {
		printf("enter eps (>=0.000001) : ");
		eps = read_double();
		while (eps < 0.000001) {
			printf("wrong, enter eps >= 0.000001: ");
			eps = read_double();
		}

		printf("enter n(1 ... 1000): ");
		n = read_int();
		while (n < 1 || n > 1000) {
			printf("wrong, enter n(1 ... 1000): ");
			n = read_int();
		}

		double ref = (*ptr_std)(x);
		double res = (*ptr_tay)(x, n, eps, &used);
		printf("reference value: %.8lf\n", ref);
		printf("calculated value: %8.lf\n", res);
		printf("difference: %8.lf\n", fabs(ref - res));
		printf("number of terms: %d\n", used);
	}
	else {
		printf("enter nmax(1 ... 25): ");
		n = read_int();
		while (n < 1 || n > 25) {
			printf("wrong, enter nmax: ");
			n = read_int();
		}
		double ref = (*ptr_std)(x);
		printf("\nreference value: %.8lf\n", ref);
		printf("\nnumber of terms | calculated value | difference\n");
		for (int i = 1; i <= n; i++) {
			double res = (*ptr_tay)(x, i, 0.0, &used);
			printf("%16d | %16.8lf | %.8lf\n", i, res, fabs(ref - res));
		}
	}
	return 0;
}
