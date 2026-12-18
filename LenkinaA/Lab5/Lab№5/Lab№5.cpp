#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#define MAX 50

typedef struct {
	char name[32];
	int age;
}person;

void bubble_sort(person arr[], int n) {
	for (int i = 0;i < n-1;i++) {
		for (int j = n - 1;j > i;--j) {
			if (arr[j].age < arr[j - 1].age) {
				person tpm = arr[j];
				arr[j] = arr[j - 1];
				arr[j - 1] = tpm;
			}
		}
	}
}

void qSort(person arr[], int first, int last) {
	int el = arr[(first + last) / 2].age;
	int f = first, l = last;
	while (f <= l) {
		while (arr[l].age > el) {
			l--;
		}
		while (arr[f].age < el) {
			f++;
		}
		if (f <= l) {
			person tpm = arr[f];
			arr[f] = arr[l];
			arr[l] = tpm;
			f++;
			l--;
		}
	}
	if (first<l) {
		qSort(arr, first, l);
	}
	if (f < last) {
		qSort(arr, f, last);
	}
}

void printMenu() {
	printf("Select the sorting type\n");
	printf("1-Bubble sorting\n");
	printf("2-Fast sorting\n");
	printf("0-Exit\n");
}

int main() {
	person people[MAX];

	int count = 0;
	clock_t start, end;
	double time;
	int order, choise;

	FILE* file = fopen("People_in.txt", "r");
	if (file == NULL) {
		printf("Error opening\n");
		return 1;
	}
	char buf[100];
	while (count < MAX && fgets(buf, sizeof(buf), file) != NULL) {
		if (sscanf(buf, "%31s %d", people[count].name, &people[count].age) == 2) {
			count++;
		}
		else {
			break;
		}
	}
	if (count == MAX && fgets(buf, sizeof(buf), file) != NULL) {
		printf("Warning: file contains more than %d records. Extra ignored.\n", MAX);
	}
	
	fclose(file);

	if (count == 0) {
		printf("File is empty\n");
		return 1;
	}

	while (1) {
		printMenu();
		printf("Your choise \n");
		scanf("%d", &choise);
		if (choise ==0){
			printf("Exit\n");
			break;
		}
		else if (choise<1 || choise>2 ){
			printf("Wrong choise\n");
			continue;
		}
		printf("Choose the order\n");
		printf("1-In ascending order\n");
		printf("2-In descending order\n");
		printf("Your order: \n");
		scanf("%d", &order);

		start = clock();
		switch (choise) {
		case 1:
			bubble_sort(people, count);
			break;
		case 2:
			qSort(people, 0, count - 1);
			break;
		default:
			printf("Wrong choise\n");
		}
		if (order == 2) {
			for (int i = 0;i < count / 2;i++) {
				person tpm = people[i];
				people[i] = people[count - 1 - i];
				people[count - 1 - i] = tpm;
			}
		}
		end = clock();
		time = (double)(end - start) / CLOCKS_PER_SEC;

		printf("Time: %.6lf second\n", time);
		printf("Sorted data:\n");
		for (int i = 0;i < count;i++) {
			printf("%s %d", people[i].name, people[i].age);
		}

		FILE* out = fopen("People_out.txt", "w");
		if (out != NULL) {
			for (int i = 0;i < count;i++) {
				fprintf(out,"%s %d\n", people[i].name, people[i].age);
			}
			fclose(out);
			printf("Data written to People_out.txt\n");
			break;
		}
	}







	return 0;
}