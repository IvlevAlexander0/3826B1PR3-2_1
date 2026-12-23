#define _CRT_SECURE_NO_WARNINGS
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    int number_length;
    int position;
    int check_position;
    int bulls_count;
    int cows_count;
    int attempts_count = 0;
    char secret_number[6];
    char player_guess[6];

    srand(time(NULL));

    int scan_result;
    do {
        printf("Number length (2-5): ");
        scan_result = scanf("%d", &number_length);

        if (scan_result == EOF) {
            return 1;
        }

        int c;
        while ((c = getchar()) != '\n' && c != EOF);

        if (scan_result != 1 || number_length < 2 || number_length > 5) {
            printf("Need 2-5 nums.\n");
        }
    } while (scan_result != 1 || number_length < 2 || number_length > 5);

    for (position = 0; position < number_length; position++) {
        int randomnum;
        int dupl;
        do {
            randomnum = rand() % 10;
            dupl = 0;
            if (position == 0 && randomnum == 0)
                dupl = 1;
            for (check_position = 0; check_position < position; check_position++)
                if (secret_number[check_position] == '0' + randomnum)
                    dupl = 1;
        } while (dupl);
        secret_number[position] = '0' + randomnum;
    }

    printf("Number created \n");

    while (1) {
        printf("Your turn: ");
        scanf("%5s", player_guess);

        int c;
        while ((c = getchar()) != '\n' && c != EOF);

        int is_valid = 1;
        if (player_guess[0] == '0')
            is_valid = 0;

        for (position = 0; position < number_length; position++) {
            if (player_guess[position] < '0' || player_guess[position] > '9')
                is_valid = 0;
            for (check_position = position + 1; check_position < number_length; check_position++)
                if (player_guess[position] == player_guess[check_position])
                    is_valid = 0;
        }
        if (player_guess[number_length] != '\0')
            is_valid = 0;
        if (!is_valid) {
            printf("Need %d different nums (not starting with 0).\n", number_length);
            continue;
        }

        attempts_count++;
        bulls_count = 0;
        cows_count = 0;
        for (position = 0; position < number_length; position++) {
            if (player_guess[position] == secret_number[position]) {
                bulls_count++;
            }
            else {
                for (check_position = 0; check_position < number_length; check_position++) {
                    if (player_guess[position] == secret_number[check_position]) {
                        cows_count++;
                        break;
                    }
                }
            }
        }

        printf("Bulls: %d, Cows: %d\n", bulls_count, cows_count);

        if (bulls_count == number_length) {
            printf("Num of attempts: %d\n", attempts_count);
            break;
        }
    }
    return 0;
}
