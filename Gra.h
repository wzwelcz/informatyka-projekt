#pragma once
#include <iostream>
#include <Windows.h>
#include <string>
#include <vector>
#include <SFML/Graphics.hpp>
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
		const int ILOSC_KOLUMN = 6;
		const int ILOSC_WIERSZY = 7;
		const float ROZMIAR_BLOKU_Y = 25.f;
		const float ROZMIAR_BLOKU_X = (640.f - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;
		bloki.clear();
		for (int i = 0; i < ILOSC_KOLUMN; i++) {
			for (int j = 0; j < ILOSC_WIERSZY; j++) {
				float posX = i * (ROZMIAR_BLOKU_X + 2.f);
				float posY = 50.f + j * (ROZMIAR_BLOKU_Y + 2.f);
				int L = (j < 1) ? 3 : (j < 3) ? 2 : 1;
				bloki.emplace_back(Stone({ posX, posY }, { ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y }, L));
			}
		}
	}

	void nowaGra() {
		pilka.reset();
		paletka.ustawX(320);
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
		if (pilka.getY() - pilka.getRadius() > 480) {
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
	Gra() : window(sf::VideoMode({ 640, 480 }), "Arkanoid test"),
		pilka(320, 300, 3, -3, 8),
		paletka(320, 440, 100, 6, 15),
		zapis("zapis.txt", "wyniki.txt") {
		window.setFramerateLimit(60);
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
