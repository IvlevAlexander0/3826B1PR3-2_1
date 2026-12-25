#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <string.h>
#define MAX_PRODUCTS 50

int findProduct(char barcodes[][5], int totalProducts, char code[]) {
    for (int i = 0; i < totalProducts; i++) {
        if (strcmp(barcodes[i], code) == 0) {
            return i;
        }
    }
    return -1;
}

void printReceipt(char names[][101], int prices[], int discounts[], int receiptIndex[], int receiptCount[], int receiptSize) {
    if (receiptSize == 0) {
        printf("Receipt is empty\n");
        return;
    }

    int totalWithoutDiscount = 0;
    int totalWithDiscount = 0;

    for (int i = 0; i < receiptSize; i++) {
        int idx = receiptIndex[i];
        int qty = receiptCount[i];
        int price = prices[idx];
        int disc = discounts[idx];

        int sumFull = price * qty;
        int sumDiscounted = sumFull - (sumFull * disc / 100);

        totalWithoutDiscount += sumFull;
        totalWithDiscount += sumDiscounted;

        printf("%s - %d - %d - %d%% - %d\n", names[idx], price, qty, disc, sumDiscounted);
    }

    int totalDiscount = totalWithoutDiscount - totalWithDiscount;

    printf("Total cost: %d\n", totalWithoutDiscount);
    printf("Total discount: %d\n", totalDiscount);
    printf("To pay: %d\n", totalWithDiscount);
}

int main() {
    char barcodes[MAX_PRODUCTS][5] = { "1111", "2222", "3333", "4444", "5555" };
    char names[MAX_PRODUCTS][101] = {
        "Milk",
        "White Bread",
        "Russian Cheese",
        "Red Apples",
        "Milk Chocolate"
    };
    int prices[MAX_PRODUCTS] = { 85, 45, 250, 120, 95 };
    int discounts[MAX_PRODUCTS] = { 5, 10, 15, 20, 50 };
    int totalProducts = 5;

    int receiptIndex[MAX_PRODUCTS];
    int receiptCount[MAX_PRODUCTS];
    int receiptSize = 0;

    int choice;

    while (1) {
        printf("\n1. Add product\n");
        printf("2. Scan product\n");
        printf("3. Scan and add to receipt\n");
        printf("4. Print receipt\n");
        printf("5. Final receipt\n");
        printf("Choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            if (totalProducts >= MAX_PRODUCTS) {
                printf("Database is full\n");
                continue;
            }

            char newCode[10];
            printf("Barcode: ");
            scanf("%s", newCode);

            int valid = 1;
            if (strlen(newCode) != 4) {
                valid = 0;
            }
            else {
                for (int i = 0; i < 4; i++) {
                    if (newCode[i] < '0' || newCode[i] > '9') {
                        valid = 0;
                    }
                }
            }

            if (!valid) {
                printf("Invalid barcode\n");
                continue;
            }

            if (findProduct(barcodes, totalProducts, newCode) != -1) {
                printf("Barcode already exists\n");
                continue;
            }

            strcpy(barcodes[totalProducts], newCode);

            printf("Name: ");
            getchar();
            fgets(names[totalProducts], 101, stdin);
            names[totalProducts][strcspn(names[totalProducts], "\n")] = 0;

            printf("Price: ");
            scanf("%d", &prices[totalProducts]);

            int disc;
            printf("Discount (1-50): ");
            scanf("%d", &disc);
            if (disc < 1 || disc > 50) {
                disc = 1;
            }
            discounts[totalProducts] = disc;

            totalProducts++;
            printf("Added\n");

        }
        else if (choice == 2) {
            char code[10];
            printf("Barcode: ");
            scanf("%s", code);

            int idx = findProduct(barcodes, totalProducts, code);
            if (idx == -1) {
                printf("Not found\n");
            }
            else {
                printf("%s - %d - %d%%\n", names[idx], prices[idx], discounts[idx]);
            }

        }
        else if (choice == 3) {
            char code[10];
            printf("Barcode: ");
            scanf("%s", code);

            int idx = findProduct(barcodes, totalProducts, code);
            if (idx == -1) {
                printf("Not found\n");
            }
            else {
                int foundInReceipt = -1;
                for (int i = 0; i < receiptSize; i++) {
                    if (receiptIndex[i] == idx) {
                        foundInReceipt = i;
                        break;
                    }
                }

                if (foundInReceipt != -1) {
                    receiptCount[foundInReceipt]++;
                }
                else {
                    receiptIndex[receiptSize] = idx;
                    receiptCount[receiptSize] = 1;
                    receiptSize++;
                }
                printf("Added to receipt\n");
            }

        }
        else if (choice == 4) {
            printReceipt(names, prices, discounts, receiptIndex, receiptCount, receiptSize);

        }
        else if (choice == 5) {
            if (receiptSize == 0) {
                printf("Receipt is empty\n");
                continue;
            }

            printReceipt(names, prices, discounts, receiptIndex, receiptCount, receiptSize);

            int nextAction;
            printf("1 - New receipt, 2 - Exit: ");
            scanf("%d", &nextAction);

            if (nextAction == 1) {
                receiptSize = 0;
            }
            else {
                break;
            }

        }
        else {
            printf("Invalid choice\n");
        }
    }

    return 0;
}
