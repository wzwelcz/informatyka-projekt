# Arkanoid

Prosta gra Arkanoid w C++ z biblioteką SFML 3. Trzeba odbijać piłkę paletką i zbić wszystkie bloki.

## Sterowanie

- A - paletka w lewo
- D - paletka w prawo
- P - pauza (menu)
- mysz - wybór w menu

## Menu

- Graj - zaczyna grę albo wraca do gry po pauzie
- Nowa gra - zaczyna od początku
- Zapisz gre - zapisuje aktualną grę
- Wczytaj gre - wczytuje zapisaną grę
- Ostatnie 5 wynikow - wyniki 5 ostatnich gier, najnowszy na górze
- Wyjscie - zamyka program

## Zasady

- Za każde trafienie w blok jest 1 punkt, maksymalnie można mieć 66.
- Czerwony blok trzeba trafić 3 razy, pomarańczowy 2 razy, żółty 1 raz.
- Jak piłka spadnie na dół to jest przegrana. Po przegranej i po wygranej wynik się zapisuje i wraca menu.

## Uruchomienie (Windows)

Potrzebny jest MSYS2. W terminalu MSYS2 UCRT64 instalujemy kompilator, debugger i SFML:

```
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-gdb mingw-w64-ucrt-x86_64-sfml
```

Folder `C:\msys64\ucrt64\bin` musi być dodany do PATH.

W VS Code: otworzyć folder z projektem, wejść w `main.cpp` i nacisnąć F5.

Albo w terminalu w folderze projektu:

```
g++ -std=c++17 main.cpp -o main.exe -lsfml-graphics -lsfml-window -lsfml-system
.\main.exe
```

## Testy

Testy sprawdzają klasy `Pilka`, `Paletka`, `Stone` i `Zapis` bez włączania gry:

```
g++ -std=c++17 testy.cpp -o testy.exe -lsfml-graphics -lsfml-window -lsfml-system
.\testy.exe
```

## Pliki

- `main.cpp` - uruchamia grę
- `Gra.h` - główna pętla gry, sterowanie i kolizje
- `Stale.h` - stałe: rozmiary, prędkości i pozycje startowe
- `Pilka.h` - piłka
- `Paletka.h` - paletka
- `Stone.h` - bloki
- `Menu.h` - menu i ekran z wynikami
- `Zapis.h` - zapis i odczyt z plików
- `testy.cpp` - testy klas

Gra sama tworzy pliki `zapis.txt` (zapisana gra) i `wyniki.txt` (wyniki).
