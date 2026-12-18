#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX_PEOPLE 50
#define NAME_LEN 32

typedef struct
{
	char name[NAME_LEN + 1];
	int age;
}Person;


int before(int x, int y, int ascend)
{
	return ascend ? (x < y) : (x > y);
}

void swap(Person* a, Person* b)
{
	Person t = *a;
	*a = *b;
	*b = t;
}

int read_choice(const char* prompt, int lo, int hi)
{
	int value, c;

	while (1)
	{
		printf("%s", prompt);
		if (scanf("%d", &value) == 1 && value >= lo && value <= hi)
		{
			return value;
		}
		else
			printf("Input error\n");
		while ((c = getchar()) != '\n' && c != EOF);
		if (c == EOF)
		{
			return lo;
		}
	}
}

void insertion_sort(Person* a, int n, int ascend)
{
	for (int i = 1; i < n; i++)
	{
		Person key = a[i];
		int j = i - 1;
		while (j >= 0 && before(key.age, a[j].age, ascend))
		{
			a[j + 1] = a[j];
			j--;
		}
		a[j + 1] = key;
	}
}

void quick_sort(Person* a, int left, int right, int ascend)
{
	int i = left, j = right;
	int pivot = a[(left + right) / 2].age;

	while (i <= j)
	{
		while (before(a[i].age, pivot, ascend)) i++;
		while (before(pivot, a[j].age, ascend)) j--;
		if (i <= j)
		{
			swap(&a[i], &a[j]);
			i++;
			j--;
		}
	}
	if (left < j) quick_sort(a, left, j, ascend);
	if (i < right) quick_sort(a, i, right, ascend);
}

int read_people(const char* filename, Person* a)
{
	FILE* f = fopen(filename, "r");
	int n = 0;

	if (f == NULL)
	{
		return -1;
	}
	while (n < MAX_PEOPLE && fscanf(f, "%32s %d", a[n].name, &a[n].age) == 2)
	{
		n++;
	}
	fclose(f);
	return n;
}

int write_people(const char* filename, const Person* a, int n)
{
	FILE* f = fopen(filename, "w");

	if (f == NULL)
	{
		return 0;
	}

	for (int i = 0; i < n; i++)
	{
		fprintf(f, "%s %d\n", a[i].name, a[i].age);
	}
	fclose(f);
	return 1;
}

void print_people(const Person* a, int n)
{
	for (int i = 0; i < n; i++)
	{
		printf("%-32s %d\n", a[i].name, a[i].age);
	}
}

void start_sort(int method, Person* a, int n, int ascend)
{
	if (method == 1)
	{
		insertion_sort(a, n, ascend);
	}
	else {
		quick_sort(a, 0, n - 1, ascend);
	}
}

int main()
{
	Person original[MAX_PEOPLE];
	Person work[MAX_PEOPLE];

	int n = read_people("People_in.txt", original);

	if (n < 0)
	{
		printf("The file didnt open\n");
		return 1;
	}
	if (n < 10)
	{
		printf("Warning! There are only %d lines in the file\n", n);
	}
	if (n == 0)
	{
		return 1;
	}

	int again;
	do
	{
		printf("\nChoosing the sorting method:\n");
		printf("1. Insertion sort (simple)\n");
		printf("2. Hoare sort (quick)\n");
		int method = read_choice("Your choice: ", 1, 2);

		printf("\nChoosing the sorting order\n");
		printf("1. By age ascending\n");
		printf("2. By age descending\n");
		int ascend = (read_choice("Your choice: ", 1, 2) == 1);

		memcpy(work, original, sizeof(Person) * n);

		clock_t start = clock();
		start_sort(method, work, n, ascend);
		clock_t end = clock();

		double time_ms = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;

		printf("\nResult\n");
		print_people(work, n);
		printf("\nSorting time: %.6f ms\n", time_ms);

		if (write_people("People_out.txt", work, n)) {
			printf("Result written to file People_out.txt\n");
		}
		else {
			printf("Failed to write file People_out.txt\n");
		}

		printf("\nChange method and regenerate data?\n");
		printf("1. Yes\n0. No, exit\n");
		again = read_choice("Your choice: ", 0, 1);
	} while (again);

	return 0;
}