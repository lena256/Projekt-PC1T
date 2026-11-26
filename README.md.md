# Piškvorky (PC1T)



##### Spustenie programu



Projekt je spravený cez CMake vo Visual Studiu.



Naklonujte si repozitár do počítača.



Vo Visual Studiu otvorte hlavný priečinok projektu (File -> Open -> Folder).



Počkajte, kým sa načíta CMake, hore vyberte piskvorky.exe a spustite program (F5).





##### Ako program používať a aké vstupy očakáva



Po spustení sa zobrazí menu, v ktorom sa vyberá zadaním čísla od 1 do 5 a potvrdením cez Enter:



1 – hra pre dvoch hráčov



2 – hra proti počítaču (single-player)



3 – pokračovať v uloženej hre



4 – tabuľka s výsledkami



5 – ukončenie programu



Po zvolení novej hry (1 alebo 2) program postupne pýta tieto vstupy:



Mená hráčov: zadávajú sa bez medzier (max. 29 znakov). V režime proti počítaču zadáva meno len prvý hráč, druhý sa automaticky volá PC.



Veľkosť hracieho poľa: celé číslo od 3 do 20 (napr. 3 pre klasické pole 3x3).



Počet znakov na výhru: celé číslo od 3 do 5 (najviac však veľkosť zvoleného poľa).



Súradnice ťahu: dve celé čísla oddelené medzerou v poradí riadok a stĺpec (napr. 2 3 pre 2. riadok a 3. stĺpec). Číslovanie je od 1.



Začínajúceho hráča program vyberá náhodne. Vyhráva hráč, ktorý prvý poskladá zvolený počet rovnakých znakov (O alebo X) za sebou vodorovne, zvislo alebo diagonálne. Po konci hry sa vypíše víťaz a počet jeho ťahov a program sa opýta, či chcete hrať ďalšie kolo (1 pre áno, 2 pre návrat do menu).



##### Ukladanie a načítanie hry



Počas hry môžete namiesto súradníc ťahu zadať 0 0. Aktuálny stav hry (hracia plocha, mená, kto je na ťahu a počty ťahov) sa uloží do súboru ulozena\_hra.txt a program vás vráti do menu. K rozohranej hre sa dá kedykoľvek vrátiť cez voľbu 3 v menu. Po dohratí hry (výhrou alebo remízou) sa súbor automaticky vymaže.



##### Režim proti počítaču



V single-player režime počítač pri svojom ťahu postupuje v tomto poradí:



Ak môže v danom ťahu vyhrať, položí výherný znak.



Ak by v ďalšom ťahu vyhral hráč, zablokuje ho.



Ak je stred plochy voľný, obsadí ho.



Inak vyberie náhodné voľné políčko.



##### Tabuľka s výsledkami



Výhry ľudských hráčov sa ukladajú do súboru tabulka.txt vo formáte meno pocet\_vyhier (výhry počítača sa nezapisujú). Súbor sa vytvorí automaticky po prvej vyhratej hre. Cez voľbu 4 v menu sa zobrazí 10 najlepších hráčov zoradených podľa počtu výhier. Pre návrat z tabuľky späť do menu stačí zadať ľubovoľné číslo okrem 0.



##### Súbory v projekte



piskvorky.c - hlavný program, menu a priebeh hry



plocha.c, plocha.h – vykresľovanie plochy, kontrola súradníc a výhry, logika počítača, ukladanie/načítanie hry a tabuľka výsledkov





Autori



Lenka Ácsová, Šimon Čura

