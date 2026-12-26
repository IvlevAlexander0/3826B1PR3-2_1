
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 50

typedef struct {
    char name[33];
    int age;
} People;

void swap(People* l, People* r) {
    People tmp = *l;
    *l = *r;
    *r = tmp;
}

void bubble_sort(People people[], int n, int order) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if ((order == 1 && people[j].age > people[j + 1].age) ||
                (order == 2 && people[j].age < people[j + 1].age)) {
                swap(&people[j], &people[j + 1]);
            }
        }
    }
}

void selection_sort(People people[], int n, int order) {
    for (int i = 0; i < n - 1; i++) {
        int min_i = i;

        for (int j = i + 1; j < n; j++) {
            if ((order == 1 && people[j].age < people[min_i].age) ||
                (order == 2 && people[j].age > people[min_i].age)) {
                min_i = j;
            }
        }

        swap(&people[i], &people[min_i]);
    }
}

void insertion_sort(People people[], int n, int order) {
    for (int i = 1; i < n; i++) {
        People temp = people[i];
        int j = i - 1;

        while (j >= 0 &&
            ((order == 1 && people[j].age > temp.age) ||
                (order == 2 && people[j].age < temp.age))) {
            people[j + 1] = people[j];
            j--;
        }

        people[j + 1] = temp;
    }
}

void quick_sort(People people[], int left, int right, int order) {
    int i = left;
    int j = right;
    int pivot = people[(left + right) / 2].age;

    while (i <= j) {
        if (order == 1) {
            while (people[i].age < pivot) {
                i++;
            }
            while (people[j].age > pivot) {
                j--;
            }
        }
        else {
            while (people[i].age > pivot) {
                i++;
            }
            while (people[j].age < pivot) {
                j--;
            }
        }

        if (i <= j) {
            swap(&people[i], &people[j]);
            i++;
            j--;
        }
    }

    if (left < j) {
        quick_sort(people, left, j, order);
    }

    if (i < right) {
        quick_sort(people, i, right, order);
    }
}

void merge(People people[], People temp[], int left, int mid, int right, int order) {
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if ((order == 1 && people[i].age <= people[j].age) ||
            (order == 2 && people[i].age >= people[j].age)) {
            temp[k] = people[i];
            i++;
        }
        else {
            temp[k] = people[j];
            j++;
        }
        k++;
    }

    while (i <= mid) {
        temp[k] = people[i];
        i++;
        k++;
    }

    while (j <= right) {
        temp[k] = people[j];
        j++;
        k++;
    }

    for (int i = left; i <= right; i++) {
        people[i] = temp[i];
    }
}

void merge_sort(People people[], People temp[], int left, int right, int order) {
    if (left < right) {
        int mid = (left + right) / 2;

        merge_sort(people, temp, left, mid, order);
        merge_sort(people, temp, mid + 1, right, order);

        merge(people, temp, left, mid, right, order);
    }
}

void clear_input() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int main() {
    People base[MAX];
    People people[MAX];
    People temp[MAX];

    int n = 0;

    FILE* file = fopen("People_in.txt", "r");

    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    while (n < MAX &&
        fscanf(file, "%32s %d", base[n].name, &base[n].age) == 2) {
        n++;
    }

    fclose(file);

    if (n < 10 || n > MAX) {
        printf("Incorrect number of records\n");
        return 1;
    }

    int simple, fast, order;

    while (1) {
        printf("\nChoose simple sorting method:\n");
        printf("1 - Bubble sort\n");
        printf("2 - Selection sort\n");
        printf("3 - Insertion sort\n");
        printf("0 - Exit\n");

        if (scanf("%d", &simple) != 1) {
            clear_input();
            printf("Wrong input\n");
            continue;
        }
        clear_input();

        if (simple == 0) {
            break;
        }

        if (simple < 1 || simple > 3) {
            printf("Wrong choice\n");
            continue;
        }

        printf("\nChoose fast sorting method:\n");
        printf("1 - Quick sort\n");
        printf("2 - Merge sort\n");

        if (scanf("%d", &fast) != 1) {
            clear_input();
            printf("Wrong input\n");
            continue;
        }
        clear_input();

        if (fast < 1 || fast > 2) {
            printf("Wrong choice\n");
            continue;
        }

        printf("\nChoose sorting order:\n");
        printf("1 - Ascending\n");
        printf("2 - Descending\n");

        if (scanf("%d", &order) != 1) {
            clear_input();
            printf("Wrong input\n");
            continue;
        }
        clear_input();

        if (order != 1 && order != 2) {
            printf("Wrong choice\n");
            continue;
        }

        for (int i = 0; i < n; i++) {
            people[i] = base[i];
        }

        clock_t start = clock();

        if (simple == 1) {
            bubble_sort(people, n, order);
        }
        else if (simple == 2) {
            selection_sort(people, n, order);
        }
        else if (simple == 3) {
            insertion_sort(people, n, order);
        }

        clock_t end = clock();

        double simple_time = (double)(end - start) / CLOCKS_PER_SEC;

        printf("\nSimple sorting time: %.6lf sec\n", simple_time);

        for (int i = 0; i < n; i++) {
            people[i] = base[i];
        }

        start = clock();

        if (fast == 1) {
            quick_sort(people, 0, n - 1, order);
        }
        else if (fast == 2) {
            merge_sort(people, temp, 0, n - 1, order);
        }

        end = clock();

        double fast_time = (double)(end - start) / CLOCKS_PER_SEC;

        printf("Fast sorting time: %.6lf sec\n", fast_time);

        printf("\nSorted data:\n");

        for (int i = 0; i < n; i++) {
            printf("%s %d\n", people[i].name, people[i].age);
        }

        FILE* out = fopen("People_out.txt", "w");

        if (out == NULL) {
            printf("Error creating output file\n");
        }
        else {
            for (int i = 0; i < n; i++) {
                fprintf(out, "%s %d\n", people[i].name, people[i].age);
            }

            fclose(out);
            printf("Data written to People_out.txt\n");
        }
    }

    return 0;
}
