#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <math.h>
#include <stdlib.h>

typedef double(*MathFunc)(double x);
typedef double(*TaylorFunc)(double x, double eps, int max, int* count);

void clear() {
	int c;
	while ((c = getchar()) != '\n' && c != EOF);
}
int intRead()
{
	int a;
	while (scanf("%d", &a) != 1)
	{
		printf("Wrong! Enter int number: ");
		clear();
	}
	clear();
	return a;
}

double doubleRead()
{
	double a;
	while (scanf("%lf", &a) != 1)
	{
		printf("Wrong! Enter number: ");
		clear();
	}
	clear();
	return a;
}

double taylorSin(double x, double eps, int max, int* count) {
	double sum = 0.0;
	int n = 0;
	double term = x;
	while (n < max && fabs(term) >= eps) {
		sum += term;
		n++;
		term = -term * x * x / ((2 * n) * (2 * n + 1));
	}
	*count = n;
	return sum;
}
double taylorCos(double x, double eps, int max, int* count) {
	double sum = 0.0;
	int n = 0;
	double term = 1.0;
	while (n < max && fabs(term) >= eps) {
		sum += term;
		n++;
		term = -term * x * x / ((2*n-1)*(2*n));
	}
	*count = n;
	return sum;
}
double taylorExp(double x, double eps, int max, int* count) {
	double sum = 0.0;
	int n = 0;
	double term = 1.0;
	while (n < max && fabs(term) >= eps) {
		sum += term;
		n++;
		term = term*x/n;
	}
	*count = n;
	return sum;
}

void func_select(TaylorFunc* func, MathFunc* mfunc) {
	printf("Select a function.\n");
	printf("1-sin\n");
	printf("2-cos\n");
	printf("3-exp\n");
	int choice;
	do {
		printf("Enter your choice\n");
		choice = intRead();
		if (choice < 1 || choice>3) {
			printf("Error\n");
		}

	} while (choice < 1 || choice>3);
	
	

	switch (choice) {
	case 1:
		*func = taylorSin;
		*mfunc = sin;
		break;
	case 2:
		*func = taylorCos;
		*mfunc = cos;
		break;
	case 3:
		*func = taylorExp;
		*mfunc = exp;
		break;

	}
}

void mode1(TaylorFunc func, MathFunc mfunc) {
	double x;
	printf("Enter a period x: \n");
	x = doubleRead();
	double eps;
	printf("Enter the calculation accuracy.\n");
	scanf("%lf", &eps);
	int max;
	printf("Enter the maximum number of elements in the series.\n");
	max = intRead();
	if (max <= 0) {
		printf("Max must be >0\n");
		return;
	}

	int actual_n = 0;
	double standard = mfunc(x);
	double approx = func(x, eps, max, &actual_n);
	double diff = fabs(standard - approx);

	printf(" Results 1 \n");
	printf("Reference value:  %.10lf\n", standard);
	printf("Calculated estimate:  %.10lf\n", approx);
	printf("Difference:  %.10lf\n", diff);
	printf("The terms have been calculated:  %d\n",  actual_n);
}

void mode2(TaylorFunc func, MathFunc mfunc) {
	double x;
	printf("Enter a period x: \n");
	x = doubleRead();
	int max;
	printf("Enter the maximum number of elements in the series.\n");
	max = intRead();
	if (max <= 0) {
		printf("Max must be >0\n");
		return;
	}

	int actual_n = 0;
	double standard = mfunc(x);

	printf(" Results 2 \n");
	printf("Reference value:  %.10lf\n\n", standard);
	printf("%-15s | %-20s | %-20s\n", "The number of addends", "The calculated estimate", "The difference");
	

	for (int i = 1;i <= max;i++) {
		double approx = func(x, 0.0, i, &actual_n);
		double diff = fabs(standard - approx);
		printf("%-15d | %-20.10lf | %-20.10lf\n", i, approx, diff);
	}
}

int main() {
	TaylorFunc taylor = NULL;
	MathFunc math = NULL;

	printf("Select the program operation mode.\n");
	printf("1-A single calculation of the function at a given point.\n");
	printf("2-Serial experiment\n");
	int mode;
	do {
		printf("Enter mode: \n");
		mode = intRead();
		if (mode != 1 && mode != 2) {
			printf("Error\n");
		}
	} while (mode != 1 && mode != 2);

	func_select(&taylor, &math);

	if (mode == 1) {
		mode1(taylor, math);
	}
	else {
		mode2(taylor, math);
	}
	return 0;
}