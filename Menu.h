#pragma once
#include <Windows.h>
#include <string>
#include <vector>
#include <SFML/Graphics.hpp>
#include "Zapis.h"

bool pauza = true;

void napis(sf::RenderWindow& window, sf::Font& font, std::string tekst, int rozmiar, float x, float y) {
    sf::Text text(font, tekst, rozmiar);
    text.setPosition({ x, y });
    window.draw(text);
}

void nowaGra(Pilka& pilka, Paletka& paletka, std::vector<Stone>& bloki, int& punkty) {
    pilka.reset();
    paletka.x = 320;
    bloki = stworzBloki();
    punkty = 0;
}

void pokazWyniki(sf::RenderWindow& window, sf::Font& font) {
    std::vector<int> wyniki = wczytajWyniki();
    bool koniec = false;

    while (koniec == false && window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
            if (event->is<sf::Event::MouseButtonPressed>())
                koniec = true;
        }

        window.clear(sf::Color(20, 20, 30));
        napis(window, font, "Ostatnie 5 wynikow", 30, 180, 50);
        for (int i = 0; i < 5 && i < wyniki.size(); i++) {
            int wynik = wyniki[wyniki.size() - 1 - i];
            napis(window, font, std::to_string(i + 1) + ".  " + std::to_string(wynik) + " pkt", 24, 260, 130 + i * 45);
        }
        napis(window, font, "Kliknij zeby wrocic", 18, 240, 420);
        window.display();
    }
}

void menu(sf::RenderWindow& window, sf::Font& font, Pilka& pilka, Paletka& paletka, std::vector<Stone>& bloki, int& punkty) {
    if (GetKeyState('P') & 0x8000) {
        pauza = true;
    }

    std::string nazwy[6] = { "Graj", "Nowa gra", "Zapisz gre", "Wczytaj gre", "Ostatnie 5 wynikow", "Wyjscie" };
    std::string komunikat = "";

    sf::RectangleShape przycisk({ 240, 45 });
    przycisk.setFillColor(sf::Color(80, 160, 255));

    while (pauza == true && window.isOpen()) {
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

        if (wybor == 0) {
            pauza = false;
        }
        if (wybor == 1) {
            nowaGra(pilka, paletka, bloki, punkty);
            pauza = false;
        }
        if (wybor == 2) {
            zapiszGre(pilka, paletka, bloki, punkty);
            komunikat = "Gra zapisana";
        }
        if (wybor == 3) {
            if (wczytajGre(pilka, paletka, bloki, punkty) == true) {
                pauza = false;
            }
            else {
                komunikat = "Brak zapisanej gry";
            }
        }
        if (wybor == 4) {
            pokazWyniki(window, font);
        }
        if (wybor == 5) {
            window.close();
        }
    }
}
