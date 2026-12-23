#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

#define MAX 50

int findProduct(char codes[][5], int count, char code[]) {
    for (int i = 0; i < count; i++) {
        if (strcmp(codes[i], code) == 0) {
            return i;
        }
    }
    return -1;
}

void printCheck(char names[][101], int prices[], int discounts[],
    int check[], int quantity[], int size) {

    int sum = 0;
    int discountSum = 0;

    if (size == 0) {
        printf("Check is empty\n");
        return;
    }

    printf("\n----- CHECK -----\n");

    for (int i = 0; i < size; i++) {
        int k = check[i];
        int total = prices[k] * quantity[i];
        int d = total * discounts[k] / 100;

        printf("%s | %d rub | x%d | -%d%% | %d rub\n",
            names[k], prices[k], quantity[i], discounts[k], total - d);

        sum += total;
        discountSum += d;
    }

    printf("-----------------\n");
    printf("Total without discount: %d rub\n", sum);
    printf("Discount: %d rub\n", discountSum);
    printf("Total to pay: %d rub\n", sum - discountSum);
}

int main() {
    char codes[MAX][5] = {
        "1001", "1002", "1003", "1004", "1005"
    };

    char names[MAX][101] = {
        "Milk", "Bread", "Cheese", "Apples", "Chocolate"
    };

    int prices[MAX] = { 100, 60, 169, 150, 130 };
    int discounts[MAX] = { 10, 5, 15, 20, 25 };

    int count = 5;

    int check[MAX];
    int quantity[MAX];
    int size = 0;

    int choice;
    char code[100];
    int c;

    while (1) {
        printf("\n----- ELECTRONIC CASH REGISTER -----\n");
        printf("1. Add product\n");
        printf("2. Find product\n");
        printf("3. Add product to check\n");
        printf("4. Show check\n");
        printf("5. Complete purchase\n");
        printf("Choose: ");

        if (scanf("%d", &choice) != 1) {
            printf("Wrong input\n");
            while ((c = getchar()) != '\n' && c != EOF);
            continue;
        }

        while ((c = getchar()) != '\n' && c != EOF);

        if (choice == 1) {
            if (count == MAX) {
                printf("Database is full\n");
                continue;
            }

            printf("Enter barcode (4 digits): ");
            scanf("%99s", code);
            while ((c = getchar()) != '\n' && c != EOF);

            int valid = 1;

            if (strlen(code) != 4) {
                valid = 0;
            }
            else {
                for (int i = 0; i < 4; i++) {
                    if (code[i] < '0' || code[i] > '9') {
                        valid = 0;
                    }
                }
            }

            if (valid == 0) {
                printf("Wrong barcode\n");
                continue;
            }

            if (findProduct(codes, count, code) != -1) {
                printf("Barcode already exists\n");
                continue;
            }

            printf("Enter product name: ");
            if (scanf(" %100[^\n]", names[count]) != 1) {
                printf("Wrong name\n");
                continue;
            }
            while ((c = getchar()) != '\n' && c != EOF);

            printf("Enter price: ");
            if (scanf("%d", &prices[count]) != 1 || prices[count] <= 0) {
                printf("Wrong price\n");
                while ((c = getchar()) != '\n' && c != EOF);
                continue;
            }
            while ((c = getchar()) != '\n' && c != EOF);

            printf("Enter discount (1-50): ");
            if (scanf("%d", &discounts[count]) != 1 ||
                discounts[count] < 1 || discounts[count] > 50) {
                printf("Wrong discount\n");
                while ((c = getchar()) != '\n' && c != EOF);
                continue;
            }
            while ((c = getchar()) != '\n' && c != EOF);

            strcpy(codes[count], code);
            count++;

            printf("Product added\n");
        }

        else if (choice == 2) {
            printf("Enter barcode: ");
            scanf("%99s", code);
            while ((c = getchar()) != '\n' && c != EOF);

            int k = findProduct(codes, count, code);

            if (k == -1) {
                printf("Product not found\n");
            }
            else {
                printf("Name: %s\n", names[k]);
                printf("Price: %d rub\n", prices[k]);
                printf("Discount: %d%%\n", discounts[k]);
            }
        }

        else if (choice == 3) {
            printf("Enter barcode: ");
            scanf("%99s", code);
            while ((c = getchar()) != '\n' && c != EOF);

            int k = findProduct(codes, count, code);

            if (k == -1) {
                printf("Product not found\n");
                continue;
            }

            int found = 0;

            for (int i = 0; i < size; i++) {
                if (check[i] == k) {
                    quantity[i]++;
                    found = 1;
                    break;
                }
            }

            if (found == 0) {
                check[size] = k;
                quantity[size] = 1;
                size++;
            }

            printf("Product added to check\n");
        }

        else if (choice == 4) {
            printCheck(names, prices, discounts,
                check, quantity, size);
        }

        else if (choice == 5) {
            if (size == 0) {
                printf("Check is empty\n");
                continue;
            }

            printCheck(names, prices, discounts,
                check, quantity, size);

            int answer;

            printf("\n1. Start new check\n");
            printf("0. Exit\n");
            printf("Choose: ");

            if (scanf("%d", &answer) != 1) {
                printf("Wrong choice\n");
                while ((c = getchar()) != '\n' && c != EOF);
                continue;
            }
            while ((c = getchar()) != '\n' && c != EOF);

            if (answer == 1) {
                size = 0;
                printf("New check started\n");
            }
            else if (answer == 0) {
                printf("Goodbye!\n");
                break;
            }
            else {
                printf("Wrong choice\n");
            }
        }

        else {
            printf("Wrong choice\n");
        }
    }

    return 0;
}
