#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

void clearInputBuffer()
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

int hasRepeatedDigits(char number[])
{
    int used[10] = { 0 };

    for (int i = 0; number[i] != '\0'; i++)
    {
        if (number[i] < '0' || number[i] > '9')
        {
            return 1;
        }

        int digit = number[i] - '0';

        if (used[digit])
        {
            return 1;
        }

        used[digit] = 1;
    }

    return 0;
}

void generateSecret(char secret[], int n)
{
    int used[10] = { 0 };

    secret[0] = '1' + rand() % 9;
    used[secret[0] - '0'] = 1;

    for (int i = 1; i < n; i++)
    {
        int digit;

        do
        {
            digit = rand() % 10;
        } while (used[digit]);

        secret[i] = '0' + digit;
        used[digit] = 1;
    }

    secret[n] = '\0';
}

int main()
{
    int n;
    char secret[6];
    char guess[100];
    int bulls, cows;
    int attempts = 0;

    srand((unsigned int)time(NULL));

    printf("Welcome to Bulls and Cows!\n");

    while (1)
    {
        printf("\nChoose the number length (2-5): ");

        if (scanf("%d", &n) != 1)
        {
            printf("Invalid input! Enter a number.\n");
            clearInputBuffer();
            continue;
        }

        clearInputBuffer();

        if (n >= 2 && n <= 5)
        {
            break;
        }

        printf("The length must be between 2 and 5.\n");
    }

    generateSecret(secret, n);

    printf("\nThe computer has chosen a %d-digit number.\n", n);
    printf("Try to guess it!\n");

    while (1)
    {
        printf("\nEnter your guess: ");

        if (fgets(guess, sizeof(guess), stdin) == NULL)
        {
            printf("Input error!\n");
            return 1;
        }

        if (strchr(guess, '\n') == NULL && !feof(stdin))
        {
            clearInputBuffer();
            printf("Input is too long! Try again.\n");
            continue;
        }

        guess[strcspn(guess, "\r\n")] = '\0';

        if (strlen(guess) != (size_t)n)
        {
            printf("Your guess must contain exactly %d digits.\n", n);
            continue;
        }

        if (guess[0] == '0')
        {
            printf("The first digit cannot be zero.\n");
            continue;
        }

        if (hasRepeatedDigits(guess))
        {
            printf("Enter digits without repetition.\n");
            continue;
        }

        attempts++;

        bulls = 0;
        cows = 0;

        for (int i = 0; i < n; i++)
        {
            if (guess[i] == secret[i])
            {
                bulls++;
            }
            else
            {
                for (int j = 0; j < n; j++)
                {
                    if (guess[i] == secret[j])
                    {
                        cows++;
                        break;
                    }
                }
            }
        }

        printf("Bulls: %d\n", bulls);
        printf("Cows: %d\n", cows);

        if (bulls == n)
        {
            printf("\nCongratulations! You guessed the number!\n");
            printf("Number of attempts: %d\n", attempts);
            break;
        }
    }

    return 0;
}
