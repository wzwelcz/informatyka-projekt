#pragma once
#include <fstream>
#include <vector>
#include "Pilka.h"
#include "Paletka.h"
#include "Stone.h"

void zapiszGre(Pilka& pilka, Paletka& paletka, std::vector<Stone>& bloki, int punkty) {
    std::ofstream plik("zapis.txt");
    plik << punkty << "\n";
    plik << pilka.x << " " << pilka.y << " " << pilka.vx << " " << pilka.vy << "\n";
    plik << paletka.x << "\n";
    for (auto& stone : bloki) {
        plik << stone.m_punktyZycia << " ";
    }
}

bool wczytajGre(Pilka& pilka, Paletka& paletka, std::vector<Stone>& bloki, int& punkty) {
    std::ifstream plik("zapis.txt");
    if (!plik.is_open()) {
        return false;
    }
    plik >> punkty;
    plik >> pilka.x >> pilka.y >> pilka.vx >> pilka.vy;
    plik >> paletka.x;
    for (auto& stone : bloki) {
        int zycie;
        plik >> zycie;
        stone.ustawZycie(zycie);
    }
    return true;
}

void zapiszWynik(int punkty) {
    std::ofstream plik("wyniki.txt", std::ios::app);
    plik << punkty << "\n";
}

std::vector<int> wczytajWyniki() {
    std::vector<int> wyniki;
    std::ifstream plik("wyniki.txt");
    int wynik;
    while (plik >> wynik) {
        wyniki.push_back(wynik);
    }
    return wyniki;
}
