
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

int isValidSquare(char square[])
{
    if (strlen(square) != 2)
        return 0;

    square[0] = (char)toupper((unsigned char)square[0]);

    if (square[0] < 'A' || square[0] > 'H' ||
        square[1] < '1' || square[1] > '8')
        return 0;

    return 1;
}

int canMove(int piece, int dx, int dy)
{
    switch (piece)
    {
    case 1: // King
        return dx <= 1 && dy <= 1;

    case 2: // Queen
        return dx == 0 || dy == 0 || dx == dy;

    case 3: // Rook
        return dx == 0 || dy == 0;

    case 4: // Bishop
        return dx == dy;

    case 5: // Knight
        return (dx == 1 && dy == 2) ||
            (dx == 2 && dy == 1);
    }

    return 0;
}

int main()
{
    char first[100], second[100];
    int piece;
    int x1, y1, x2, y2;
    int dx, dy;

    const char* names[] = {
        "",
        "King",
        "Queen",
        "Rook",
        "Bishop",
        "Knight"
    };

    printf("Enter the first square (e.g. A1): ");
    scanf("%99s", first);

    while (!isValidSquare(first))
    {
        printf("Invalid square! Enter a square from A1 to H8: ");
        scanf("%99s", first);
    }

    printf("Enter the second square (e.g. C2): ");
    scanf("%99s", second);

    while (!isValidSquare(second) ||
        strcmp(first, second) == 0)
    {
        printf("Invalid square or same square! Try again: ");
        scanf("%99s", second);
    }

    x1 = first[0] - 'A' + 1;
    y1 = first[1] - '0';

    x2 = second[0] - 'A' + 1;
    y2 = second[1] - '0';

    dx = abs(x2 - x1);
    dy = abs(y2 - y1);

    printf("\nChoose a chess piece:\n");
    printf("1. King\n");
    printf("2. Queen\n");
    printf("3. Rook\n");
    printf("4. Bishop\n");
    printf("5. Knight\n");

    printf("Your choice: ");

    while (scanf("%d", &piece) != 1 ||
        piece < 1 || piece > 5)
    {
        int ch;

        while ((ch = getchar()) != '\n' && ch != EOF);

        printf("Invalid choice! Enter a number from 1 to 5: ");
    }

    printf("\nFrom %s to %s:\n", first, second);

    if (canMove(piece, dx, dy))
    {
        printf("%s can move in one move.\n", names[piece]);
    }
    else
    {
        printf("%s cannot move in one move.\n", names[piece]);

        printf("\nOther pieces that can move:\n");

        int found = 0;

        for (int i = 1; i <= 5; i++)
        {
            if (i != piece && canMove(i, dx, dy))
            {
                printf("- %s\n", names[i]);
                found = 1;
            }
        }

        if (!found)
        {
            printf("No other pieces can make this move.\n");
        }
    }

    return 0;
}
