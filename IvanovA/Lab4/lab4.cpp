#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <ctype.h>

struct Product {
    char code[5];
    char name[101];
    int price, disc, qty;
};

int workingcode(const char* c) {
    if (strlen(c) != 4) return 0;
    for (int i = 0; i < 4; i++) {
        if (!isdigit((unsigned char)c[i])) return 0;
    }
    return 1;
}

int main() {
    struct Product p[100] = {
        {"1001", "Milk", 90, 10, 0},
        {"1002", "Bread", 50, 5, 0},
        {"1003", "Cheese", 400, 15, 0},
        {"1004", "Chocolate", 120, 20, 0},
        {"1005", "Coffee", 600, 25, 0}
    };

    int n = 5, cmd;
    char c[20];

    while (1) {
        printf("\n1.Add 2.Info 3.In receipt 4.Receipt 5.Fin: ");
        if (scanf("%d", &cmd) != 1) {
            while (getchar() != '\n');
            printf("Invalid input!\n");
            continue;
        }

        if (cmd == 1) {
            if (n >= 100) {
                printf("Database is full!\n");
                continue;
            }

            printf("Code (4 nums): ");
            scanf("%19s", c);
            if (!workingcode(c)) {
                printf("Error: Code must be 4 nums\n");
                continue;
            }

            int exists = 0;
            for (int i = 0; i < n; i++) {
                if (strcmp(p[i].code, c) == 0) exists = 1;
            }
            if (exists) {
                printf("Error: Code already exists\n");
                continue;
            }
            strcpy(p[n].code, c);

            printf("Name: ");
            scanf(" %100[^\n]", p[n].name);

            printf("Price (>0): ");
            if (scanf("%d", &p[n].price) != 1 || p[n].price <= 0) {
                while (getchar() != '\n');
                printf("Error: Invalid price\n");
                continue;
            }

            printf("Discount (1-50): ");
            if (scanf("%d", &p[n].disc) != 1 || p[n].disc < 1 || p[n].disc > 50) {
                while (getchar() != '\n');
                printf("Error: Discount must be 1-50%%\n");
                continue;
            }

            p[n].qty = 0;
            n++;
            printf("Product added\n");
        }
        else if (cmd == 2 || cmd == 3) {
            printf("Code: ");
            scanf("%19s", c);
            if (!workingcode(c)) {
                printf("Invalid format\n");
                continue;
            }

            int idx = -1;
            for (int i = 0; i < n; i++) {
                if (strcmp(p[i].code, c) == 0) idx = i;
            }
            if (idx == -1) printf("Not found\n");
            else if (cmd == 2) printf("%s | %d rubles. | Discount %d%%\n", p[idx].name, p[idx].price, p[idx].disc);
            else {
                p[idx].qty++;
                printf("Added: %s\n", p[idx].name);
            }
        }
        else if (cmd == 4 || cmd == 5) {
            int sum = 0, total = 0;
            printf("\n--- RECEIPT ---\n");
            for (int i = 0; i < n; i++) {
                if (p[i].qty > 0) {
                    int s = p[i].price * p[i].qty;
                    int d = (s * (100 - p[i].disc)) / 100;
                    sum += s;
                    total += d;
                    printf("%s - %d rubles. - %d pcs. - %d%% - %d rubles.\n", p[i].name, p[i].price, p[i].qty, p[i].disc, d);
                }
            }
            if (sum == 0) {
                printf("Receipt is empty\n");
            }
            else {
                printf("Without discount: %d rubles. | Discount: %d rubles. | Fin: %d rubles.\n", sum, sum - total, total);
                if (cmd == 5) {
                    printf("1 - New receipt, 0 - Exit: ");
                    if (scanf("%d", &cmd) != 1) {
                        while (getchar() != '\n');
                        cmd = 0;
                    }
                    if (cmd == 1) {
                        for (int i = 0; i < n; i++) p[i].qty = 0;
                    }
                    else break;
                }
            }
        }
        else {
            printf("Unknown command\n");
        }
    }
    return 0;
}