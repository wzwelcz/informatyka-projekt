#pragma once
#include <string>
#include <vector>
#include <SFML/Graphics.hpp>
#include "Stale.h"

class Menu {
private:
    std::string nazwy[6] = { "Graj", "Nowa gra", "Zapisz gre", "Wczytaj gre", "Ostatnie " + std::to_string(ILOSC_WYNIKOW) + " wynikow", "Wyjscie" };
    sf::RectangleShape przycisk;
public:
    Menu() {
        przycisk.setSize({ 240, 45 });
        przycisk.setFillColor(sf::Color(80, 160, 255));
    }

    void napis(sf::RenderWindow& window, sf::Font& font, std::string tekst, int rozmiar, float x, float y) {
        sf::Text text(font, tekst, rozmiar);
        text.setPosition({ x, y });
        window.draw(text);
    }

    int pokaz(sf::RenderWindow& window, sf::Font& font, std::string komunikat) {
        bool klik = false;
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
            if (event->is<sf::Event::MouseButtonPressed>())
                klik = true;
        }

        window.clear(sf::Color(20, 20, 30));
        napis(window, font, "ARKANOID", 40, 215, 25);

        int wybor = -1;
        sf::Vector2f mysz = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        for (int i = 0; i < 6; i++) {
            przycisk.setPosition({ 200, 90.f + i * 55 });
            window.draw(przycisk);
            napis(window, font, nazwy[i], 20, 215, 100 + i * 55);
            if (klik == true && przycisk.getGlobalBounds().contains(mysz)) {
                wybor = i;
            }
        }
        napis(window, font, komunikat, 18, 215, 430);
        window.display();
        return wybor;
    }

    void pokazWyniki(sf::RenderWindow& window, sf::Font& font, std::vector<int> wyniki) {
        bool koniec = false;

        while (koniec == false && window.isOpen()) {
            while (const std::optional event = window.pollEvent()) {
                if (event->is<sf::Event::Closed>())
                    window.close();
                if (event->is<sf::Event::MouseButtonPressed>())
                    koniec = true;
            }

            window.clear(sf::Color(20, 20, 30));
            napis(window, font, "Ostatnie " + std::to_string(ILOSC_WYNIKOW) + " wynikow", 30, 180, 50);
            for (int i = 0; i < ILOSC_WYNIKOW && i < wyniki.size(); i++) {
                int wynik = wyniki[wyniki.size() - 1 - i];
                napis(window, font, std::to_string(i + 1) + ".  " + std::to_string(wynik) + " pkt", 24, 260, 130 + i * 45);
            }
            napis(window, font, "Kliknij zeby wrocic", 18, 240, 420);
            window.display();
        }
    }
};
