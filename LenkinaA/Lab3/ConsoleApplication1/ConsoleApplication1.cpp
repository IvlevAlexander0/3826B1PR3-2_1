#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include<time.h>

int size = 3;
float func(int*);
int main(){
	int x[3] = { 7,1,5 };
	float y = func(x);
	printf("%f", y);
	return 0;
}
float func(int* a) {
	float res = 0.0;
	return res;
}