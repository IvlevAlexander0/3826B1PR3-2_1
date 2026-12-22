#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_PEOPLE 50
#define MAX_NAME 33

typedef struct Person {
	char name[MAX_NAME];
	int age;
} Person;

void bubble_sort(Person arr[], int n, int asc) {
	Person tmp;
	for (int i = 0; i < n - 1;i++) {
		for (int j = 0; j < n - 1 - i; j++) {
			int need_swap = 0;
			if (asc == 1) {
				need_swap = arr[j].age > arr[j + 1].age;
			}
			else {
				need_swap = arr[j].age < arr[j + 1].age;
			}
			if (need_swap) {
				tmp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = tmp;
			}
		}
	}
}

void selection_sort(Person arr[], int n, int asc) {
	Person tmp;
	for (int i = 0; i < n - 1;i++) {
		int idx = i;
		for (int j = i + 1;j < n;j++) {
			int cmp = 0;
			if (asc == 1) {
				cmp = arr[j].age < arr[idx].age;
			}
			else {
				cmp = arr[j].age > arr[idx].age;
			}
			if (cmp) {
				idx = j;
			}
		}
		tmp = arr[i];
		arr[i] = arr[idx];
		arr[idx] = tmp;
	}
}

void insertion_sort(Person arr[], int n, int asc) {
	for (int i = 1; i < n; i++) {
		Person tmp = arr[i];
		int j = i - 1;
		while (j >= 0) {
			int need_shift = 0;
			if (asc == 1) {
				need_shift = arr[j].age > tmp.age;
			}
			else {
				need_shift = arr[j].age < tmp.age;
			}
			if (need_shift) {
				arr[j + 1] = arr[j];
				j--;
			}
			else {
				break;
			}
		}
		arr[j + 1] = tmp;
	}
}

void quick_sort(Person arr[], int left, int right, int asc) {
	if (left >= right) {
		return;
	}
	int pivot = arr[(left + right) / 2].age;
	int i = left;
	int j = right;
	Person tmp;

	while (i <= j) {
		if (asc == 1) {
			while (arr[i].age < pivot) {
				i++;
			}
			while (arr[j].age > pivot) {
				j--;
			}
		}
		else {
			while (arr[i].age > pivot) {
				i++;
			}
			while (arr[j].age < pivot) {
				j--;
			}
		}
		if (i <= j) {
			tmp = arr[i];
			arr[i] = arr[j];
			arr[j] = tmp;
			i++;
			j--;
		}
	}

	if (left < j) {
		quick_sort(arr, left, j, asc);
	}
	if (i < right) {
		quick_sort(arr, i, right, asc);
	}
}


int main() {
	Person base[MAX_PEOPLE];
	int n = 0;

	FILE* f = fopen("People_in.txt", "r");
	if (!f) {
		printf("error opening People_in.txt\n");
		return 1;
	}
	while (n < MAX_PEOPLE && fscanf(f, "%32s %d", base[n].name, &base[n].age) == 2) {
		if (base[n].age >= 0) {
			n++;
		}
	}
	fclose(f);

	if (n == 0) {
		printf("file os empty\n");
		return 1;
	}
	int method, order;
	char ch;
	char c;
	Person arr[MAX_PEOPLE];

	while (1) {
		printf("\nchoose sorting method:\n");
		printf("1-bubble sort\n");
		printf("2-selection sort\n");
		printf("3-insertion sort\n");
		printf("4-quick sort\n");
		printf("0-exit\n");

		if (scanf("%d%c", &method, &ch) != 2 || ch != '\n') {
			printf("input error. enter a number\n");
			while ((c = getchar()) != '\n' && c != EOF);
			continue;
		}

		if (method == 0) {
			break;
		}
		if (method < 1 || method>4) {
			printf("invalid choice\n");
			continue;
		}
		while (1) {
			printf("choose order (1-ascending, 2-descending):\n");
			if (scanf("%d%c", &order, &ch) != 2 || ch != '\n') {
				printf("input error. enter 1 or 2\n");
				while ((c = getchar()) != '\n' && c != EOF);
				continue;
			}
			if (order == 1 || order == 2) {
				break;
			}
			printf("invalid choice. enter1 or 2\n");
		}

		int asc = 0;
		if (order == 1) {
			asc = 1;
		}

		for (int i = 0; i < n;i++) {
			arr[i] = base[i];
		}

		clock_t start = clock();

		if (method == 1) {
			bubble_sort(arr, n, asc);
		}
		else if (method == 2) {
			selection_sort(arr, n, asc);
		}
		else if (method == 3) {
			insertion_sort(arr, n, asc);
		}
		else if (method == 4) {
			quick_sort(arr, 0, n - 1, asc);
		}

		clock_t end = clock();
		double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

		FILE* out = fopen("People_out.txt", "w");
		printf("result:\n");
		for (int i = 0;i < n;i++) {
			printf("%s %d\n", arr[i].name, arr[i].age);
			if (out) {
				fprintf(out, "%s %d\n", arr[i].name, arr[i].age);
			}
		}
		if (out) {
			fclose(out);
		}
		printf("sorting time: %.6lf sec\n", time_spent);
	}
	return 0;
}
