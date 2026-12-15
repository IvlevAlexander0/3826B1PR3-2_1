#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include<time.h>
#include<string.h>
#include<ctype.h>

#define MAX_GOODS 50
#define MAX_ITEMS 100
#define MAX_PRICE 10000
#define MAX_QTY 99

typedef struct Product {
	char barcode[5];
	char name[101];
	int price;
	int discount;
};

typedef struct ReceiptItem {
	int productIndex;
	int quantity;
};

void clear() {
	int c;
	while ((c = getchar()) != '\n' && c != EOF);
}


int readint() {
	int x;
	while (scanf("%d", &x) != 1) {
		printf("Error: enter a number\n");
		clear();
	}
	clear();
	return x;
}

int validCode(const char* code) {
	if (strlen(code) != 4) {
		return 0;
	}
	for (int i = 0;i < 4;i++) {
		if (!isdigit((unsigned char)code[i])) {
			return 0;
		}
		
	}
	return 1;
}

int findproduct(Product products[], int count, const char* code) {
	for (int i = 0;i < count;i++) {
		if (strcmp(products[i].barcode, code) == 0) {
			return i;
		}
	}return -1;
}

void infproduct(Product products[], int k) {
	printf("\n Product \n");
	printf("Barcode: %s\n", products[k].barcode);
	printf("Name: %s\n", products[k].name);
	printf("Price: %d rub.\n", products[k].price);
	printf("Discount: %d%%\n", products[k].discount);
	printf("Price with discount: %.2f rub.\n", products[k].price * (100.0 - products[k].discount) / 100.0);
	
}

void printcheck(Product products[], ReceiptItem receipt[], int size) {
	if (size == 0) {
		printf("The check is empty\n");
		return;
	}
	int totalNoDisc = 0;
	int totalDisc = 0;
	int finalSum = 0;
	printf("%-20s | %6s | %3s | %4s | %10s\n", "Name", "Price", "Qty", "Disc", "Sum");

	for (int i = 0;i < size;i++) {
		int k = receipt[i].productIndex;
		int q = receipt[i].quantity;
		int sumNo = products[k].price * q;
		double sum = sumNo * (100.0 - products[k].discount) / 100.0;
		totalNoDisc += sumNo;
		totalDisc += (sumNo - sum);
		finalSum += sum;
		printf("%-20s | %6s | %3s | %4s | %10s\n", products[k].name, products[k].price, q, products[k].discount, sum);
	}
	printf("Total without discount: %d rub.\n", totalNoDisc);
	printf("Total discount: %.2f rub.\n", totalDisc);
	printf("Total to pay: %.2f rub.\n", finalSum);
	
}
int main() {
    Product products[MAX_GOODS];
    int count = 0;

    
    strcpy(products[0].barcode, "1234"); strcpy(products[0].name, "Milk 1L");        
    products[0].price = 90;  products[0].discount = 10;
    strcpy(products[1].barcode, "5678"); strcpy(products[1].name, "Bread white");    
    products[1].price = 45;  products[1].discount = 5;
    strcpy(products[2].barcode, "1111"); strcpy(products[2].name, "Cheese 200g");   
    products[2].price = 250; products[2].discount = 20;
    strcpy(products[3].barcode, "2222"); strcpy(products[3].name, "Apples 1kg");     
    products[3].price = 120; products[3].discount = 15;
    strcpy(products[4].barcode, "3333"); strcpy(products[4].name, "Chocolate dark"); 
    products[4].price = 150; products[4].discount = 30;
    count = 5;

    ReceiptItem receipt[MAX_ITEMS];
    int size = 0;

    int choice;

    while (1) {
        printf("\n MENU \n");
        printf("1. Add product\n");
        printf("2. Scan and show description\n");
        printf("3. Scan and add to check\n");
        printf("4. Print check\n");
        printf("5. Finish / new check\n");
        printf("0. Exit\n");
        printf("Choice: ");

        choice = readint();

        if (choice == 1) {
            if (count >= MAX_GOODS) {
                printf("Product base is full\n");
                continue;
            }

            Product p;
            char code[5];


            while (1) {
                printf("Enter barcode (4 digits): ");
                scanf("%4s", code);
                clear();

                if (!validCode(code)) {
                    printf("Error: barcode must be 4 digits (0-9)!\n");
                    continue;
                }
                if (findproduct(products, count, code) != -1) {
                    printf("Error: product with this barcode already exists\n");
                    continue;
                }
                break;
            }
            strcpy(p.barcode, code);


            printf("Enter product name: ");
            scanf(" %100[^\n]", p.name);
            clear();


            printf("Enter price: ");
            p.price = readint();
            if (p.price <= 0 || p.price > MAX_PRICE) {
                printf("Incorrect price\n");
                continue;
            }


            printf("Enter discount (1-50): ");
            p.discount = readint();
            if (p.discount < 1 || p.discount > 50) {
                printf("Incorrect discount\n");
                continue;
            }

            products[count] = p;
            count++;
            printf("Product is added\n");
        }
        else if (choice == 2) {
            char code[5];
            printf("Enter barcode: ");
            scanf("%4s", code);
            clear();

            if (!validCode(code)) {
                printf("Error: barcode must be 4 digits!\n");
                continue;
            }

            int k = findproduct(products, count, code);
            if (k == -1) {
                printf("The item was not found\n");
            }
            else {
                infproduct(products, k);
            }
        }
        else if (choice == 3) {
            char code[5];
            printf("Enter barcode: ");
            scanf("%4s", code);
            clear();

            if (!validCode(code)) {
                printf("Error: barcode must be 4 digits!\n");
                continue;
            }

            int k = findproduct(products, count, code);
            if (k == -1) {
                printf("The item was not found\n");
                continue;
            }

            int found = 0;
            for (int i = 0; i < size; i++) {
                if (receipt[i].productIndex == k) {
                    if (receipt[i].quantity >= MAX_QTY) {
                        printf("Too many units of this product\n");
                        found = 2;
                        break;
                    }
                    receipt[i].quantity++;
                    found = 1;
                    break;
                }
            }
            if (found == 2) continue;

            if (found == 0) {
                if (size == MAX_ITEMS) {
                    printf("The check is full\n");
                    continue;
                }
                receipt[size].productIndex = k;
                receipt[size].quantity = 1;
                size++;
            }

            printf("The item was added to the check\n");
        }
        else if (choice == 4) {
            printcheck(products, receipt, size);
        }
        else if (choice == 5) {
            if (size == 0) {
                printf("The check is empty. Add at least 1 product\n");
                continue;
            }

            printcheck(products, receipt, size);

            printf("\n1. Start the new check\n");
            printf("0. Complete the work\n");

            int c = readint();
            if (c == 0) {
                break;
            }
            else if (c == 1) {
                size = 0;
                printf("A new check has been started\n");
            }
            else {
                printf("Incorrect choice\n");
            }
        }
        else if (choice == 0) {
            printf("Exit\n");
            break;
        }
        else {
            printf("Incorrect poin of menu\n");
        }
    }
    return 0;
}
