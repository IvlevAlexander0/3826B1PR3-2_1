#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

int main() {
    char codes[50][5] = {"1001", "1002", "1003", "1004", "1005"};
    char names[50][101] = {"milk", "bread", "cheese", "apples", "chocolate"};
    int prices[50] = {100, 60, 169, 150, 130};
    int discounts[50] = {10, 5, 15, 20, 25};
    int qty[50] = {0};

    int count=5;
    int choice;
    char code[20];
    char ch;
    int c;

    while (1) {
        printf("1. add product\n");
        printf("2. scan info\n");
        printf("3. add to check\n");
        printf("4. show check\n");
        printf("5. final check\n");
        printf("choice: ");

        if (scanf("%d%c", &choice, &ch) != 2 || ch != '\n') {
            printf("wrong input\n");
            while ((c = getchar()) != '\n' && c != EOF);
            continue;
        }

        if (choice == 1) {
            if (count >= 50) {
                printf("database full\n");
                continue;
            }
            printf("new code (4 digits): ");
            scanf("%19s", code);
            while ((c = getchar()) != '\n' && c != EOF);

            int f = 1;
            if (strlen(code) != 4) {
                f = 0;
            }
            else {
                for (int i = 0; i < 4; i++) {
                    if (code[i] < '0' || code[i] > '9') {
                        f = 0;
                    }
                }
            }
            if (f == 0) {
                printf("wrong code\n");
                continue;
            }

            int exists = 0;
            for (int i = 0; i < count; i++) {
                if (strcmp(codes[i], code) == 0) {
                    exists = 1;
                }
            }
            if (exists == 1) {
                printf("code already exists\n");
                continue;
            }

            char name[101];
            int price, discount;

            printf("name (no spaces): ");
            scanf("%100s", name);
            while ((c = getchar()) != '\n' && c!= EOF);

            printf("price: ");
            if (scanf("%d%c", &price, &ch)!= 2 || ch !='\n' || price <= 0) {
                printf("wrong price\n");
                if (ch != '\n') {
                    while ((c = getchar()) != '\n' && c != EOF);
                }
                continue;
            }

            printf("discount (1-50): ");
            if (scanf("%d%c", &discount, &ch) != 2 || ch != '\n' || discount < 1 || discount > 50) {
                printf("wrong discount\n");
                if (ch != '\n') {
                    while ((c = getchar()) != '\n' && c != EOF);
                }
                continue;
            }

            strcpy(codes[count], code);
            strcpy(names[count], name);
            prices[count] = price;
            discounts[count] = discount;
            count++;
            printf("added\n");

        }
        else if (choice == 2) {
            printf("enter code: ");
            scanf("%19s", code);
            while ((c = getchar()) != '\n' && c != EOF);

            int found = -1;
            for (int i = 0; i <count; i++) {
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
            scanf("%19s", code);
            while ((c = getchar()) != '\n' && c != EOF);

            int found = -1;
            for (int i = 0; i < count; i++) {
                if (strcmp(codes[i], code) == 0) {
                    found = i;
                    break;
                }
            }
            if (found ==-1) {
                printf("not found\n");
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
            for (int i = 0; i < count; i++) {
                if (qty[i] > 0) {
                    double s = prices[i] * qty[i];
                    double d = s * discounts[i] / 100.0;
                    double f = s - d;
                    printf("%s | %d rub | x%d | -%d%% | %.2lf rub\n", names[i], prices[i], qty[i], discounts[i], f);
                    sum_no_disc += s;
                    sum_disc += d;
                    sum_final += f;
                }
            }
            printf("without discount: %.2lf\n", sum_no_disc);
            printf("discount: %.2lf\n", sum_disc);
            printf("total: %.2lf\n", sum_final);

            if (choice == 5) {
                int next;
                printf("1 - new check, 2 - exit: ");
                if (scanf("%d%c", &next, &ch) != 2 || ch != '\n' || (next != 1 && next != 2)) {
                    printf("wrong choice\n");
                    if (ch != '\n') {
                        while ((c = getchar()) != '\n' && c != EOF);
                    }
                    continue;
                }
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
