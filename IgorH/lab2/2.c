#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

void main()
{
    char c;
    int word = 0, num = 0;
    int inWord = 0, inNum = 0;
    while ((c = getchar()) != '\n') {
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {
            if (!inWord) {
                word++;
            }
            inWord = 1;
            inNum = 0;
        }
        else if (c >= '0' && c <= '9') {
            if (!inNum) {
                num++;
            }
            inNum = 1;
            inWord = 0;
        }
        else {
            inWord = 0;
            inNum = 0;
        }
    }
    printf("words: %d\n", word);
    printf("numbers: %d\n", num);
}
