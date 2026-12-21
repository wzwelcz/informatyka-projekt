#pragma once
#include <Windows.h>
#include <SFML/Graphics.hpp>

bool pauza = true;

void menu(sf::RenderWindow& window) {
    if (GetKeyState('P') & 0x8000) {
        pauza = true;
    }

    sf::RectangleShape przycisk({ 200, 80 });
    przycisk.setPosition({ 220, 200 });
    przycisk.setFillColor(sf::Color(80, 160, 255));

    sf::CircleShape trojkat(25, 3);
    trojkat.setOrigin({ 25, 25 });
    trojkat.setPosition({ 320, 240 });
    trojkat.setRotation(sf::degrees(90));

    while (pauza == true && window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        sf::Vector2f mysz = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && przycisk.getGlobalBounds().contains(mysz)) {
            pauza = false;
        }

        window.clear(sf::Color(20, 20, 30));
        window.draw(przycisk);
        window.draw(trojkat);
        window.display();
    }
}
