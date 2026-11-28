#include "plocha.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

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

int spocitaj_znaky(char plocha[20][20], int velkost_pola, char aktualny_znak, int hladany_pocet)
{
	int dr[4] = { 0, 1, 1, 1 }; // smery pre kontrolu vyhry: horizontalne, vertikalne, diagonalne
	int dc[4] = { 1, 0, 1, -1 }; 

	for (int r=0; r<velkost_pola; r++)
	{
		for (int c=0; c<velkost_pola; c++)
		{
			if (plocha[r][c] == aktualny_znak)
			{
				// Kontrola vyhry v kazdom smere
				for (int s=0; s<4; s++)
				{
					int pocet = 1;
					int nr = r + dr[s]; //vypocitanie suradnic susedneho policka
					int nc = c + dc[s];
					while (nr >= 0 && nr < velkost_pola && nc >= 0 && nc < velkost_pola && plocha[nr][nc] == aktualny_znak)
					{
						pocet++;
						nr += dr[s];
						nc += dc[s];
					}
					if (pocet >= hladany_pocet)
					{
						return 1;
					}
				}
			}
		}
	}
	return 0;
}

void zapis_vysledky(char meno[30])
{
	Hrac hraci[100];      // pomocne pole pre nacitanie vsetkych hracov zo suboru
	int pocet_hracov = 0;
	FILE* subor = NULL;

	// nacitanie doterajsich vysledkov zo suboru do pamate 
	if (fopen_s(&subor, "tabulka.txt", "r") == 0 && subor != NULL) {
		while (pocet_hracov < 100 &&
			fscanf_s(subor, "%29s %d", hraci[pocet_hracov].meno, (unsigned)sizeof(hraci[pocet_hracov].meno), &hraci[pocet_hracov].vyhry) == 2) {
			pocet_hracov++;
		}
		fclose(subor);
	}

	// vyhladanie vitaza medzi nacitanymi hracmi a pripocitanie vyhry
	int najdeny = 0;
	for (int i = 0; i < pocet_hracov; i++) {
		if (strcmp(hraci[i].meno, meno) == 0) {
			hraci[i].vyhry++;
			najdeny = 1;
			break;
		}
	}

	// ak vitaz v tabulke este nebol, prida sa na koniec zoznamu s 1 vyhrou
	if (!najdeny && pocet_hracov < 100) {
		strcpy_s(hraci[pocet_hracov].meno, sizeof(hraci[pocet_hracov].meno), meno);
		hraci[pocet_hracov].vyhry = 1;
		pocet_hracov++;
	}

	// prepisanie suboru aktualizovanym zoznamom hracov
	if (fopen_s(&subor, "tabulka.txt", "w") == 0 && subor != NULL) {
		for (int i = 0; i < pocet_hracov; i++) {
			fprintf(subor, "%s %d\n", hraci[i].meno, hraci[i].vyhry);
		}
		fclose(subor);
	}
}

void tah_pocitaca(char plocha[20][20], int velkost_pola, char znak_pc, char znak_hraca, int hladany_pocet, int* x, int* y) //x,y zapisujeme priamo do main
{
	// Skusi ci moze PC hned vyhrat
	for (int r = 0; r < velkost_pola; r++)
	{
		for (int c = 0; c < velkost_pola; c++)
		{
			if (plocha[r][c] == '.')
			{
				plocha[r][c] = znak_pc;
				if (spocitaj_znaky(plocha, velkost_pola, znak_pc, hladany_pocet) == 1)
				{
					plocha[r][c] = '.'; // skutocny zapis je az v main
					*x = r + 1;
					*y = c + 1;
					return;
				}
				plocha[r][c] = '.';
			}
		}
	}

	// Skusi ci by v dalsom tahu vyhral hrac a zablokuje ho
	for (int r = 0; r < velkost_pola; r++)
	{
		for (int c = 0; c < velkost_pola; c++)
		{
			if (plocha[r][c] == '.')
			{
				plocha[r][c] = znak_hraca;
				if (spocitaj_znaky(plocha, velkost_pola, znak_hraca, hladany_pocet) == 1)
				{
					plocha[r][c] = '.';
					*x = r + 1;
					*y = c + 1;
					return;
				}
				plocha[r][c] = '.';
			}
		}
	}

	// Ak je stred plochy volny obsadi ho
	int stred = velkost_pola / 2;
	if (plocha[stred][stred] == '.')
	{
		*x = stred + 1;
		*y = stred + 1;
		return;
	}

	// Vyberie nahodne volne policko, kym nenajde volne
	int r, c;
	do
	{
		r = rand() % velkost_pola;
		c = rand() % velkost_pola;
	} while (plocha[r][c] != '.');

	*x = r + 1;
	*y = c + 1;
}

