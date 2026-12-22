#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
#include "Stale.h"
class Paletka {
private:
	float x, y, szerokosc, vx, wysokosc;
	sf::RectangleShape shape;
public:
	float getX() const { return x; }
	float getY() const { return y; }
	float getSzerokosc() const { return szerokosc; }
	float getWysokosc() const { return wysokosc; }
	void ustawX(float _x) {
		x = _x;
		shape.setPosition({ x, y });
	}
	void przesunLewo() {
		x = x - vx;
		shape.setPosition({ x, y });
	}
	void przesunPrawo() {
		x = x + vx;
		shape.setPosition({ x, y });
	}
	void ograniczRuch() {
		if (x + szerokosc / 2 > SZEROKOSC_OKNA) {
			x = SZEROKOSC_OKNA - szerokosc / 2;
		}
		if (x - szerokosc / 2 < 0) {
			x = szerokosc / 2;
		}
		shape.setPosition({ x, y });
	}
	void draw(sf::RenderTarget& target) {
		target.draw(shape);
	}

	void wypisz() {
		std::cout << "\nx= " << x << ", y= " << y << ", szerokosc= " << szerokosc << ", vx=" << vx << ", wysokosc" << wysokosc;
	}
	Paletka(int _x, int _y, int _szerokosc, int _vx, int _wysokosc) {
		x = _x;
		y = _y;
		szerokosc = _szerokosc;
		vx = _vx;
		wysokosc = _wysokosc;
		shape.setSize({ szerokosc, wysokosc });
		shape.setOrigin({ szerokosc / 2, wysokosc / 2 });
		shape.setPosition({ x, y });
		shape.setFillColor(sf::Color(80, 160, 255));
	}


};
