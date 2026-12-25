#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int rand_num(int n) {
	int sec = 0;
	int arr[10] = { 0,1,2,3,4,5,6,7,8,9 };
	for (int i = 0; i < 10; i++) {
		int r = rand() % (i + 1);
		int tmp = arr[i];
		arr[i] = arr[r];
		arr[r] = tmp;
	}
	if (arr[0] == 0) {
		arr[0] = arr[1];
		arr[1] = 0;
	}
	for (int i = 0; i < n; i++) {
		sec = sec * 10 + arr[i];
	}
	return sec;
}

int main() {
	char oper[64];
	char c;
	int n;
	while (1) {
		int i = 0;
		printf("Enter the quantity of numbers from 2 to 5: ");
		while ((c = getchar()) != '\n' && c != EOF) {
			oper[i++] = c;
		}
		n = oper[0] - '0';
		if (i == 1 && n > 1 && n < 6) {
			break;
		}
		else printf("Invalid input\n");
	}

	int num = rand_num(n);
	int ans;

	while (1) {
		int cows = 0, bulls = 0;
		printf("Your answer: ");
		scanf("%d", &ans);

		int num_arr[5];
		int ans_arr[5];
		int temp_num = num;
		int temp_ans = ans;

		for (int i = n - 1; i >= 0; i--) {
			num_arr[i] = temp_num % 10;
			ans_arr[i] = temp_ans % 10;
			temp_num /= 10;
			temp_ans /= 10;
		}

		for (int i = 0; i < n; i++) {
			if (ans_arr[i] == num_arr[i]) {
				bulls++;
			}
			else {
				for (int j = 0; j < n; j++) {
					if (ans_arr[i] == num_arr[j]) {
						cows++;
						break;
					}
				}
			}
		}

			printf("Cows - %d, Bulls - %d\n", cows, bulls);

			if (bulls == n) {
				printf("Victory\n");
				break;
			}
		}

	return 0;
}
