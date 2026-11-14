#include "plocha.h"
#include <stdio.h>

void vykresli(char plocha[20][20], int velkost_pola)
{
	int i, j, k;
	printf("  ");
	
	//vypise cisla stlpcov; %2d zarovna cisla na dva znaky aby dvojcif. c. nepokazili mriezku
	for (k = 0; k < velkost_pola; k++)
	{
		printf(" %2d", k+1);
	}
	printf("\n");
	
	//vypis cisel riadkov a vypis '.', 'O' alebo 'X' na danej pozicii 
	for (i = 0; i < velkost_pola; i++)
	{
		printf("%2d", i+1);
		for (j = 0; j < velkost_pola; j++)
		{
			printf("  %c", plocha[i][j]);
		}
		printf("\n");
	}
	printf("\n");
}

int overenie_suradnic(char plocha[20][20], int x, int y, int velkost_pola)
{
	if (x < 1 || x > velkost_pola || y < 1 || y > velkost_pola)
	{
		printf("Zadane suradnice su mimo hracieho pola!\n");
		return 0;
	}
	if (plocha[x-1][y-1] != '.')
	{
		printf("Toto policko je uz obsadene!\n");
		return 0;
	}
	return 1;
}

// vypln plochy pre novu hru 
void vypln_plochu(char plocha[20][20], int velkost_pola)
{
	int i, j;
	for (i = 0; i < velkost_pola; i++)
	{
		for (j = 0; j < velkost_pola; j++)
		{
			plocha[i][j] = '.';
		}
	}
}