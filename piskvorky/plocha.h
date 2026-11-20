#pragma once 

void vykresli(char plocha[20][20], int velkost_pola);

void vypln_plochu(char plocha[20][20], int velkost_pola);

int overenie_suradnic(char plocha[20][20], int x, int y, int velkost_pola);

int spocitaj_znaky(char plocha[20][20], int velkost_pola, char aktualny_znak);

void zapis_vysledky(char mena[2][30]);
