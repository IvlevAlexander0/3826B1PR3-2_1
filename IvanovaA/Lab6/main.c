#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#define RAZN(a,b) (fabs((a) - (b)))

typedef double (*TaylorFunc)(double, double, int, int*);

typedef double(*EtalonFunc)(double);

typedef struct Func
{
	char name[10];
	TaylorFunc calc;
	EtalonFunc etalon;
} Func;

double my_sin(double x, double eps, int n, int *count)
{
	double term = x;
	double sum = x;
	int i = 1;
	
	while ((fabs(term) >= eps) && (i < n))
	{
		term = -term * x * x / ((2 * i) * (2 * i + 1));
		sum += term;
		i++;
	}
	*count = i;
	return sum;
}

double my_cos(double x, double eps, int n, int* count)
{
	double term = 1;
	double sum = 1;
	int i = 1;
	
	while ((fabs(term) >= eps) && (i < n))
	{
		term = -term * x * x / ((2 * i - 1)*(2 * i));
		sum += term;
		i++;
	}
	*count = i;
	return sum;
}

double my_exp(double x, double eps, int n, int* count)
{
	double term = 1;
	double sum = 1;
	int i = 1;

	while ((fabs(term) >= eps) && (i < n))
	{
		term = term * x / i;
		sum += term;
		i++;
	}
	*count = i;
	return sum;
}

void clear_buf()
{
	int c;
	while ((c = getchar()) != '\n' && c != EOF);
}

int read_int()
{
	int a;
	while (scanf("%d", &a) != 1)
	{
		printf("Wrong! Enter int number: ");
		clear_buf();
	}
	clear_buf();
	return a;
}

double read_double()
{
	double a;
	while (scanf("%lf", &a) != 1)
	{
		printf("Wrong! Enter number: ");
		clear_buf();
	}
	clear_buf();
	return a;
}

int main()
{
	Func funcs[3] = {
		{"sin(x)", my_sin, sin},
		{"cos(x)", my_cos, cos},
		{"exp(x)", my_exp, exp}
	};

	TaylorFunc ptr;
	EtalonFunc etalon;

	int mode, choice, n, nmax, i, count;
	double x, eps, real, res;

	do
	{
		printf("\n1-one-time calculation\n");
		printf("2-serial experiment\n");
		printf("0-exit\n");
		printf("Mode: ");
		mode = read_int();

		if (mode != 1 && mode != 2)
		{
			continue;
		}

		printf("\n Choose functions:\n");
		for (i = 0; i < 3; i++)
		{
			printf("%d - %s\n", i + 1, funcs[i].name);
		}
		printf("Your choice: ");
		choice = read_int();

		if (choice < 1 || choice > 3)
		{
			printf("Function not found\n");
			continue;
		}

		ptr = funcs[choice - 1].calc;
		etalon = funcs[choice - 1].etalon;

		printf("Enter x: ");
		x = read_double();
		real = (*etalon)(x);

		if (mode == 1)
		{
			do
			{
				printf("Accuracy (from 0.000001): ");
				eps = read_double();
			} while (eps < 0.000001);

			do
			{
				printf("Max number of terms N(1..1000): ");
				n = read_int();
			} while (n < 1 || n > 1000);

			res = (*ptr)(x, eps, n, &count);
			printf("\nReference value: %.10f\n", real);
			printf("Computed estimate: %.10f\n", res);
			printf("Difference: %.10f\n", RAZN(res, real));
			printf("Number of terms: %d\n", count);
		}
		else
		{
			do
			{
				printf("Numbers of experiments NMax(1..25): ");
				nmax = read_int();
			} while (nmax < 1 || nmax>25);

			printf("\nReference value: %.10f\n\n", real);
			printf("| % 9s | % 16s | % 16s |\n", "Terms", "Estimate", "Difference");

			for (i = 1; i <= nmax; i++)
			{
				res = (*ptr)(x, 0, i, &count);
				printf("| %9d | %16.10f | %16.10f |\n", i, res, RAZN(res, real));
			}
		}
	} while (mode != 0);





	return 0;
}