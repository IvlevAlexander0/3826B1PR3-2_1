#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

int main() {
	srand((unsigned int)time(NULL));

	int n;
	do {
		printf_s("the length of the number (from 2 to 5)\n");
		if (scanf_s("%d", &n) != 1) {
			printf_s("invalid input\n");

			while ((getchar()) != '\n') {
			}

			n = 0;
			continue;
		}
		while ((getchar()) != '\n') {
		}
	} while (n < 2 || n > 5);

	char secret[6];
	int used[10] = { 0 };

	for (int i = 1; i < n; i++) {
		int d;
		do {
			d = rand() % 10;
		} while (used[d] || (i == 0 && d == 0));
		secret[i] = '0' + d;
		used[d] = 1;
	}
	secret[n] = '\0';
	printf_s("The computer has guessed the number. Try to guess it!\n");

	char guess[6];
	int attempts = 0;

	while (1) {
		printf_s("your option: \n");
		if (scanf_s("%5s", guess, (unsigned int)sizeof(guess)) != 1) {
			printf_s("input error\n");
			return 1;
		}
		if ((int)strlen(guess) != n) {
			printf_s("incorrect length. please tre again\n");
			continue;
		}
		if (guess[0] == '0') {
			printf_s("0 cannot be the first\n");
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
		}
		if (!valid) {
			printf_s("invalid input. digits must be different and numeric\n");
			continue;
		}

		attempts++;

		int bulls = 0, cows = 0;
		for (int i = 0; i < n; i++) {
			if (secret[i] == guess[i]) {
				bulls++;
			}
		}
		for (int i = 0; i < n; i++) {
			for (int j = 0; j < n; j++) {
				if (secret[i] == guess[j] && i != j) {
					cows++;
				}
			}
		}

		printf_s("bulls: %d,cows: %d\n", bulls, cows);

		if (bulls == n) {
			printf_s("You guessed it! secret: %s, attempts: %d\n", secret, attempts);
			break;
		}
	}
	return 0;
}