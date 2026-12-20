#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

int main() {
	double h, d, w;
	double dsp = 0.7;
	double dvp = 0.85;
	double wood = 0.6;

	printf("enter h (180-220), d (50-90), w (80-120):\n");
	scanf("%lf %lf %lf", &h, &d, &w);

	if (h < 180 || h> 220 || d < 50 || d>90 || w < 80 || w>120) {
		printf("error");
		return 1;
	}

	double v_back = h * w * 0.5;
	double v_sides = h * d * 1.5 * 2;
	double v_covers = w * d * 1.5 * 2;
	double v_doors = h * w * 1.0;

	int shelves = (int)(h / 40.0);
	double v_shelves = shelves * w * d * 0.5;

	double massa_dsp = (v_sides + v_covers + v_shelves) * dsp;
	double massa_dvp = v_back * dvp;
	double massa_wood = v_doors * wood;
	double total_kg = (massa_dsp + massa_dvp + massa_wood) / 1000.0;

	printf("shelves: %d\n", shelves);
	printf("massa: %.2lf kg\n", total_kg);
	return 0;
}
