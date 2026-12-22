#include <cstdio>
#include <iostream>
#include <string>
#include <vector>
#include "Pilka.h"
#include "Paletka.h"
#include "Stone.h"
#include "Zapis.h"

int bledy = 0;

void sprawdz(bool warunek, std::string nazwa) {
	if (warunek == true) {
		std::cout << "OK   " << nazwa << "\n";
	}
	else {
		std::cout << "BLAD " << nazwa << "\n";
		bledy++;
	}
}

void testPilka() {
	Pilka pilka(320, 300, 3, -3, 8);
	pilka.przesun();
	sprawdz(pilka.getX() == 323 && pilka.getY() == 297, "pilka sie przesuwa");

	pilka.ustaw(639, 200, 3, -3);
	pilka.kolizjaSciana();
	sprawdz(pilka.getX() == 632 && pilka.getVx() == -3, "pilka odbija sie od prawej sciany");

	pilka.ustaw(100, 100, 3, 3);
	sprawdz(pilka.czyDotyka(105, 90, 50, 20) == true, "pilka dotyka prostokata");
	sprawdz(pilka.czyDotyka(300, 300, 50, 20) == false, "pilka nie dotyka prostokata");
}

void testPaletka() {
	Paletka paletka(320, 440, 100, 6, 15);
	paletka.przesunLewo();
	sprawdz(paletka.getX() == 314, "paletka idzie w lewo");

	paletka.ustawX(10);
	paletka.ograniczRuch();
	sprawdz(paletka.getX() == 50, "paletka nie wychodzi za ekran");
}

void testStone() {
	Stone stone({ 0, 0 }, { 100, 25 }, 2);
	stone.trafienie();
	sprawdz(stone.getZycie() == 1 && stone.czyZniszczony() == false, "blok traci zycie");
	stone.trafienie();
	sprawdz(stone.czyZniszczony() == true, "blok jest zniszczony");
}

void testZapis() {
	Zapis zapis("test_zapis.txt", "test_wyniki.txt");
	Pilka pilka(100, 200, 3, 3, 8);
	Paletka paletka(250, 440, 100, 6, 15);
	std::vector<Stone> bloki;
	bloki.emplace_back(Stone({ 0, 0 }, { 100, 25 }, 2));
	zapis.zapiszGre(pilka, paletka, bloki, 7);

	pilka.reset();
	paletka.ustawX(320);
	bloki[0].ustawZycie(0);
	int punkty = 0;
	bool wynik = zapis.wczytajGre(pilka, paletka, bloki, punkty);
	sprawdz(wynik == true && punkty == 7, "wczytanie punktow");
	sprawdz(pilka.getX() == 100 && paletka.getX() == 250, "wczytanie pozycji");
	sprawdz(bloki[0].getZycie() == 2, "wczytanie blokow");

	zapis.zapiszWynik(12);
	std::vector<int> wyniki = zapis.wczytajWyniki();
	sprawdz(wyniki.size() == 1 && wyniki[0] == 12, "zapis wyniku");

	std::remove("test_zapis.txt");
	std::remove("test_wyniki.txt");
}

int main()
{
	testPilka();
	testPaletka();
	testStone();
	testZapis();
	std::cout << "\nBledy: " << bledy << "\n";
	return bledy;
}
