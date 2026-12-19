
#include <stdio.h>

int isEnglishLetter(int ch)
{
    return (ch >= 'A' && ch <= 'Z') ||
        (ch >= 'a' && ch <= 'z');
}

int isDigit(int ch)
{
    return ch >= '0' && ch <= '9';
}

int main()
{
    int ch;
    int words = 0;
    int numbers = 0;
    int currentType = 0;

    printf("Enter a line of text:");

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        if (isEnglishLetter(ch))
        {
            if (currentType != 1)
            {
                words++;
            }

            currentType = 1;
        }
        else if (isDigit(ch))
        {
            if (currentType != 2)
            {
                numbers++;
            }

            currentType = 2;
        }
        else
        {
            currentType = 0;
        }
    }

    printf("\nNumber of words: %d\n", words);
    printf("Number of numbers: %d\n", numbers);

    return 0;
}