//rebricek top 10
void zobraz_tabulku(void)
{
	Hrac hraci[100];
	int pocet_hracov = 0;
	FILE* subor = NULL;

	if (fopen_s(&subor, "tabulka.txt", "r") != 0 || subor == NULL) {
		printf("\nTabulka s vysledkami je zatial prazdna.\n");
		return;
	}

	while (pocet_hracov < 100 &&
		fscanf_s(subor, "%29s %d", hraci[pocet_hracov].meno, (unsigned)sizeof(hraci[pocet_hracov].meno), &hraci[pocet_hracov].vyhry) == 2) {
		pocet_hracov++;
	}
	fclose(subor);

	// Zoradenie hracov od najvyssieho poctu vyhier po najnizsi (Bubble Sort)
	for (int i = 0; i < pocet_hracov - 1; i++) {
		for (int j = 0; j < pocet_hracov - i - 1; j++) {
			if (hraci[j].vyhry < hraci[j + 1].vyhry) {
				Hrac docasny = hraci[j];
				hraci[j] = hraci[j + 1];
				hraci[j + 1] = docasny;
			}
		}
	}

	printf("\n--- TOP 10 HRACOV ---\n");
	int limit = (pocet_hracov < 10) ? pocet_hracov : 10;
	for (int i = 0; i < limit; i++) {
		printf("%2d. %-20s %d\n", i + 1, hraci[i].meno, hraci[i].vyhry);
	}
	if (limit == 0) {
		printf("Zatial nie su zaznamenane ziadne vyhry.\n");
	}
	printf("---------------------\n");
}

int uloz_hru(char plocha[20][20], int velkost_pola, int hladany_pocet, int je_singleplayer,
	char mena[2][30], int aktualny_hrac, char aktualny_znak, int tahy[2])
{
	FILE* subor = NULL;
	if (fopen_s(&subor, "ulozena_hra.txt", "w") != 0 || subor == NULL) {
		return 0;
	}

	fprintf(subor, "%d %d %d\n", je_singleplayer, velkost_pola, hladany_pocet);
	fprintf(subor, "%s %s\n", mena[0], mena[1]);
	fprintf(subor, "%d %c\n", aktualny_hrac, aktualny_znak);
	fprintf(subor, "%d %d\n", tahy[0], tahy[1]);

	// ulozenie celej hracej plochy
	for (int r = 0; r < velkost_pola; r++) {
		for (int c = 0; c < velkost_pola; c++) {
			fprintf(subor, "%c", plocha[r][c]);
		}
		fprintf(subor, "\n");
	}

	fclose(subor);
	return 1;
}

int nacitaj_hru(char plocha[20][20], int* velkost_pola, int* hladany_pocet, int* je_singleplayer,
	char mena[2][30], int* aktualny_hrac, char* aktualny_znak, int tahy[2])
{
	FILE* subor = NULL;
	if (fopen_s(&subor, "ulozena_hra.txt", "r") != 0 || subor == NULL) {
		return 0;
	}

	if (fscanf_s(subor, "%d %d %d", je_singleplayer, velkost_pola, hladany_pocet) != 3) {
		fclose(subor);
		return 0;
	}

	// Overenie platnosti nacitanych rozmerov
	if (*velkost_pola < 3 || *velkost_pola > 20 || *hladany_pocet < 3 || *hladany_pocet > *velkost_pola) {
		fclose(subor);
		return 0;
	}

	if (fscanf_s(subor, "%29s %29s",
		mena[0], (unsigned)sizeof(mena[0]),
		mena[1], (unsigned)sizeof(mena[1])) != 2) {
		fclose(subor);
		return 0;
	}

	// Visual Studio fscanf_s vyzaduje velkost bufferu (1) pre %c
	if (fscanf_s(subor, "%d %c", aktualny_hrac, aktualny_znak, 1) != 2) {
		fclose(subor);
		return 0;
	}

	if (fscanf_s(subor, "%d %d", &tahy[0], &tahy[1]) != 2) {
		fclose(subor);
		return 0;
	}

	for (int r = 0; r < *velkost_pola; r++) {
		for (int c = 0; c < *velkost_pola; c++) {
			// Medzera pred %c preskoci znaky noveho riadku ('\n')
			if (fscanf_s(subor, " %c", &plocha[r][c], 1) != 1) {
				fclose(subor);
				return 0;
			}
		}
	}

	fclose(subor);
	return 1;
}
