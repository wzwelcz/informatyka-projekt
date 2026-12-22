#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
#include "Stale.h"
class Pilka {
private:
	float x, y;
	float vx, vy;
	float radius;
	sf::CircleShape shape;
public:
	void wypisz() {
		std::cout << "\nx=" << x << ", y=" << y << ", vx= " << vx << ", vy= " << vy << ", radius=" << radius;
	}
	float getX() const { return x; }
	float getY() const { return y; }
	float getVx() const { return vx; }
	float getVy() const { return vy; }
	float getRadius() const { return radius; }
	void ustaw(float _x, float _y, float _vx, float _vy) {
		x = _x;
		y = _y;
		vx = _vx;
		vy = _vy;
		shape.setPosition({ x,y });
	}
	bool czyDotyka(float bx, float by, float bw, float bh) const {
		return x + radius > bx && x - radius < bx + bw &&
			y + radius > by && y - radius < by + bh;
	}
	void przesun() {
		x = x + vx;
		y = y + vy;
		shape.setPosition({ x,y });
	}
	void odbijX() {
		vx = -vx;
	}
	void odbijY() {
		vy = -vy;
	}
	void draw(sf::RenderTarget& target) {
		target.draw(shape);
	}
	void kolizjaSciana() {
		if (x + radius > SZEROKOSC_OKNA) {
			x = SZEROKOSC_OKNA - radius;
			odbijX();
		}
		if (x - radius < 0) {
			x = radius;
			odbijX();
		}
		if (y - radius < 0) {
			y = radius;
			odbijY();
		}
		shape.setPosition({ x,y });
	}
	void reset() {
		x = PILKA_X;
		y = PILKA_Y;
		vx = PILKA_VX;
		vy = PILKA_VY;
		shape.setPosition({ x,y });
	}

	Pilka(int _x, int _y, int _vx, int _vy, int _radius) {
		x = _x;
		y = _y;
		vx = _vx;
		vy = _vy;
		radius = _radius;
		shape.setRadius(radius);
		shape.setOrigin({ radius, radius });
		shape.setPosition({ x, y });
		shape.setFillColor(sf::Color(200, 200, 200));

	}

};
