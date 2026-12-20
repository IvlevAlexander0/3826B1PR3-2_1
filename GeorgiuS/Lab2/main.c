#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
	int mode;
	printf("choose mode (1 or 2):\n");
	scanf("%d", &mode);
	if (mode == 1) {
		srand(time(NULL));
		int secret = rand() % 1000 + 1;
		int guess = 0;
		int attempts = 0;

		while (guess != secret) {
			printf("enter number:\n");
			scanf("%d", &guess);
			attempts++;

		if (guess < secret) {
			printf("more\n");
		}
		else if (guess > secret) {
			printf("less\n");
		}
		else {
			printf("you win\n");
		}

	}
	printf("attempts: %d\n", attempts);
}
	else if (mode == 2) {
		int low = 1;
		int high = 1000;
		int guess;
		int attempts = 0;
		char answer = ' ';

		while (answer != '=') {
			if (low > high) {
				printf("error\n");
				return 1;
			}
			guess = (low + high) / 2;
			attempts++;

			printf("is it %d? (>,<,=):\n", guess);
			scanf(" %c", &answer);

			if (answer == '>') {
				low = guess + 1;
			}
			else if (answer == '<') {
				high = guess - 1;
			}
			else if (answer != '=') {
				printf("wrong symnol\n");
				attempts--;
			}
		}
		printf("attempts: %d\n", attempts);
	}
	else {
		printf("wrong mode\n");
	}
	return 0;
}