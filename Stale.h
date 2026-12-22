#pragma once

const int SZEROKOSC_OKNA = 640;
const int WYSOKOSC_OKNA = 480;
const int FPS = 60;

const int PILKA_X = 320;
const int PILKA_Y = 300;
const int PILKA_VX = 3;
const int PILKA_VY = -3;
const int PILKA_PROMIEN = 8;

const int PALETKA_X = 320;
const int PALETKA_Y = 440;
const int PALETKA_SZEROKOSC = 100;
const int PALETKA_WYSOKOSC = 15;
const int PALETKA_VX = 6;

const int ILOSC_KOLUMN = 6;
const int ILOSC_WIERSZY = 7;
const float ODSTEP_BLOKOW = 2.f;
const float BLOKI_START_Y = 50.f;
const float ROZMIAR_BLOKU_Y = 25.f;
const float ROZMIAR_BLOKU_X = (SZEROKOSC_OKNA - (ILOSC_KOLUMN - 1) * ODSTEP_BLOKOW) / ILOSC_KOLUMN;

const int ILOSC_WYNIKOW = 5;
