#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Product {
    char brcd[5];
    char name[101];
    int price;
    int dscnt;
};
void main() {
    struct Product prdct[100] = {
        { "1234", "milk", 100, 10 },
        { "2345", "bread", 50, 5 },
        { "3456", "cheese", 400, 15 },
        { "4567", "apples", 150, 20 },
        { "5678", "chocolate", 120, 10 }
    };
    int prdctCnt = 5;
    int indexCheck[100];
    int count[100];
    int countInCheck = 0;
    int choise;
    char brcdIn[5];
    do {
        printf("\n       cash        \n");
        printf("1. add\n");
        printf("2. find\n");
        printf("3. add\n");
        printf("4. show\n");
        printf("5. finish\n");
        printf("0. exit\n");
        printf("your choice: ");
        scanf("%d", &choise);
        switch (choise) {
        case 1:
            printf("write barcode: ");
            scanf("%4s", prdct[prdctCnt].brcd);
            printf("write product name: ");
            scanf(" %100[^\n]", prdct[prdctCnt].name);
            printf("write price: ");
            scanf("%d", &prdct[prdctCnt].price);
            printf("write discount: ");
            scanf("%d", &prdct[prdctCnt].dscnt);
            prdctCnt++;
            printf("added!\n");
            break;
        case 2:
            printf("write barcode: ");
            scanf("%4s", brcdIn);
            for (int i = 0; i < prdctCnt; i++) {
                if (strcmp(prdct[i].brcd, brcdIn) == 0) {
                    printf("name: %s\n", prdct[i].name);
                    printf("price: %d\n", prdct[i].price);
                    printf("discount: %d%%\n", prdct[i].dscnt);
                }
            }
            break;
        case 3:
            printf("write barcode: ");
            scanf("%4s", brcdIn);
            for (int i = 0; i < prdctCnt; i++) {
                if (strcmp(prdct[i].brcd, brcdIn) == 0) {
                    int fnd = 0;
                    for (int j = 0; j < countInCheck; j++) {
                        if (indexCheck[j] == i) {
                            count[j]++;
                            fnd = 1;
                        }
                    }
                    if (fnd == 0) {
                        indexCheck[countInCheck] = i;
                        count[countInCheck] = 1;
                        countInCheck++;
                    }
                    printf("added\n");
                }
            }
            break;
        case 4: {
            int ttlAmnt = 0;
            int ttlDscnt = 0;
            printf("\n       check       n");
            for (int i = 0; i < countInCheck; i++) {
                int indx = indexCheck[i];
                int sbttl = prdct[indx].price * count[i];
                int dscntdTtl =
                    sbttl * (100 - prdct[indx].dscnt) / 100;
                printf("\nname: %s\n", prdct[indx].name);
                printf("price: %d\n", prdct[indx].price);
                printf("quantity: %d\n", count[i]);
                printf("discount: %d%%\n", prdct[indx].dscnt);
                printf("price with discount: %d\n", dscntdTtl);
                ttlAmnt += sbttl;
                ttlDscnt += sbttl - dscntdTtl;
            }
            printf("total price: %d\n", ttlAmnt);
            printf("total discount: %d\n", ttlDscnt);
            printf("amount to pay: %d\n",
                ttlAmnt - ttlDscnt);
            break;
        }
        case 5:
            if (countInCheck == 0) {
                printf("empty!\n");
            }
            else {
                printf("completed!\n");
                countInCheck = 0;
                int ans = 0;
                printf("1. start new check\n");
                printf("0. exit\n");
                scanf("%d", &ans);
                if (ans == 0) {
                    choise = 0;
                }
            }
            break;
        case 0:
            printf("closed.\n");
            break;
        default:
            printf("invalid\n");
        }
    } while (choise != 0);
}
