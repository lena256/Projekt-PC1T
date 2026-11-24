// piskvorky.cpp : Defines the entry point for the application.

#include "piskvorky.h"
#include <stdio.h>
#include "plocha.h"
#include <stdlib.h>
#include <time.h>
#include <string.h>


int main()
{
	srand((unsigned int)time(NULL)); // generovanie nahodnych cisel podla casu, bez toho by rand() daval vzdy rovnake poradie`
	
	int x = 0;
	int y = 0;
	char mena[2][30];
	char plocha[20][20];
	int velkost_pola;
	int dalsia_hra = 1;
	int beh_programu = 1;
	int tahy[2];
	int volba;

	while (beh_programu == 1)
	{
		// menu
		printf("\nVitajte v hre Piskvorky! \n");
		printf("MENU: \n");
		printf("1. Hra pre dvoch hracov \n");
		printf("2. Hra proti pocitacu (Single-player) \n");
		printf("3. Tabulka s vysledkami \n");
		printf("4. Ukoncit hru \n");

		printf("Zadaj svoj vyber: ");
		if (scanf_s("%d", &volba) != 1)
		{
			printf("Nespravny vstup! Zadaj cislo 1, 2, 3 alebo 4. \n");
			while (getchar() != '\n'); // vycistenie bufferu
			return 1;
		}

		while (volba < 1 || volba > 4)
		{
			printf("Nespravny vstup! Zadaj cislo 1, 2, 3 alebo 4. \n");
			scanf_s("%d", &volba);
		}

		// leaderboard
		if (volba == 3)
		{
			int stav_tabulky = 0;
			while (stav_tabulky == 0) {
				FILE* subor;
				if (fopen_s(&subor, "tabulka.txt", "r") != 0)
				{
					printf("Subor sa nepodarilo otvorit!\n");
					return 1;
				}
				else {
					char meno[30];
					int vyhry;
					printf("\nTabulka s vysledkami: \n");
					while (fscanf_s(subor, "%s %d", meno, (unsigned)sizeof(meno), &vyhry) == 2)
					{
						printf("%s %d\n", meno, vyhry);
					}
					fclose(subor);
				}
				printf("Pre zobrazenie menu stlac lubovolne cislo. \n");
				if (scanf_s("%d", &stav_tabulky) != 1)
				{
					printf("Nespravny vstup! Zadaj cislo. ");
					while (getchar() != '\n'); // vycistenie bufferu
					continue;
				}
			}
		}

		// hra pre dvoch hracov alebo proti pocitacu
		if (volba == 1 || volba == 2) {
			int je_singleplayer = (volba == 2);
			dalsia_hra = 1;

			printf("Zadaj meno 1. hraca: ");
			scanf_s("%s", mena[0], 30);

			if (je_singleplayer) {
				strcpy_s(mena[1], 30, "PC");
			}
			else {
				printf("Zadaj meno 2. hraca: ");
				scanf_s("%s", mena[1], 30);
			}

			while (dalsia_hra == 1)
			{
				int bol_vitaz = 0;
				int aktualny_hrac = (rand() % 2) + 1; // nahodne zvolenie zacinajuceho hraca
				char aktualny_znak = 'O';
				tahy[0] = 0;
				tahy[1] = 0;

				printf("Zadaj velkost hracieho pola: ");
				if (scanf_s("%d", &velkost_pola) != 1)
				{
					printf("Nespravny vstup! Zadaj cislo od 3 do 20. \n");
					while (getchar() != '\n'); // vycistenie bufferu
					continue;
				}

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
					
					if (je_singleplayer && aktualny_hrac == 2)
					{
						char znak_hraca = (aktualny_znak == 'O') ? 'X' : 'O';
						tah_pocitaca(plocha, velkost_pola, aktualny_znak, znak_hraca, &x, &y);
						printf("Pocitac zvolil suradnice: %d %d\n", x, y);
					}
					else
					{
						printf("Zadaj suradnice oddelene medzerou (riadok stlpec): ");
						if (scanf_s("%d %d", &x, &y) != 2)
						{
							printf("Nespravny vstup! Zadaj cisla od 1 do %d. \n", velkost_pola);
							while (getchar() != '\n'); // vycistenie bufferu
							continue;
						}
					}

					// ak su suradnice mimo pola alebo uz je suradnica zabrana, program preskoci na zaciatok cyklu 
					if (overenie_suradnic(plocha, x, y, velkost_pola) == 0)
					{
						continue;
					}

					tahy[aktualny_hrac - 1]++;
					plocha[x - 1][y - 1] = aktualny_znak; // zapis znaku do pola
					vykresli(plocha, velkost_pola); // vyskreslenie pola s novym znakom

					if (spocitaj_znaky(plocha, velkost_pola, aktualny_znak) == 1)
					{
						printf("Vyhral hrac %s ", mena[aktualny_hrac - 1]);
						printf("v %d tahoch. \n", tahy[aktualny_hrac - 1]);
						bol_vitaz = 1;
						break; // koniec cyklu while (1)
					}
					// ak je hracia plocha plna a nikto nevyhral
					if (velkost_pola * velkost_pola <= tahy[0] + tahy[1])
					{
						printf("Remiza! Hracia plocha je uz plna\n");
						break; // koniec cyklu while (1)
					}

					aktualny_hrac = (aktualny_hrac == 1) ? 2 : 1;
					aktualny_znak = (aktualny_znak == 'O') ? 'X' : 'O';

				}

				// do tabulky zapisujeme len ludskych hracov
				if (bol_vitaz == 1 ) {
					zapis_vysledky(mena[aktualny_hrac - 1]); // zapis vysledkov do suboru
				}

				// po skonceni hry sa pytame ci chcu hrat dalsie kolo
				while (1)
				{
					printf("Chcete hrat dalsiu hru? (1-ano, 2-nie): ");
					if (scanf_s("%d", &dalsia_hra) != 1)
					{
						printf("Nespravny vstup! Zadaj 1 alebo 2.\n");
						while (getchar() != '\n'); // vycistenie bufferu
						continue;
					}

					if (dalsia_hra == 1 || dalsia_hra == 2)
					{
						break;
					}

					printf("Nespravny vstup! Zadaj 1 alebo 2.\n");
				}
				// ak dalsia_hra == 1, hlavny while cyklus pokracuje
			}
		}

		// koniec programu
		if (volba == 4)
		{
			printf("Hra skoncila. \n");
			beh_programu = 0;
			return 0;
		}
	}
}
