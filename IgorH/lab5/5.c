#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct human
{
    char name[33];
    int age;
} human;
void swap(human* a, human* b)
{
    human temp = *a;
    *a = *b;
    *b = temp;
}
void sls(human arr[], int i, int fg)
{
    for (int k = 0; k < i - 1; k++) {
        for (int j = 0; j < i - k - 1; j++) {
            if (fg == 1) {
                if (arr[j].age > arr[j + 1].age) {
                    swap(&arr[j], &arr[j + 1]);
                }
            }
            else {
                if (arr[j].age < arr[j + 1].age) {
                    swap(&arr[j], &arr[j + 1]);
                }
            }
        }
    }
}
void fss(human arr[], int right, int left, int fg)
{
    if (left >= right) return;
    int l = left;
    int r = right;
    human v = arr[(l + r) / 2];
    while (l <= r) {
        if (fg == 1) {
            while (arr[l].age < v.age) ++l;
            while (arr[r].age > v.age) --r;
        }
        else {
            while (arr[l].age > v.age) ++l;
            while (arr[r].age < v.age) --r;
        }
        if (l <= r) {
            swap(&arr[l++], &arr[r--]);
        }
    }
    if (left < r) fss(arr, r, left, fg);
    if (l < right) fss(arr, right, l, fg);
}
void main()
{
    char file[] = "People_in.txt";
    char mode[] = "r";
    FILE* f = NULL;
    human arr[50];
    human person;
    int i = 0;
    int c;
    int fg;
    int fl2 = 0;
    int choice;
    int bu = 0;
    clock_t start, end;
    fopen_s(&f, file, mode);
    if (f == NULL) {
        printf("error(1)\n");
        return;
    }
    while ((c = fscanf_s(f, "%32s %d", person.name, (unsigned int)sizeof(person.name), &person.age)) != EOF) {
        if (c != 2 || i >= 50) {
            printf("Invalid(2)\n");
            fclose(f);
            return;
        }
        arr[i++] = person;
    }
    fclose(f);
    if (i < 10 || i > 50) {
        printf("Invalid(3)\n");
        return;
    }
    printf("File loaded!\n");
    while (fl2 == 0) {
        printf("1 - Bubble up\n2 - Bubble down\n3 - Quick up\n4 - Quick down\n5 - Exit\n");
        if (scanf_s("%d", &choice) != 1) {
            printf("Invalid(4)\n");
            while (getchar() != '\n') {
            }
        }
        else if (choice < 1 || choice > 5) {
            printf("Invalid(5)\n");
        }
        else if (choice == 1) {
            fg = 1;
            start = clock();
            sls(arr, i, fg);
            end = clock();
            printf("Time: %lf sec\n", (double)(end - start) / CLOCKS_PER_SEC);
            bu = 1;
        }
        else if (choice == 2) {
            fg = 0;
            start = clock();
            sls(arr, i, fg);
            end = clock();
            printf("Time: %lf sec\n", (double)(end - start) / CLOCKS_PER_SEC);
            bu = 1;
        }
        else if (choice == 3) {
            fg = 1;
            start = clock();
            fss(arr, i - 1, 0, fg);
            end = clock();
            printf("Time: %lf sec\n", (double)(end - start) / CLOCKS_PER_SEC);
            bu = 1;
        }
        else if (choice == 4) {
            fg = 0;
            start = clock();
            fss(arr, i - 1, 0, fg);
            end = clock();
            printf("Time: %lf sec\n", (double)(end - start) / CLOCKS_PER_SEC);
            bu = 1;
        }
        else if (choice == 5) {
            fl2 = 1;
        }
        if (bu == 1) {
            printf("Done!\n");
            for (int k = 0; k < i; k++) {
                printf("%s %d\n", arr[k].name, arr[k].age);
            }
            fopen_s(&f, "People_out.txt", "w");
            if (f == NULL) {
                printf("error(6)\n");
                return;
            }
            for (int k = 0; k < i; k++) {
                fprintf(f, "%s %d\n", arr[k].name, arr[k].age);
            }
            fclose(f);
            bu = 0;
        }
    }
}
