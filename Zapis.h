#pragma once
#include <fstream>
#include <string>
#include <vector>
#include "Pilka.h"
#include "Paletka.h"
#include "Stone.h"

class Zapis {
private:
    std::string plikGry;
    std::string plikWynikow;
public:
    Zapis(std::string _plikGry, std::string _plikWynikow) {
        plikGry = _plikGry;
        plikWynikow = _plikWynikow;
    }

    void zapiszGre(const Pilka& pilka, const Paletka& paletka, const std::vector<Stone>& bloki, int punkty) {
        std::ofstream plik(plikGry);
        plik << punkty << "\n";
        plik << pilka.getX() << " " << pilka.getY() << " " << pilka.getVx() << " " << pilka.getVy() << "\n";
        plik << paletka.getX() << "\n";
        for (const auto& stone : bloki) {
            plik << stone.getZycie() << " ";
        }
    }

    bool wczytajGre(Pilka& pilka, Paletka& paletka, std::vector<Stone>& bloki, int& punkty) {
        std::ifstream plik(plikGry);
        if (!plik.is_open()) {
            return false;
        }
        float x, y, vx, vy, paletkaX;
        plik >> punkty;
        plik >> x >> y >> vx >> vy;
        plik >> paletkaX;
        pilka.ustaw(x, y, vx, vy);
        paletka.ustawX(paletkaX);
        for (auto& stone : bloki) {
            int zycie;
            plik >> zycie;
            stone.ustawZycie(zycie);
        }
        return true;
    }

    void zapiszWynik(int punkty) {
        std::ofstream plik(plikWynikow, std::ios::app);
        plik << punkty << "\n";
    }

    std::vector<int> wczytajWyniki() {
        std::vector<int> wyniki;
        std::ifstream plik(plikWynikow);
        int wynik;
        while (plik >> wynik) {
            wyniki.push_back(wynik);
        }
        return wyniki;
    }
};
