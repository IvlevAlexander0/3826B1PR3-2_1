#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

double cosx(double x) {
	return cos(x);
}
double sinx(double x) {
	return sin(x);
}
double expx(double x) {
	return exp(x);
}

double Taylor_sin(double x,double acc,int max_n,int *count){
	double sum = x;
	double term = x;
	int n = 1;
	while(n < max_n && fabs(term) > acc){
		term = -term * x * x / ((2 * n) * (2 * n + 1));
		sum = sum + term;
		n++;
	}
	*count = n;
	return sum;
}
double Taylor_cos(double x, double acc, int max_n, int* count) {
	double sum = 1.0;
	double term = 1.0;
	int n = 1;
	while (n < max_n && fabs(term) > acc) {
		term = -term * x * x / ((2 * n - 1) * (2 * n));
		sum += term;
		n++;
	}
	*count = n;
	return sum;
}
double Taylor_exp(double x, double acc, int max_n, int* count) {
	double sum = 1.0;
	double term = 1.0;
	int n = 1;
	while (n < max_n && fabs(term) > acc) {
		term = term * x / n;
		sum += term;
		n++;
	}
	*count = n;
	return sum;
}

double (*ptr)(double);

double get_func(int func, double x) {
	if (func == 1) {
		ptr = sinx;
	}
	else if (func == 2) {
		ptr = cosx;
	}
	else if (func == 3) {
		ptr = expx;
	}
	return ptr(x);
}

double get_Taylor(int func, double x, double acc, int max_n, int* count) {
	if (func == 1) {
		return Taylor_sin(x, acc, max_n, count);
	}
	if (func == 2) {
		return Taylor_cos(x, acc, max_n, count);
	}
	if (func == 3) {
		return Taylor_exp(x, acc, max_n, count);
	}
}

int main() {
	int mode, func, max_n, count,again;
	double x, acc;
	int nmax;
	do {
		printf("\nSelect the mode:\n1. A single calculation of the function at a given point.\n2. Serial experiment.\nYour choice: ");
		while (scanf("%d", &mode) != 1 || mode > 2 || mode < 1) {
			int c;
			while ((c = getchar()) != '\n' && c != EOF) {}
			printf("Error. Enter a number from 1 to 2: ");
		}
		switch (mode) {
		case 1:
			printf("\nSelect a function:\n1. cos(x)\n2. sin(x)\n3. exp(x)\nYour choice: ");
			while (scanf("%d", &func) != 1 || func < 1 || func > 3) {
				int c;
				while ((c = getchar()) != '\n' && c != EOF) {}
				printf("Error.Enter a number from 1 to 3: ");
			}
			printf("\nSpecify the x coordinate: ");
			while (scanf("%lf", &x) != 1) {
				int c;
				while ((c = getchar()) != '\n' && c != 'EOF') {}
				printf("Error.Enter a number: ");
			}
			printf("\nSpecify the calculation accuracy (from 0.000001): ");
			while (scanf("%lf", &acc) != 1 || acc < 0.000001) {
				int c;
				while ((c = getchar()) != '\n' && c != 'EOF') {}
				printf("Error.Enter a number greater than 0.000001: ");
			}
			printf("\nSpecify the maximum number of elements in the series (from 1 to 1000): ");
			while (scanf("%d", &max_n) != 1 || max_n < 1 || max_n > 1000) {
				int c;
				while ((c = getchar()) != '\n' && c != EOF) {}
				printf("Error.Enter a number from 1 to 1000: ");
			}
			double ref = get_func(func, x);
			double calc = get_Taylor(func, x, acc, max_n, &count);
			double diff = fabs(calc - ref);
			printf("\nAnswer:\n");
			printf("1.Reference value: %lf\n", ref);
			printf("2.The calculated value: %lf\n", calc);
			printf("3.Difference: %lf\n", diff);
			printf("4.The number of addends: %d\n", count);
			break;
		case 2:
			printf("\nSelect a function:\n1. cos(x)\n2. sin(x)\n3. exp(x)\nYour choice: ");
			while (scanf("%d", &func) != 1 || func < 1 || func > 3) {
				int c;
				while ((c = getchar()) != '\n' && c != EOF) {}
				printf("Error.Enter a number from 1 to 3: ");
			}
			printf("\nSpecify the x coordinate: ");
			while (scanf("%lf", &x) != 1) {
				int c;
				while ((c = getchar()) != '\n' && c != 'EOF') {}
				printf("Error.Enter a number: ");
			}
			printf("\nEnter the number of experiments (from 1 to 25): ");
			while (scanf("%d", &nmax) != 1 || nmax < 1 || nmax > 25) {
				int c;
				while ((c = getchar()) != '\n' && c != EOF) {}
				printf("Error.Enter the number from 1 to 25: ");
			}
			double ref1 = get_func(func, x);
			double sum = 0.0;
			double term = 0.0;
			int i;

			printf("\nReference value: %lf\n", ref1);
			printf("\nThe number of addends | The calculated value | Difference\n");

			for (i = 1; i <= nmax; i++) {
				if (func == 1) {
					if (i == 1) term = 1.0;
					else term = -term * x * x / ((2 * i - 2) * (2 * i - 1));
					sum += term;
				}
				else if (func == 2) {
					if (i == 1) term = x;
					else term = -term * x * x / ((2 * i - 1) * (2 * i));
					sum += term;
				}
				else if (func == 3) {
					if (i == 1) term = 1.0;
					else term = term * x / (i - 1);
					sum += term;
				}
				double diff1 = fabs(sum - ref1);
				printf("%21d | %20f | %10f\n", i, sum, diff1);
				break;
			}
		}
		printf("\nDo you want to continue?\n1.Yes\n2.No\nYour choice: ");
		while (scanf("%d", &again) != 1 || (again != 1 && again != 2)) {
			int c;
			while ((c = getchar()) != '\n' && c != EOF) {}
			printf("Error. Enter 1 or 2: ");
		}
	} while (again == 1);
	return 0;
}
	