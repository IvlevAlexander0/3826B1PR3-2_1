
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

int main() {
    int n;
    char secret[6];
    char guess[100];
    int used[10] = { 0 };

    printf("enter length (2-5):\n");
    if (scanf("%d", &n) != 1 || n < 2 || n > 5) {
        printf("error\n");
        return 1;
    }

    srand(time(NULL));

    for (int i = 0; i < n; i++) {
        int d;

        do {
            d = rand() % 10;
        } while (used[d] == 1 || (i == 0 && d == 0));

        secret[i] = '0' + d;
        used[d] = 1;
    }

    secret[n] = '\0';

    int attempts = 0;
    int bulls = 0;

    while (bulls != n) {
        printf("Enter number:\n");
        scanf("%99s", guess);

        if ((int)strlen(guess) != n) {
            printf("Wrong length\n");
            continue;
        }

        if (guess[0] == '0') {
            printf("0 cannot be the first\n");
            continue;
        }

        int used_guess[10] = { 0 };
        int valid = 1;

        for (int i = 0; i < n; i++) {
            if (guess[i] < '0' || guess[i] > '9') {
                valid = 0;
                break;
            }

            int d = guess[i] - '0';

            if (used_guess[d] == 1) {
                valid = 0;
                break;
            }

            used_guess[d] = 1;
        }

        if (valid == 0) {
            printf("Invalid number\n");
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

        printf("Bulls: %d, Cows: %d\n", bulls, cows);
    }

    printf("You win! Secret: %s, attempts: %d\n", secret, attempts);

    return 0;
}
