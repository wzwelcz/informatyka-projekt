#pragma once
#include <SFML/Graphics.hpp>
#include <array>
#include <iostream>
#include <vector>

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
	void ustawZycie(int zycie) {
		m_punktyZycia = zycie;
		m_jestZniszczony = (zycie <= 0);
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


std::vector<Stone> stworzBloki() {
	const int ILOSC_KOLUMN = 6;
	const int ILOSC_WIERSZY = 7;
	const float ROZMIAR_BLOKU_Y = 25.f;
	const float ROZMIAR_BLOKU_X = (640.f - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;
	std::vector<Stone> bloki;
	for (int i = 0; i < ILOSC_KOLUMN; i++) {
		for (int j = 0; j < ILOSC_WIERSZY; j++) {
			float posX = i * (ROZMIAR_BLOKU_X + 2.f);
			float posY = 50.f + j * (ROZMIAR_BLOKU_Y + 2.f);
			int L = (j < 1) ? 3 : (j < 3) ? 2 : 1;
			bloki.emplace_back(Stone({ posX, posY }, { ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y }, L));
		}
	}
	return bloki;
}
