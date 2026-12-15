#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int Md1()
{
	int bu;
	int n = (rand() % 1000) + 1;
	int guess =0;
	int c = 1;
	printf("Programm generated random number in 1-1000 window, enter your guess:\n");
	while (guess != n)
	{
		if (scanf_s("%d", &guess) != 1 || (bu = getchar()) != '\n')
		{
			printf("Wrong input try again\n");
			while ((bu = getchar()) != '\n' && bu != EOF);
			guess = 0;
		}
		else if (guess > 1000)
		{
			printf("Generated number is smaller than 1001\n");
		}
		else if (guess < 1)
		{
			printf("Generated number is bigger than 0\n");
		}
		else if (guess > n)
		{
			printf("Generated number is smaller than this\n");

			c = c + 1;
		}
		else if (guess < n)
		{
			printf("Generated number is bigger than this\n");
			c = c + 1;
		}

	}
	printf("You guessed the number!\nAmount of guesses = %d", c);
}
int Md2()
{
	int bu;
	int ver = 1000, niz = 1;
	char guess =0;
	int c = 1, n = 1 + rand() % 1000;
	printf("Pick your number in 1-1000 window, programm will try to guess it\nType '<' if your number is is smaller\nType '>' if your number is is bigger\nType '=' if programm guessed right\nGuessing number:\n");
	printf("You picked number: %d?\n", n);
	while (guess != '=')
	{
		if (scanf_s(" %c", &guess, 1) != 1 || (bu = getchar()) != '\n')
		{
			printf("You typed something wrong, try again\n");
			while ((bu = getchar()) != '\n' && bu != EOF);
			guess = 0;
		}
		if (guess == '>')
		{
			niz = n + 1;
			if (ver > 1000 || niz < 1 || ver - niz < 0)
			{
				printf("You picked number not from the window or not natural number");
				return 0;
			}
			n = niz + rand() % (ver + 1 - niz);
			printf("You picked number: %d?\n", n);
		}
		else if (guess == '<')
		{
			ver = n - 1;
			if (ver > 1000 || niz < 1 || ver - niz < 0)
			{
				printf("You picked number not from the window or not natural number");
				return 0;
			}
			n = niz + rand() % (ver + 1 - niz);
			printf("You picked number: %d?\n", n);

		}
		else
		{
			printf("You typed something wrong, try again\n");
			while ((bu = getchar()) != '\n' && bu != EOF);
		}
		if (getchar() != '\n')
		{
			guess = 0; 
		}
		c = c + 1;
	}
	printf("I guessed the number!\nAmount of guesses = %d", c);

}
int main()
{
	int bu;
	srand((unsigned int)time(NULL));
	printf("Choose the mode (enter numbers 1 or 2):\n1 - You guess the number\n2 - Progqramm guesses your number\n");
	int choice;
	while (1==1)
	{
		if (scanf_s("%d", &choice) !=1 || (bu = getchar()) != '\n')
		{
			printf("Wrong input try again\n");
			while ((bu = getchar()) != '\n' && bu != EOF);
			choice = 0;
		}
		else
		{
			if (choice == 1)
			{
				Md1();
				break;
			}
			else if (choice == 2)
			{
				Md2();
				break;
			}
			else
			{
				printf("Invalid mode, choose again\n");
			}
		}
	}
	return 0;
}