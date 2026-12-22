#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

#define MAX 50

typedef struct Person {
	char name[33];
	int age;
} Person;

int order = 1;

void clear_input() {
	int c;
	while ((c = getchar() != '\n' && c != EOF)) {
	}
}

void Bubble_sort(Person arr[], const size_t n) {
	for (int i = 0; i < n;++i) {
		for (int j = n - 1;j > i;--j) {
			if (arr[j].age < arr[j - 1].age) {
				Person tmp = arr[j];
				arr[j] = arr[j - 1];
				arr[j - 1] = tmp;
			}
		}
	}
}

void QSort(Person arr[], int first, int last) {
	int el = arr[(first + last) / 2].age;
	int f = first, l = last;
	Person tmp;

	while (f <= l) {
		while (arr[f].age < el) {
			f++;
		}

		while (arr[l].age > el) {
			l--;
		}
		if (f <= l) {
			tmp = arr[f];
			arr[f] = arr[l];
			arr[l] = tmp;
			f++;
			l--;
		}
	}
	if (first < l) {
		QSort(arr, first, l);
	}
	if (f < last) {
		QSort(arr, f, last);
	}
}

void print_menu() {
	printf("select the sorting type: \n");
	printf("1 - bubble sort\n");
	printf("2 - hoare sorting (quick sort)\n");
	printf("0 - exit\n");
}

void reverse_arr(Person arr[], int n) {
	for (int i = 0; i < n / 2; i++) {
		Person tmp = arr[i];
		arr[i] = arr[n - 1 - i];
		arr[n - 1 - i] = tmp;
	}
}
int main() {
	Person people[MAX];
	Person copy[MAX];
	int n = 0;
	int type;

	FILE* fin = fopen("People_in.txt", "r");
	if (fin == NULL) {
		printf("error opening People_in.txt\n");
		return 1;
	}

	while (n < MAX && fscanf(fin, "%32s %d", people[n].name, &people[n].age) == 2) {
		if (people[n].age <= 0 || people[n].age > 150) {
			printf("error: incorrect age in line %d\n");
			fclose(fin);
			return 1;
		}
		n++;
	}
	fclose(fin);

	if (n < 10 || n>50) {
		printf("error: lines must be from 10 to 50\n", n);
		return 1;
	}

	while (1) {
		print_menu();
		printf("choose an action: ");
		if (scanf("%d", &type) != 1) {
			clear_input();
			printf("incorrect input! enter number 0, 1 or 2\n");
			continue;
		}
		clear_input();

		if (type == 0) {
			break;
		}
		if (type != 1 && type != 2) {
			printf("incorrect choice\n");
			continue;
		}

		printf("select order(1 - ascending, 2 - descending): ");
		scanf("%d", &order);

		if (scanf("%d", &order) != 1 || (order != 1 && order != 2)) {
			clear_input();
			printf("incorrect order! enter 1 or 2\n");
			continue;
		}
		clear_input();

		for (int i = 0; i < n; i++) {
			copy[i] = people[i];
		}

		clock_t start = clock();
		if (type == 1) {
			Bubble_sort(copy, n);
		}
		else {
			QSort(copy, 0, n - 1);
		}
		if (order == 2) {
			reverse_arr(copy, n);
		}

		clock_t end = clock();
		double time_sort = (double)(end - start) / CLOCKS_PER_SEC;

		FILE* fout = fopen("People_out.txt", "w");
		if (fout == NULL) {
			printf("error opening People_in.txt\n");
			return 1;
		}
		printf("sorted list:\n");
		for (int i = 0;i < n;i++) {
			printf("%s %d\n", copy[i].name, copy[i].age);
			fprintf(fout, "%s %d\n", copy[i].name, copy[i].age);
		}
		fclose(fout);

		printf("sorting time: %.6f sec\n\n", time_sort);
	}
	return 0;
}