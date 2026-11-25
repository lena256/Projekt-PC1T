#pragma once 

typedef struct {
	char meno[30];
	int vyhry;
} Hrac;

void vykresli(char plocha[20][20], int velkost_pola);

void vypln_plochu(char plocha[20][20], int velkost_pola);

int overenie_suradnic(char plocha[20][20], int x, int y, int velkost_pola);

int spocitaj_znaky(char plocha[20][20], int velkost_pola, char aktualny_znak, int hladany_pocet);

void zapis_vysledky(char meno[30]);	

void tah_pocitaca(char plocha[20][20], int velkost_pola, char znak_pc, char znak_hraca, int hladany_pocet, int* x, int* y);

void zobraz_tabulku(void);

int uloz_hru(char plocha[20][20], int velkost_pola, int hladany_pocet, int je_singleplayer, char mena[2][30], int aktualny_hrac, char aktualny_znak, int tahy[2]);

int nacitaj_hru(char plocha[20][20], int* velkost_pola, int* hladany_pocet, int* je_singleplayer, char mena[2][30], int* aktualny_hrac, char* aktualny_znak, int tahy[2]);