#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main()
{
    printf("write count numbers:\n");
    srand((unsigned int)time(NULL));
    int n = 0;
    int c;
    scanf_s("%d", &n);
    while (!(n >= 2 && n <= 5 && (c = getchar()) == '\n'))
    {
        printf("eror(1)n\n");
        while ((c = getchar()) != '\n' && c != EOF);
        n = 0;
        scanf_s("%d", &n);
    }
    int cow = 0;
    int bull = 0;
    char str[5];
    int i = 0;
    char rstr[5] = { 0 };
    while (i < n)
    {
        int f = 1;
        int p = rand() % 10 + '0';

        for (int j = 0; j < n; j++)
        {
            if (p == rstr[j])
            {
                f = 0;
            }
        }
        if (f == 1)
        {
            rstr[i] = p;
            i = i + 1;
        }
    }
    printf("\n");
    i = 0;
    printf("Enter your numbers: ");

    while (bull != n)
    {
        bull = 0;
        cow = 0;
        int f = 1;
        while ((c = getchar()) != '\n' && c != EOF)
        {
            if (c >= '0' && c <= '9' && i < n)
            {
                for (int j = 0; j < i; j++)
                {
                    if ((char)c == str[j])
                    {
                        f = 0;
                    }
                }
                str[i] = (char)c;
                i = i + 1;
            }
            else
            {
                f = 0;
            }
        }
        if (c == EOF && i == 0) return;
        if (f == 0 || i != n)
        {
            printf("eror(2)\n");
            i = 0;
            if (c == EOF) return;
            continue;
        }
        i = 0;
        for (int i = 0; i < n; i++)
        {
            if (str[i] == rstr[i])
            {
                bull = bull + 1;
            }
        }
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (str[i] == rstr[j] && j != i)
                {
                    cow = cow + 1;
                }
            }
        }
        for (int i = 0; i < n; i++)
        {
            printf("%c", str[i]);
        }
        printf("  cows: %d | bulls: %d\n", cow, bull);
        i = 0;
        if (c == EOF && bull != n) return;
    }
    printf("You win!");
}
