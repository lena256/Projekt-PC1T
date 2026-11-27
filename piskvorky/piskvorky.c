// piskvorky.cpp : Defines the entry point for the application.

#include <stdio.h>
#include "plocha.h"
#include <stdlib.h>
#include <time.h>
#include <string.h>

int main()
{
	srand((unsigned int)time(NULL)); // generovanie nahodnych cisel podla casu

	int x = 0;
	int y = 0;
	char mena[2][30];
	char plocha[20][20];
	int velkost_pola = 3;
	int dalsia_hra = 1;
	int beh_programu = 1;
	int tahy[2] = { 0, 0 };
	int volba = 0;
	int hladany_pocet = 3;
	int je_singleplayer = 0;
	int aktualny_hrac = 1;
	char aktualny_znak = 'O';

	while (beh_programu == 1)
	{
		// menu
		printf("\nVitajte v hre Piskvorky! \n");
		printf("MENU: \n");
		printf("1. Hra pre dvoch hracov \n");
		printf("2. Hra proti pocitacu (Single-player) \n");
		printf("3. Pokracovat v ulozenej hre \n");
		printf("4. Tabulka s vysledkami \n");
		printf("5. Ukoncit hru \n");

		printf("Zadaj svoj vyber: ");
		if (scanf_s("%d", &volba) != 1)
		{
			printf("Nespravny vstup! Zadaj cislo od 1 do 5. \n");
			while (getchar() != '\n'); // vycistenie bufferu
			continue;
		}

		while (volba < 1 || volba > 5)
		{
			printf("Nespravny vstup! Zadaj cislo od 1 do 5. \n");
			if (scanf_s("%d", &volba) != 1) {
				while (getchar() != '\n');
				volba = 0;
			}
		}

		// hra pre dvoch hracov, proti pocitacu, alebo pokracovanie ulozenej hry
		if (volba == 1 || volba == 2 || volba == 3) {
			int nacitana_hra = 0;
			dalsia_hra = 1;

			if (volba == 3) {
				// Nacita vsetky premenne priamo do premennych na zaciatku main()
				if (nacitaj_hru(plocha, &velkost_pola, &hladany_pocet, &je_singleplayer,
					mena, &aktualny_hrac, &aktualny_znak, tahy) == 0) {
					printf("Ziadna ulozena hra nebola najdena!\n");
					continue; // navrat do hlavneho menu
				}
				nacitana_hra = 1;
				printf("Hra bola uspesne nacitana!\n");
			}
			else {
				// ak je volba 2, do premenj sa ulozi 1
				je_singleplayer = (volba == 2); // bez 'int', zapisuje do vonkajsej premennej

				printf("Zadaj meno 1. hraca: ");
				scanf_s("%29s", mena[0], (unsigned)sizeof(mena[0])); //nacita sa maximalne 29 znakov
				while (getchar() != '\n');

				if (je_singleplayer) {
					strcpy_s(mena[1], sizeof(mena[1]), "PC");
				}
				else {
					printf("Zadaj meno 2. hraca: ");
					scanf_s("%29s", mena[1], (unsigned)sizeof(mena[1]));
					while (getchar() != '\n');
				}
			}

			while (dalsia_hra == 1)
			{
				int bol_vitaz = 0;
				int hra_ulozena = 0;

				// Pri novej hre nastavime zaciatocne hodnoty; pri nacitanej ich uz mame zo suboru
				if (nacitana_hra == 0) {
					aktualny_hrac = (rand() % 2) + 1; // bez 'int'
					aktualny_znak = 'O';              // bez 'char'
					tahy[0] = 0;
					tahy[1] = 0;

					printf("Zadaj velkost hracieho pola: ");
					if (scanf_s("%d", &velkost_pola) != 1)
					{
						printf("Nespravny vstup! Zadaj cislo od 3 do 20. \n");
						while (getchar() != '\n');
						continue;
					}

					while (velkost_pola < 3 || velkost_pola > 20)
					{
						printf("Zla velkost! Zadaj cislo od 3 do 20: ");
						scanf_s("%d", &velkost_pola);
					}

					printf("Zadaj potrebny pocet spojenych znakov na vyhru (3-5): ");
					if (scanf_s("%d", &hladany_pocet) != 1)
					{
						printf("Nespravny vstup! Zadaj cislo od 3 do 5. \n");
						while (getchar() != '\n');
						continue;
					}

					while (hladany_pocet < 3 || hladany_pocet > 5 || hladany_pocet > velkost_pola)
					{
						int max_znakov = (velkost_pola < 5) ? velkost_pola : 5;
						printf("Zla hodnota! Zadaj cislo od 3 do %d: ", max_znakov);
						scanf_s("%d", &hladany_pocet);
					}

					vypln_plochu(plocha, velkost_pola);
				}

				vykresli(plocha, velkost_pola);
				nacitana_hra = 0; // ak po dohrati zvolia dalsie kolo, spusti sa uz ako nova hra

				// striedanie tahov hracov, kym to neskonci vyhrou/remizou/ulozenim
				while (1)
				{
					printf("Na rade je hrac: %s (%c)\n", mena[aktualny_hrac - 1], aktualny_znak);

					if (je_singleplayer && aktualny_hrac == 2)
					{
						char znak_hraca = (aktualny_znak == 'O') ? 'X' : 'O';
						tah_pocitaca(plocha, velkost_pola, aktualny_znak, znak_hraca, hladany_pocet, &x, &y);
						printf("Pocitac zvolil suradnice: %d %d\n", x, y);
					}
					else
					{
						printf("Zadaj suradnice (riadok stlpec) alebo 0 0 pre ulozenie hry: ");
						if (scanf_s("%d %d", &x, &y) != 2)
						{
							printf("Nespravny vstup! Zadaj cisla od 1 do %d. \n", velkost_pola);
							while (getchar() != '\n');
							continue;
						}

						// Ulozenie aktualneho stavu hry a navrat do menu
						if (x == 0 && y == 0)
						{
							if (uloz_hru(plocha, velkost_pola, hladany_pocet, je_singleplayer,
								mena, aktualny_hrac, aktualny_znak, tahy) == 1) {
								printf("Hra bola uspesne ulozena!\n");
							}
							else {
								printf("Chyba pri ukladani hry!\n");
							}
							hra_ulozena = 1;
							break;
						}
					}

					if (overenie_suradnic(plocha, x, y, velkost_pola) == 0)
					{
						continue;
					}

					tahy[aktualny_hrac - 1]++;
					plocha[x - 1][y - 1] = aktualny_znak;
					vykresli(plocha, velkost_pola);

					if (spocitaj_znaky(plocha, velkost_pola, aktualny_znak, hladany_pocet) == 1)
					{
						printf("Vyhral hrac %s ", mena[aktualny_hrac - 1]);
						printf("v %d tahoch. \n", tahy[aktualny_hrac - 1]);
						bol_vitaz = 1;
						remove("ulozena_hra.txt"); // dohratu hru vymazeme
						break;
					}

					if (velkost_pola * velkost_pola <= tahy[0] + tahy[1])
					{
						printf("Remiza! Hracia plocha je uz plna\n");
						remove("ulozena_hra.txt");
						break;
					}

					aktualny_hrac = (aktualny_hrac == 1) ? 2 : 1;
					aktualny_znak = (aktualny_znak == 'O') ? 'X' : 'O';
				}

				// Ak hrac hru len ulozil, preskocime zapis do tabulky aj otazku na dalsie kolo
				if (hra_ulozena == 1) {
					break;
				}

				// do tabulky zapisujeme len ludskych hracov
				if (bol_vitaz == 1 && !(je_singleplayer && aktualny_hrac == 2)) {
					zapis_vysledky(mena[aktualny_hrac - 1]);
				}

				// po skonceni hry sa pytame ci chcu hrat dalsie kolo
				while (1)
				{
					printf("Chcete hrat dalsiu hru? (1-ano, 2-nie): ");
					if (scanf_s("%d", &dalsia_hra) != 1)
					{
						printf("Nespravny vstup! Zadaj 1 alebo 2.\n");
						while (getchar() != '\n');
						continue;
					}

					if (dalsia_hra == 1 || dalsia_hra == 2)
					{
						break;
					}

					printf("Nespravny vstup! Zadaj 1 alebo 2.\n");
				}
			}
		}

		// leaderboard (Top 10 zoradenych hracov)
		if (volba == 4)
		{
			int stav_tabulky = 0;
			while (stav_tabulky == 0) {
				zobraz_tabulku();

				printf("Pre zobrazenie menu stlac lubovolne cislo: ");
				if (scanf_s("%d", &stav_tabulky) != 1)
				{
					printf("Nespravny vstup! Zadaj cislo.\n");
					while (getchar() != '\n');
					continue;
				}
			}
		}

		// koniec programu
		if (volba == 5)
		{
			printf("Hra skoncila. \n");
			beh_programu = 0;
			return 0;
		}
	}
}