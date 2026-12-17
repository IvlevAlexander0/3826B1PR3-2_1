#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct Product {
	char barcode[5];
	char name[101];
	int price;
	int discount;
} Product;

typedef struct Receipt {
	int index;
	int quantity;
} Receipt;

int find_product(Product products[], int count, char barcode[]) {
	int i;
	for (i = 0; i < count; i++) {
		if (strcmp(products[i].barcode, barcode) == 0) {
			return i;
		}
	}
	return -1;
}

void add_product(Product products[], int* count) {
	int i;
	if (*count >= MAX) {
		printf_s("there’s no room for new products\n");
		return;
	}
	printf_s("enter the product name: ");
	scanf_s(" %100[^\n]", products[*count].name);

	printf_s("enter the barcode (4 digits): ");
	scanf_s("%4s", products[*count].barcode);

	if (strlen(products[*count].barcode) != 4) {
		printf_s("mistake! The barcode must contain 4 digits\n");
		return;
	}

	for (i = 0;i < 4;i++) {
		if (products[*count].barcode[i] < '0' || products[*count].barcode[i] > '9') {
			printf_s("mistake! The barcode must contain only numbers\n");
			return;
		}
	}

		printf_s("enter the price: ");
		if (scanf_s("%d", &products[*count].price) != 1 || products[*count].price <= 0) {
			printf_s("incorrect price\n");
			return;
		}

		printf_s("enter the discount: ");
		if (scanf_s("%d", &products[*count].discount) != 1 || products[*count].discount < 0 || products[*count].discount > 50) {
			printf_s("incorrect discount\n");
			return;
		}

		(*count)++;
		printf_s("the product has been successfully added!\n");
	}

	void show_product(Product products[], int count) {
		char barcode[5];
		int index;

		printf_s("Enter the product barcode: ");
		scanf_s("%4s", barcode, (unsigned)sizeof(barcode));

		index = find_product(products, count, barcode);
		if (index == -1) {
			printf_s("the item was not found\n");
			return;
		}
		else {
			printf_s("name: %s\n", products[index].name);
			printf_s("barcode: %s\n", products[index].barcode);
			printf_s("price: %d\n", products[index].price);
			printf_s("discount: %d\n", products[index].discount);
		}
	}

	void add_to_receipt(Product products[], int count, Receipt receipt[], int* receipt_count) {
		char barcode[5];
		int index;
		int quantity;
		int i;
		
		printf_s("enter the product barcode: ");
		scanf_s("%4s", barcode, (unsigned)sizeof(barcode));
		index = find_product(products, count, barcode);
		if (index == -1) {
			printf_s("the item was not found\n");
			return;
		}
		printf_s("enter the quantity: ");
		if (scanf_s("%d", &quantity) != 1 || quantity <= 0) {
			printf_s("incorrect quantity\n");
			return;
		}

		for (i = 0; i < *receipt_count;i++) {
			if (receipt[i].index == index) {
				receipt[i].quantity += quantity;
				printf_s("the quantity of the product has been updated\n");
				return;
			}
		}

		if (*receipt_count >= MAX) {
			printf_s("the check is overdrawn\n");
			return;
		}
		receipt[*receipt_count].index = index;
		receipt[*receipt_count].quantity = quantity;
		(*receipt_count)++;
		printf_s("the item has been added to the cart!\n");
	}

	void print_receipt(Product products[], Receipt receipt[], int receipt_count) {
		int i;
		int total = 0;
		int sum;
		int final_price;

		printf_s("check\n");

		for (i = 0;i < receipt_count;i++) {
			int index = receipt[i].index;
			sum = products[index].price * receipt[i].quantity;
			final_price = sum - sum * products[index].discount / 100;
			printf_s("%s\n", products[index].name);
			printf_s("quantity: %d\n", receipt[i].quantity);
			printf_s("sum: %d\n", final_price);

			total += final_price;
		}
		printf_s("------------------------\n");
		printf_s("total: %d\n", total);
		printf_s("========================\n");

	}

	int main() {
		Product products[MAX] = {
			{ "1234","bread",50,0 },
			{ "2345", "milk", 90,5 },
			{ "3456", "cheese",300,10 },
			{ "4567","apple",120,0 },
			{ "5678","chokolate",100, 15 }
		};
		Receipt receipt[MAX];
		int count = 5;
		int receipt_count = 0;
		int choice;
		int answer;

		do {
			printf_s("\n===== электронная касса =====\n");
			printf_s("1.add a product\n");
			printf_s("2.find the product\n");
			printf_s("3.add an item to the checkout\n");
			printf_s("4.show the receipt\n");
			printf_s("5.print the receipt\n");
			printf_s("0.exit\n");

			printf_s("Choose an action: ");
			scanf_s("%d", &choice);

			if (choice == 1) {
				add_product(products, &count);
			}
			else if (choice == 2) {
				show_product(products, count);
			}
			else if (choice == 3) {
				add_to_receipt(products, count, receipt, &receipt_count);
			}
			else if (choice == 4) {
				print_receipt(products, receipt, receipt_count);
			}
			else if (choice == 5) {
				print_receipt(products, receipt, receipt_count);

				printf_s("start a new check? (1 - yes, 2 - no): ");
				scanf_s("%d", &answer);

				if (answer == 0) {
					choice = 0;
				}
				else if (answer == 1) {
					receipt_count = 0;
					printf_s("A new check has been created\n");
				}
			}
			else if (choice == 0) {
				printf_s("exit\n");
			}
			else {
				printf_s("incorrect menu item!\n");
			}
		} while (choice != 0);
		return 0;
	}













