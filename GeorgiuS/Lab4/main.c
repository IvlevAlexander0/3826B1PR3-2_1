#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

int main() {
	char codes[50][5] = { "1001", "1002", "1003", "1004", "1005" };
	char names[50][101] = { "milk", "bread", "cheese", "apples", "chocolate" };
	int prices[50] = { 100, 60, 169, 150, 130 };
	int discounts[50] = { 10, 5, 15, 20, 25 };
	int qty[50] = { 0 };

	int count = 5;
	int choice;
	char code[5];

	while (1) {
		printf("\n1. add product\n");
		printf("2. scan info\n");
		printf("3. add to check\n");
		printf("4. show check\n");
		printf("5. final check\n");
		printf("choice: ");
		scanf("%d", &choice);

		if (choice == 1) {
			if (count >= 50) {
				printf("database full\n");
				continue;
			}
			printf("new code (4 digits):\n");
			scanf("%4s", codes[count]);

			int exists = 0;
			for (int i = 0; i < count; i++) {
				if (strcmp(codes[i], codes[count]) == 0) {
					exists = 1;
				}
			}
			if (exists == 1) {
				printf("code already exists\n");
				continue;
			}

			printf("name:\n");
			scanf("%100s", names[count]);
			printf("price:\n");
			scanf("%d", &prices[count]);
			printf("discount:\n");
			scanf("%d", &discounts[count]);

			if (discounts[count] < 1 || discounts[count] > 50) {
				printf("wrong discount\n");
				continue;
			}

			count++;
			printf("added\n");
		}
		else if (choice == 2) {
			printf("enter code:\n");
			scanf("%4s", code);
			int found = -1;
			for (int i = 0; i < count;i++) {
				if (strcmp(codes[i], code) == 0) {
					found = i;
					break;
				}
			}
			if (found == -1) {
				printf("not found\n");
			}
			else {
				printf("%s - %d rub, discount %d%%\n", names[found], prices[found], discounts[found]);
			}
		}
		else if (choice == 3) {
			printf("enter code: ");
			scanf("%4s", code);
			int found = -1;
			for (int i = 0; i < count;i++) {
				if (strcmp(codes[i], code) == 0) {
					found = i;
					break;
				}
			}
			if (found == -1) {
				printf("not found");
			}
			else {
				qty[found]++;
				printf("added %s (count: %d)\n", names[found], qty[found]);
			}
		}
		else if (choice == 4 || choice == 5) {
			double sum_no_disc = 0;
			double sum_disc = 0;
			double sum_final = 0;

			printf("check\n");
			for (int i = 0; i < count;i++) {
				if (qty[i] > 0) {
					double s = prices[i] * qty[i];
					double d = (s * discounts[i]) / 100.0;
					double f = s - d;
					printf("%s | %d rub | x%d | -%d%% | %.2lf rub\n", names[i], prices[i], qty[i], discounts[i], f);
					sum_no_disc += s;
					sum_disc += d;
					sum_final += f;
				}
			}
			printf("without discont: %.2lf\n", sum_no_disc);
			printf("discount: %.2lf\n", sum_disc);
			printf("totall: %.2lf\n", sum_final);

			if (choice == 5) {
				int next;
				printf("1 - new check, 2 - exit:\n");
				scanf("%d", &next);
				if (next == 1) {
					for (int i = 0; i < 50; i++) {
						qty[i] = 0;
					}
					printf("new check started\n");
				}
				else {
					break;
				}
			}
		}
		else {
			printf("wrong choice\n");
		}
	}
	return 0;
}