#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
	int n;
	int secret[5];
	int guess[5];
	int used[10] = { 0 };
	printf("enter length (2-5):\n");
	scanf("%d", &n);

	if (n < 2 || n>5) {
		printf("error\n");
		return 1;
	}
	srand(time(NULL));
	for (int i = 0; i < n;i++) {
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
		int number;
		printf("enter number:\n");
		scanf("%d", &number);

		int temp = number;
		for (int i = n - 1; i >= 0;i--) {
			guess[i] = temp % 10;
			temp = temp / 10;
		}

		if (temp != 0 || guess[0] == 0) {
			printf("wrong number\n");
			continue;
		}

		int repeat = 0;
		for (int i = 0; i < n; i++) {
			for (int j = i + 1; j < n;j++) {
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

		for (int i = 0;i < n;i++) {
			if (guess[i] == secret[i]) {
				bulls++;
			}
			else {
				for (int j = 0;j < n;j++) {
					if (guess[i] == secret[j]) {
						cows++;
					}
				}
			}
		}
		printf("bulls: %d, cows: %d\n", bulls, cows);
	}
	printf("you win, attempts: %d\n", attempts);
	return 0;
}