#define _CRT_SECURE_NO_WARNINGS
#include "stdio.h"
#include "math.h"

int main() {
	int n_count=0, w_count=0;
	char c;
	int n_flag=0, w_flag=0;
	int valid = 0;
	printf("Enter random pure words and pure numbers:");
	while (scanf("%c", &c) == 1 && c != '\n') {
		int let = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
		int dig = (c >= '0' && c <= '9');
		int sep = (c == ' ' || c == '\t');
		if (sep) {
			if (w_flag == 1 && valid == 1) {
				w_count += 1;
			}
			if (n_flag == 1 && valid == 1) {
				n_count += 1;
			}
			w_flag = 0;
			n_flag = 0;
			valid = 0;
		}
		else if (let || dig) {
			// Начало нового токена
			if (w_flag == 0 && n_flag == 0) {
				valid = 1;
				if (let) w_flag = 1;
				else if (dig) n_flag = 1;
			}
			// Токен уже идет: проверяем, не испортился ли он
			else {
				if ((w_flag == 1 && dig) || (n_flag == 1 && let)) {
					valid = 0;
				}
			}

		}
	}
	if (w_flag == 1 && valid == 1) {
		w_count += 1;
	}
	if (n_flag == 1 && valid == 1) {
		n_count += 1;
	}

	printf("Count of words and numbers:%d, %d", w_count, n_count);
	return 0;
}