#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>

int main() {
    char s[100];
    int word_count = 0;
    int number_count = 0;

    printf("Enter string: ");

    while (scanf("%99s", s) == 1) {
        int has_let = 0, has_num = 0, has_other = 0;
        for (int i = 0; s[i] != '\0'; i++) {
            if ((s[i] >= 'a' && s[i] <= 'z') || (s[i] >= 'A' && s[i] <= 'Z'))
                has_let = 1;
            else if (s[i] >= '0' && s[i] <= '9')
                has_num = 1;
            else
                has_other = 1;
        }

        if (!has_other) {
            if (has_let && !has_num) {
                word_count++;
            }
            else if (has_num && !has_let) {
                number_count++;
            }
        }

        if (getchar() == '\n') {
            break;
        }
    }

    printf("Word count: %d\n", word_count);
    printf("Number count: %d\n", number_count);

    return 0;
}