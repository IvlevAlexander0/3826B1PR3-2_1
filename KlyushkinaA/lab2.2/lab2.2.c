#include <stdio.h>
int main() {
	int c;
	int f = 0,w = 0, n = 0, v = 1;
	while ((c = getchar()) != '\n' && c !=EOF) {
		if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {
			if (f == 0) {
				v = 1;
				f = 1;
			}
			else if (f == 2) {
				v = 0;
			}
		}
		else if (c >= '0' && c <= '9') {
			if (f == 0) {
				v = 1;
				f = 2;
			}
			else if (f == 1) {
				v = 0;
			}
		}
		else if (c == ' ' || c == '\t') {
			if (f == 1 && v == 1) {
				w++;
			}
			else if (f == 2 && v == 1) {
				n++;
			}
			f = 0;
			v = 1;
		}
		else {
			if (f != 0) {
				v = 0;
			}
		}
	}
	if (f == 1 && v == 1) {
		w++;
	}
	else if (f == 2 && v == 1) {
		n++;
	}
	printf("words: %d\nnumbers: %d\n", w, n);
	return 0;
}