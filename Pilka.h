#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
class Pilka {
public:
	float x, y;
	float vx, vy;
	float radius;
	sf::CircleShape shape;
	void wypisz() {
		std::cout << "\nx=" << x << ", y=" << y << ", vx= " << vx << ", vy= " << vy << ", radius=" << radius;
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
		if (x + radius > 640) {
			x = 640 - radius;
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
		x = 320;
		y = 300;
		vx = 3;
		vy = -3;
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
