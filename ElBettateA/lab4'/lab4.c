
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

/* Product information */
struct product
{
    char barcode[5];
    char name[101];
    int price;
    int discount;
};

/* Receipt information */
struct receipt_item
{
    int product_index;
    int quantity;
};

struct product products[100];
struct receipt_item receipt[100];

int product_count = 0;
int receipt_count = 0;

/* Read a line from the user */
void read_line(const char prompt[], char text[], int size)
{
    printf("%s", prompt);

    if (fgets(text, size, stdin) == NULL)
    {
        exit(0);
    }

    size_t length = strlen(text);

    if (length > 0 && text[length - 1] == '\n')
    {
        text[length - 1] = '\0';
    }
    else
    {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
    }
}

/* Read and validate an integer */
int read_int(const char prompt[], int min, int max)
{
    char input[256];
    char* end;
    long value;

    while (1)
    {
        read_line(prompt, input, sizeof(input));

        errno = 0;
        value = strtol(input, &end, 10);

        while (isspace((unsigned char)*end))
        {
            end++;
        }

        if (input[0] != '\0' &&
            *end == '\0' &&
            errno != ERANGE &&
            value >= min &&
            value <= max)
        {
            return (int)value;
        }

        printf("Invalid input! Try again.\n");
    }
}

/* Initialize the first five products */
void initialize_products()
{
    strcpy(products[0].barcode, "1001");
    strcpy(products[0].name, "Milk");
    products[0].price = 100;
    products[0].discount = 10;

    strcpy(products[1].barcode, "1002");
    strcpy(products[1].name, "Bread");
    products[1].price = 50;
    products[1].discount = 5;

    strcpy(products[2].barcode, "1003");
    strcpy(products[2].name, "Water");
    products[2].price = 30;
    products[2].discount = 1;

    strcpy(products[3].barcode, "1004");
    strcpy(products[3].name, "Cheese");
    products[3].price = 200;
    products[3].discount = 15;

    strcpy(products[4].barcode, "1005");
    strcpy(products[4].name, "Juice");
    products[4].price = 80;
    products[4].discount = 20;

    product_count = 5;
}

/* Find a product by barcode */
int find_product(const char barcode[])
{
    for (int i = 0; i < product_count; i++)
    {
        if (strcmp(products[i].barcode, barcode) == 0)
        {
            return i;
        }
    }

    return -1;
}

/* Read and validate a barcode */
void read_barcode(char barcode[])
{
    while (1)
    {
        read_line("Enter barcode (4 digits): ", barcode, 256);

        if (strlen(barcode) != 4)
        {
            printf("Barcode must contain exactly 4 digits.\n");
            continue;
        }

        int valid = 1;

        for (int i = 0; i < 4; i++)
        {
            if (!isdigit((unsigned char)barcode[i]))
            {
                valid = 0;
                break;
            }
        }

        if (valid)
        {
            return;
        }

        printf("Barcode must contain digits only.\n");
    }
}

/* Display product information */
void display_product(int index)
{
    printf("\n------ PRODUCT INFORMATION ------\n");
    printf("Barcode: %s\n", products[index].barcode);
    printf("Name: %s\n", products[index].name);
    printf("Price: %d RUB\n", products[index].price);
    printf("Discount: %d%%\n", products[index].discount);
    printf("--------------------------------\n");
}

/* Add a new product */
void add_product()
{
    if (product_count >= 100)
    {
        printf("Product storage is full!\n");
        return;
    }

    struct product new_product;

    printf("\n------ ADD NEW PRODUCT ------\n");

    while (1)
    {
        read_barcode(new_product.barcode);

        if (find_product(new_product.barcode) == -1)
        {
            break;
        }

        printf("This barcode already exists!\n");
    }

    while (1)
    {
        read_line("Enter product name: ",
            new_product.name, sizeof(new_product.name));

        if (strlen(new_product.name) > 0)
        {
            break;
        }

        printf("Name cannot be empty!\n");
    }

    new_product.price = read_int(
        "Enter price (RUB): ", 1, INT_MAX);

    new_product.discount = read_int(
        "Enter discount (1-50): ", 1, 50);

    products[product_count] = new_product;
    product_count++;

    printf("\nProduct added successfully!\n");
}

