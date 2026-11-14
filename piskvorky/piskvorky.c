// piskvorky.cpp : Defines the entry point for the application.

#include "piskvorky.h"
#include <stdio.h>
#include "plocha.h"
#include <stdlib.h>
#include <time.h>


int main()
{
	srand((unsigned int)time(NULL)); // generovanie nahodnych cisel podla casu, bez toho by rand() daval vzdy rovnake poradie`
	
	int x = 0;
	int y = 0;
	char mena[2][30];
	char plocha[20][20];
	int velkost_pola;
	int dalsia_hra = 1;
	int tahy[2];
	
	printf("Zadaj meno 1. hraca: ");
	scanf_s("%s", mena[0], 30);
	printf("Zadaj meno 2. hraca: ");
	scanf_s("%s", mena[1], 30);
	
	while (dalsia_hra == 1)
	{
		int aktualny_hrac = (rand() % 2) + 1; // nahodne zvolenie zacinajuceho hraca
		char aktualny_znak = 'O';
		tahy[0] = 0;
		tahy[1] = 0;

		printf("Zadaj velkost hracieho pola: ");
		scanf_s("%d", &velkost_pola);

		// overenie velkosti pola
		while (velkost_pola < 3 || velkost_pola > 20)
		{
			printf("Zla velkost! Zadaj cislo od 3 do 20: ");
			scanf_s("%d", &velkost_pola);
		}

		// prve vykreslenie prazdnej plochy
		vypln_plochu(plocha, velkost_pola);
		vykresli(plocha, velkost_pola);

		// striedanie tahov hracov, kym to neskonci vyhrou/remizou
		while (1)
		{
			printf("Na rade je hrac: %s \n", mena[aktualny_hrac - 1]);
			printf("Zadaj suradnice oddelene medzerou (riadok stlpec): ");
			scanf_s("%d %d", &x, &y);
			
			// ak su suradnice mimo pola alebo uz je suradnica zabrana, program preskoci na zaciatok cyklu 
			if (overenie_suradnic(plocha, x, y, velkost_pola) == 0)
			{
				continue;
			}

			tahy[aktualny_hrac - 1]++;
			plocha[x - 1][y - 1] = aktualny_znak; // zapis znaku do pola
			vykresli(plocha, velkost_pola); // vyskreslenie pola s novym znakom

			// ak je hracia plocha plna a nikto nevyhral
			if (velkost_pola * velkost_pola <= tahy[0] + tahy[1])
			{
				printf("Remiza! Hracia plocha je uz plna\n");
				break; // koniec cyklu while (1)
			}

			aktualny_hrac = (aktualny_hrac == 1) ? 2 : 1;
			aktualny_znak = (aktualny_znak == 'O') ? 'X' : 'O';

		}
		// po skonceni hry sa pytame ci chcu hrat dalsie kolo 
		printf("Chcete hrat dalsiu hru? (1-ano, 2-nie): ");
		scanf_s("%d", &dalsia_hra); // ak dalsia hra == 1 while pokracuje
	}
	printf("Hra skoncila. \n");
	return 0;
	
}
