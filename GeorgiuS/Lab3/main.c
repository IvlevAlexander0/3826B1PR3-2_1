#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int main() {
    int n;
    int secret[5];
    int guess[5];
    int used[10] = { 0 };
    char str[100];

    while (1) {
        printf("enter length n (2-5):\n");
        scanf("%99s", str);
        while (getchar() != '\n');

        int f = 1;
        for (int i = 0; str[i] != '\0'; i++) {
            if (str[i] < '0' || str[i]> '9') {
                f = 0;
            }
        }
        if (f == 0 || strlen(str) != 1) {
            printf("wrong input\n");
            continue;
        }

        n = str[0] - '0';
        if (n < 2 || n > 5) {
            printf("wrong length\n");
            continue;
        }
        break;
    }
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        int digit;
        do {
            digit = rand() % 10;
        } while ((i == 0 && digit == 0) || used[digit] == 1);

        secret[i] = digit;
        used[digit] = 1;
    }

    int bulls = 0;
    int attempts = 0;
    while (bulls != n) {
        printf("enter number:\n");
        scanf("%99s", str);
        while (getchar() != '\n');

        int f = 1;
        for (int i = 0; str[i] != '\0'; i++) {
            if (str[i] < '0' || str[i] > '9') {
                f = 0;
            }
        }
        if (f == 0) {
            printf("wrong input\n");
            continue;
        }

        if ((int)strlen(str) != n || str[0] == '0') {
            printf("wrong number\n");
            continue;
        }

        for (int i = 0; i < n; i++) {
            guess[i] = str[i] - '0';
        }

        int repeat = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (guess[i] == guess[j]) {
                    repeat = 1;
                }
            }
        }
        if (repeat == 1) {
            printf("digits repeat\n");
            continue;
        }

        attempts++;
        bulls = 0;
        int cows = 0;

        for (int i = 0; i < n; i++) {
            if (guess[i] == secret[i]) {
                bulls++;
            }
            else {
                for (int j = 0; j < n; j++) {
                    if (guess[i] == secret[j]) {
                        cows++;
                    }
                }
            }
        }
        printf("bulls: %d, cows: %d\n", bulls, cows);
    }
    printf("you win! attempts: %d\n", attempts);
    return 0;
}