/* Scan a product and display its information */
void scan_and_display()
{
    char barcode[256];

    printf("\n------ SCAN PRODUCT ------\n");

    read_barcode(barcode);

    int index = find_product(barcode);

    if (index == -1)
    {
        printf("Product not found!\n");
        return;
    }

    display_product(index);
}

/* Scan a product and add it to the receipt */
void scan_and_add_to_receipt()
{
    char barcode[256];

    printf("\n------ SCAN PRODUCT FOR RECEIPT ------\n");

    read_barcode(barcode);

    int index = find_product(barcode);

    if (index == -1)
    {
        printf("Product not found!\n");
        return;
    }

    for (int i = 0; i < receipt_count; i++)
    {
        if (receipt[i].product_index == index)
        {
            receipt[i].quantity++;

            printf("Product scanned successfully!\n");
            printf("Quantity: %d\n", receipt[i].quantity);
            return;
        }
    }

    if (receipt_count >= 100)
    {
        printf("Receipt is full!\n");
        return;
    }

    receipt[receipt_count].product_index = index;
    receipt[receipt_count].quantity = 1;

    receipt_count++;

    printf("Product added to receipt successfully!\n");
}

/* Display the receipt */
void display_receipt()
{
    if (receipt_count == 0)
    {
        printf("\nReceipt is empty!\n");
        return;
    }

    double total_before_discount = 0;
    double total_discount = 0;
    double final_total = 0;

    printf("\n================ RECEIPT ================\n");

    printf("%-15s %-8s %-8s %-10s %-12s\n",
        "Name", "Price", "Quantity", "Discount", "Total");

    for (int i = 0; i < receipt_count; i++)
    {
        int index = receipt[i].product_index;

        double subtotal =
            (double)products[index].price * receipt[i].quantity;

        double discount =
            subtotal * products[index].discount / 100.0;

        double final_price = subtotal - discount;

        total_before_discount += subtotal;
        total_discount += discount;
        final_total += final_price;

        printf("%-15s %-8d %-8d %-9d%% %.2f RUB\n",
            products[index].name,
            products[index].price,
            receipt[i].quantity,
            products[index].discount,
            final_price);
    }

    printf("-----------------------------------------\n");
    printf("Total before discount: %.2f RUB\n",
        total_before_discount);

    printf("Total discount: %.2f RUB\n", total_discount);

    printf("Final amount to pay: %.2f RUB\n", final_total);

    printf("=========================================\n");
}

/* Finalize receipt and choose next action */
void finalize_receipt()
{
    if (receipt_count == 0)
    {
        printf("\nCannot finalize an empty receipt!\n");
        return;
    }

    printf("\n------ FINAL RECEIPT ------\n");

    display_receipt();

    printf("\n1. Start a new receipt\n");
    printf("2. Exit program\n");

    int choice = read_int("Your choice: ", 1, 2);

    if (choice == 1)
    {
        receipt_count = 0;
        printf("\nNew receipt started successfully!\n");
    }
    else
    {
        printf("\nThank you! Goodbye.\n");
        exit(0);
    }
}

/* Main menu */
void display_menu()
{
    printf("\n========== ELECTRONIC CASH REGISTER ==========\n");
    printf("1. Add a new product\n");
    printf("2. Scan product and display information\n");
    printf("3. Scan product and add to receipt\n");
    printf("4. Display current receipt\n");
    printf("5. Finalize receipt\n");
    printf("0. Exit program\n");
    printf("==============================================\n");
}

int main()
{
    initialize_products();

    int choice;

    while (1)
    {
        display_menu();

        choice = read_int("Choose an operation: ", 0, 5);

        switch (choice)
        {
        case 1:
            add_product();
            break;

        case 2:
            scan_and_display();
            break;

        case 3:
            scan_and_add_to_receipt();
            break;

        case 4:
            display_receipt();
            break;

        case 5:
            finalize_receipt();
            break;

        case 0:
            printf("\nGoodbye!\n");
            return 0;
        }
    }

    return 0;
}
