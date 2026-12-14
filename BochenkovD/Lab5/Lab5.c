#define _CRT_SECURE_NO_WARNINGS
#define MAX_NAME 32
#define MAX_PEOPLE 50
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

typedef struct Person {
    char name[MAX_NAME];
    int age;
} Person;

int compare(Person a, Person b, int ascending) {
    if (ascending) return a.age > b.age;
    else return a.age < b.age;
}

void swapPerson(Person* a, Person* b) {
    Person temp = *a;
    *a = *b;
    *b = temp;
}

void BubbleSort(Person arr[], int n, int ascending) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (compare(arr[j], arr[j + 1], ascending)) {
                swapPerson(&arr[j], &arr[j + 1]);
            }
        }
    }
}

void SelectionSort(Person arr[], int n, int ascending) {
    for (int i = 0; i < n - 1; i++) {
        int extreme_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (compare(arr[extreme_idx], arr[j], ascending)) {
                extreme_idx = j;
            }
        }
        if (extreme_idx != i) {
            swapPerson(&arr[i], &arr[extreme_idx]);
        }
    }
}

void InsertionSort(Person arr[], int n, int ascending) {
    for (int i = 1; i < n; i++) {
        Person key = arr[i];
        int j = i - 1;
        while (j >= 0 && compare(arr[j], key, ascending)) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

int partition(Person arr[], int low, int high, int ascending) {
    Person pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (!compare(arr[j], pivot, ascending)) {
            i++;
            swapPerson(&arr[i], &arr[j]);
        }
    }
    swapPerson(&arr[i + 1], &arr[high]);
    return i + 1;
}

void QuickSort(Person arr[], int low, int high, int ascending) {
    if (low < high) {
        int pi = partition(arr, low, high, ascending);
        QuickSort(arr, low, pi - 1, ascending);
        QuickSort(arr, pi + 1, high, ascending);
    }
}

void merge(Person arr[], int left, int mid, int right, int ascending) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    Person L[MAX_PEOPLE], R[MAX_PEOPLE];

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (!compare(L[i], R[j], ascending)) {
            arr[k] = L[i];
            i++;
        }
        else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }
    while (i < n1) { arr[k] = L[i]; i++; k++; }
    while (j < n2) { arr[k] = R[j]; j++; k++; }
}

void MergeSort(Person arr[], int left, int right, int ascending) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        MergeSort(arr, left, mid, ascending);
        MergeSort(arr, mid + 1, right, ascending);
        merge(arr, left, mid, right, ascending);
    }
}


int readData(Person people[]) {
    FILE* file = fopen("People_in.txt", "r");
    if (!file) return 0;
    int count = 0;
    while (count < MAX_PEOPLE && fscanf(file, "%31s %d", people[count].name, &people[count].age) == 2) {
        count++;
    }
    fclose(file);
    return count;
}

int main() {
    Person people[MAX_PEOPLE];
    int count = 0;
    int SimpleSort, ComplexSort, Order, Continue = 1;

    FILE* create = fopen("People_in.txt", "w");
    if (create) {
        fprintf(create, "Vladimir 45\nAlex 23\nElena 33\nAndrey 16\nDanil 27\nPetr 83\Maria 10\nPavel 41\nVarvara 4\nKsenia 19\n");
        fclose(create);
    }

    while (Continue) {
        count = readData(people);
        if (count == 0) {
            printf("File is empty or missing\n");
            return 1;
        }

        printf("Choose a simple sorting method:\n");
        printf("1.Bubble\n");
        printf("2.By choice\n");
        printf("3.Inserts\n");
        printf("Your choice: ");
        while (scanf("%d", &SimpleSort) != 1 || SimpleSort < 1 || SimpleSort > 3) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            printf("Error. Enter a number from 1 to 3: ");
        }

        printf("\nChoose a complex sorting method:\n");
        printf("1.Quick\n");
        printf("2.By merging\n");
        printf("Your choice: ");
        while (scanf("%d", &ComplexSort) != 1 || ComplexSort > 2 || ComplexSort < 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            printf("Error. Enter a number from 1 to 2: ");
        }

        printf("\nChoose the sorting order:\n");
        printf("1.In ascending\n");
        printf("2.In descending\n");
        printf("Your choice: ");
        while (scanf("%d", &Order) != 1 || Order < 1 || Order > 2) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            printf("Error. Enter a number from 1 to 2: ");
        }

        int ascending = (Order == 1);

        clock_t start_simple = clock();
        switch (SimpleSort) {
        case 1: BubbleSort(people, count, ascending);
            break;
        case 2: SelectionSort(people, count, ascending);
            break;
        case 3: InsertionSort(people, count, ascending);
            break;
        }
        clock_t finish_simple = clock();
        double time_simple = (double)(finish_simple - start_simple) / CLOCKS_PER_SEC;
        printf("\nSimple sort time: %lf\n", time_simple);

        count = readData(people);

        clock_t start_complex = clock();
        switch (ComplexSort) {
        case 1: QuickSort(people, 0, count - 1, ascending);
            break;
        case 2: MergeSort(people, 0, count - 1, ascending);
            break;
        }
        clock_t finish_complex = clock();
        double time_complex = (double)(finish_complex - start_complex) / CLOCKS_PER_SEC;
        printf("Complex sort time: %lf\n", time_complex);

        printf("\nSorted data:\n");
        for (int i = 0; i < count; i++) {
            printf("%s %d\n", people[i].name, people[i].age);
        }

        FILE* fout = fopen("People_out.txt", "w");
        if (fout) {
            for (int i = 0; i < count; i++) {
                fprintf(fout, "%s %d\n", people[i].name, people[i].age);
            }
            fclose(fout);
            printf("The data has been recorded\n");
        }
        else {
            printf("The data has not been recorded\n");
        }

        printf("\nDo you want to continue? (1 - yes, 0 - no): ");
        scanf("%d", &Continue);
    }

    return 0;
}