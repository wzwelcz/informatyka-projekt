#pragma once
#include <iostream>
#include <Windows.h>
#include <string>
#include <vector>
#include <SFML/Graphics.hpp>
#include "Stale.h"
#include "Pilka.h"
#include "Paletka.h"
#include "Stone.h"
#include "Menu.h"
#include "Zapis.h"

class Gra {
private:
	sf::RenderWindow window;
	sf::Font font;
	Pilka pilka;
	Paletka paletka;
	std::vector<Stone> bloki;
	Menu menu;
	Zapis zapis;
	int punkty;
	bool pauza;

	void stworzBloki() {
		bloki.clear();
		for (int i = 0; i < ILOSC_KOLUMN; i++) {
			for (int j = 0; j < ILOSC_WIERSZY; j++) {
				float posX = i * (ROZMIAR_BLOKU_X + ODSTEP_BLOKOW);
				float posY = BLOKI_START_Y + j * (ROZMIAR_BLOKU_Y + ODSTEP_BLOKOW);
				int L = (j < 1) ? 3 : (j < 3) ? 2 : 1;
				bloki.emplace_back(Stone({ posX, posY }, { ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y }, L));
			}
		}
	}

	void nowaGra() {
		pilka.reset();
		paletka.ustawX(PALETKA_X);
		stworzBloki();
		punkty = 0;
	}

	void koniecGry(std::string tekst) {
		std::cout << "\n" << tekst;
		zapis.zapiszWynik(punkty);
		nowaGra();
		pauza = true;
	}

	void obslugaMenu() {
		if (GetKeyState('P') & 0x8000) {
			pauza = true;
		}

		std::string komunikat = "";
		while (pauza == true && window.isOpen()) {
			int wybor = menu.pokaz(window, font, komunikat);

			if (wybor == 0) {
				pauza = false;
			}
			if (wybor == 1) {
				nowaGra();
				pauza = false;
			}
			if (wybor == 2) {
				zapis.zapiszGre(pilka, paletka, bloki, punkty);
				komunikat = "Gra zapisana";
			}
			if (wybor == 3) {
				if (zapis.wczytajGre(pilka, paletka, bloki, punkty) == true) {
					pauza = false;
				}
				else {
					komunikat = "Brak zapisanej gry";
				}
			}
			if (wybor == 4) {
				menu.pokazWyniki(window, font, zapis.wczytajWyniki());
			}
			if (wybor == 5) {
				window.close();
			}
		}
	}

	void sterowanie() {
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				window.close();
		}

		if (GetKeyState('A') & 0x8000) {
			paletka.przesunLewo();
		}
		if (GetKeyState('D') & 0x8000) {
			paletka.przesunPrawo();
		}
		paletka.ograniczRuch();
	}

	void kolizjaPaletka() {
		float px = paletka.getX() - paletka.getSzerokosc() / 2;
		float py = paletka.getY() - paletka.getWysokosc() / 2;
		if (pilka.getVy() > 0 && pilka.czyDotyka(px, py, paletka.getSzerokosc(), paletka.getWysokosc())) {
			pilka.odbijY();
			pilka.ustaw(pilka.getX(), py - pilka.getRadius(), pilka.getVx(), pilka.getVy());
		}
	}

	void kolizjaBloki() {
		for (auto& stone : bloki) {
			if (stone.czyZniszczony() == true) {
				continue;
			}
			float bx = stone.getPosition().x;
			float by = stone.getPosition().y;
			float bw = stone.getSize().x;
			float bh = stone.getSize().y;
			if (pilka.czyDotyka(bx, by, bw, bh)) {
				stone.trafienie();
				punkty++;
				if (pilka.getX() < bx || pilka.getX() > bx + bw) {
					pilka.odbijX();
				}
				else {
					pilka.odbijY();
				}
				break;
			}
		}
	}

	void sprawdzKoniec() {
		if (pilka.getY() - pilka.getRadius() > WYSOKOSC_OKNA) {
			koniecGry("Przegrana!");
		}

		int zostalo = 0;
		for (const auto& stone : bloki) {
			if (stone.czyZniszczony() == false) {
				zostalo++;
			}
		}
		if (zostalo == 0) {
			koniecGry("Wygrana!");
		}
	}

	void rysuj() {
		window.clear(sf::Color(20, 20, 30));
		for (const auto& stone : bloki) {
			stone.draw(window);
		}
		paletka.draw(window);
		pilka.draw(window);
		menu.napis(window, font, "Punkty: " + std::to_string(punkty), 20, 10, 10);
		window.display();
	}

public:
	Gra() : window(sf::VideoMode({ SZEROKOSC_OKNA, WYSOKOSC_OKNA }), "Arkanoid test"),
		pilka(PILKA_X, PILKA_Y, PILKA_VX, PILKA_VY, PILKA_PROMIEN),
		paletka(PALETKA_X, PALETKA_Y, PALETKA_SZEROKOSC, PALETKA_VX, PALETKA_WYSOKOSC),
		zapis("zapis.txt", "wyniki.txt") {
		window.setFramerateLimit(FPS);
		pauza = true;
		nowaGra();
	}

	void uruchom() {
		if (!font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
			std::cout << "\nNie udalo sie wczytac czcionki";
			return;
		}
		while (window.isOpen())
		{
			obslugaMenu();
			sterowanie();
			pilka.przesun();
			pilka.kolizjaSciana();
			kolizjaPaletka();
			kolizjaBloki();
			sprawdzKoniec();
			rysuj();
		}
	}
};
