#include <iostream>
#include <Windows.h>
#include "Pilka.h"
#include "Paletka.h"
#include "Stone.h"
#include <SFML/Graphics.hpp>
#include "Menu.h"

int main()
{
	Pilka pilka(320, 300, 3, -3, 8);
	Paletka paletka(320, 440, 100, 6, 15);
	const float WIDTH = 640.f;
	const float HEIGHT = 480.f;
	sf::RenderWindow window(sf::VideoMode({ (unsigned)WIDTH, (unsigned)HEIGHT }), "Arkanoid test"); window.setFramerateLimit(60);
	const int ILOSC_KOLUMN = 6;
	const int ILOSC_WIERSZY = 7;
	const float ROZMIAR_BLOKU_Y = 25.f;
	const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;
	std::vector<Stone> bloki;
	for (int i = 0; i < ILOSC_KOLUMN; i++) {
		for (int j = 0; j < ILOSC_WIERSZY; j++) {
			float posX = i * (ROZMIAR_BLOKU_X + 2.f);
			float posY = 50.f + j * (ROZMIAR_BLOKU_Y + 2.f);
			int L = (j < 1) ? 3 : (j < 3) ? 2 : 1;
			bloki.emplace_back(Stone({ posX, posY }, { ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y }, L));
		}
	}
	while (window.isOpen())
	{
        menu(window);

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

		pilka.przesun();
		pilka.kolizjaSciana();

		if (pilka.vy > 0 &&
			pilka.x + pilka.radius > paletka.x - paletka.szerokosc / 2 &&
			pilka.x - pilka.radius < paletka.x + paletka.szerokosc / 2 &&
			pilka.y + pilka.radius > paletka.y - paletka.wysokosc / 2 &&
			pilka.y - pilka.radius < paletka.y + paletka.wysokosc / 2) {
			pilka.odbijY();
			pilka.y = paletka.y - paletka.wysokosc / 2 - pilka.radius;
		}

		for (auto& stone : bloki) {
			if (stone.m_jestZniszczony == true) {
				continue;
			}
			float bx = stone.getPosition().x;
			float by = stone.getPosition().y;
			float bw = stone.getSize().x;
			float bh = stone.getSize().y;
			if (pilka.x + pilka.radius > bx && pilka.x - pilka.radius < bx + bw &&
				pilka.y + pilka.radius > by && pilka.y - pilka.radius < by + bh) {
				stone.trafienie();
				if (pilka.x < bx || pilka.x > bx + bw) {
					pilka.odbijX();
				}
				else {
					pilka.odbijY();
				}
				break;
			}
		}

		if (pilka.y - pilka.radius > HEIGHT) {
			break;
		}


		int zostalo = 0;
		for (const auto& stone : bloki) {
			if (stone.m_jestZniszczony == false) {
				zostalo++;
			}
		}
		if (zostalo == 0) {
			std::cout << "\nWygrana!";
			window.close();
		}

		window.clear(sf::Color(20, 20, 30));
		for (const auto& stone : bloki) {
			stone.draw(window);
		}
		paletka.draw(window);
		pilka.draw(window);
		window.display();
	}


}