#pragma once
#include <SFML/Graphics.hpp>
#include <array>
#include <iostream>

class Stone : public sf::RectangleShape
{
public:
	int m_punktyZycia;
	bool m_jestZniszczony;
	static const std::array<sf::Color, 4> m_colorLUT;
	void trafienie() {
		if (m_jestZniszczony == true) {
			return;
		}
		m_punktyZycia = m_punktyZycia - 1;
		if (m_punktyZycia <= 0) {
			m_punktyZycia = 0;
			m_jestZniszczony = true;
		}
		aktualizujKolor();
	}
	void aktualizujKolor() {
		if (m_punktyZycia >= 0 && m_punktyZycia <= 3) {
			this->setFillColor(m_colorLUT[m_punktyZycia]);
		}
	}
	void draw(sf::RenderTarget& target) const {
		if (m_jestZniszczony == false) {
			target.draw(*this);
		}
	}
	Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L) {
		m_punktyZycia = L;
		m_jestZniszczony = false;
		this->setPosition(startPos);
		this->setSize(rozmiar);
		setOutlineThickness(1.f);
		setOutlineColor(sf::Color(20, 20, 30));
		aktualizujKolor();

	}
};

const std::array<sf::Color, 4> Stone::m_colorLUT = {
	sf::Color::Transparent,
	sf::Color(255, 200, 60),
	sf::Color(255, 120, 40),
	sf::Color(220, 40, 40)
};
