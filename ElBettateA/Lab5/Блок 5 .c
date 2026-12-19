#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#define MAX_PEOPLE 50
#include <time.h>
#include <ctype.h>

typedef struct {
    char name[33];
    int age;

}person;

void swap(person* a, person* b)
{
    person temp = *a;
    *a = *b;
    *b = temp;
}

int partition(person people[], int low, int high, int ascending)
{
    int pivot = people[high].age;
    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        if ((ascending == 1 && people[j].age < pivot) ||
            (ascending == 2 && people[j].age > pivot))
        {
            i++;
            swap(&people[i], &people[j]);
        }
    }
    swap(&people[i + 1], &people[high]);

    return i + 1;
}

void quickSort(person people[], int low, int high, int ascending)
{
    if (low < high)
    {
        int pivotIndex = partition(people, low, high, ascending);

        quickSort(people, low, pivotIndex - 1, ascending);
        quickSort(people, pivotIndex + 1, high, ascending);
    }
}

void bubbleSort(person people[], int count, int ascending)
{
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - 1 - i; j++)
        {
            if ((ascending == 1 && people[j].age > people[j + 1].age) ||
                (ascending == 2 && people[j].age < people[j + 1].age))
            {
                person temp = people[j];
                people[j] = people[j + 1];
                people[j + 1] = temp;
            }
        }
    }
} 

int isValidName(char name[])
{
        for (int i = 0; name[i] != '\0'; i++)
        {
            if (!isalpha((unsigned char)name[i]))
            {
                return 0;
            }
        }
        return 1;
}

int main()
{
    person people[MAX_PEOPLE];
    person originalPeople[MAX_PEOPLE];
    int count = 0;
    FILE* file = fopen("People_in.txt", "r");


    if (file == NULL)
    {
        printf("Error opening file!\n");
        return 1;
    }
    printf("File opened successfully!\n");
    while (count < MAX_PEOPLE)
    {
        int result = fscanf(file, "%32s %d",
            people[count].name, &people[count].age);

        if (result == EOF)
        {
            break;
        }

        if (result != 2)
        {
            printf("Invalid data in file!\n");
            fclose(file);
            return 1;
        }


        if (!isValidName(people[count].name))
        {
            printf("Invalid name: %s\n", people[count].name);
            fclose(file);
            return 1;
        }


        if (people[count].age < 1 || people[count].age > 100)
        {
            printf("Invalid age for %s!\n", people[count].name);
            fclose(file);
            return 1;
        }

        count++;
    }
   
    printf("Number of people: %d\n", count);
    if (count == MAX_PEOPLE)
    {
        char extraName[33];
        int extraAge;

        if (fscanf(file, "%32s %d", extraName, &extraAge) != EOF)
        {
            printf("The file contains more than 50 people or invalid extra data!\n");
            fclose(file);
            return 1;
        }
    }

    fclose(file);

    if (count < 10) {
        printf("the people in the file are less than 10\n");
        return 1;
    }

    for (int i = 0; i < count; i++)
    {
        originalPeople[i] = people[i];
    }

    for (int i = 0; i < count; i++)
    {
        printf("Name: %s | Age: %d\n", people[i].name, people[i].age);
    }
    int again;

    do
    {
        for (int i = 0; i < count; i++)
        {
            people[i] = originalPeople[i];
        }
        int ascending;

        do
        {
            printf("\nChoose sorting order:\n");
            printf("1. Ascending\n");
            printf("2. Descending\n");
            printf("Your choice: ");

            if (scanf("%d", &ascending) != 1)
            {
                printf("Invalid input! Enter a number.\n");

                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF);

                ascending = 0;
            }
            else if (ascending != 1 && ascending != 2)
            {
                printf("Invalid choice! Choose 1 or 2.\n");
            }

        } while (ascending != 1 && ascending != 2);

        int sortChoice;
        do
        {
            printf("\nChoose sorting algorithm:\n");
            printf("1. Bubble Sort\n");
            printf("2. Quick Sort\n");
            printf("Your choice: ");

            if (scanf("%d", &sortChoice) != 1)
            {
                printf("Invalid input! Enter a number.\n");

                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF);

                sortChoice = 0;
            }
            else if (sortChoice != 1 && sortChoice != 2)
            {
                printf("Invalid choice! Choose 1 or 2.\n");
            }

        } while (sortChoice != 1 && sortChoice != 2);
        clock_t start = clock();
        if (sortChoice == 1)
        {

            bubbleSort(people, count, ascending);
        }
        else
        {
            quickSort(people, 0, count - 1, ascending);


        }
        clock_t end = clock();

        double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

        printf("Sorting time: %.10f seconds\n", time_taken);


        printf("\nSorted people:\n");

        for (int i = 0; i < count; i++)
        {
            printf("Name: %s | Age: %d\n", people[i].name, people[i].age);
        }
        FILE* output = fopen("People_out.txt", "w");

        if (output == NULL)
        {
            printf("Error creating output file!\n");
            return 1;
        }
        for (int i = 0; i < count; i++)
        {
            fprintf(output, "%s %d\n", people[i].name, people[i].age);
        }

        fclose(output);
        do
        {
            printf("\nDo you want to sort again?\n");
            printf("1. Yes\n");
            printf("2. No\n");
            printf("Your choice: ");

            if (scanf("%d", &again) != 1)
            {
                printf("Invalid input! Enter a number.\n");

                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF);

                again = 0;
            }
            else if (again != 1 && again != 2)
            {
                printf("Invalid choice! Choose 1 or 2.\n");
            }

        } while (again != 1 && again != 2);
    } while (again == 1);

}