#include <conio.h>
#include <iostream>
#include <ctime>
#include <cstdlib>
#include <windows.h>
using namespace std;

struct Samochody {
    int długosc = 1;
    int droga_przejechana = 1;
    int droga_potrzebna = 0;
    int pozycja = 0;
    int czekaj = 0;
    bool kierunek = 0;
    bool pasy = 0;
    bool widocznosc = 1;
};

struct DaneMapa {
    int szerokosc_mapy = 0;
    int wysokosc_mapy = 0;
    int czas = 30;
    int predkosc = 10;
};

DaneMapa Load_DaneMapa() {
    DaneMapa dane_mapa;
    FILE* file;
    errno_t err = fopen_s(&file, "config.txt", "r");

    if (err != 0 || file == nullptr) {
        cout << "błąd wczytania pliku";
    }

    fscanf_s(file, "width=%d\n", &dane_mapa.szerokosc_mapy);
    fscanf_s(file, "height=%d\n", &dane_mapa.wysokosc_mapy);
    fscanf_s(file, "czas=%d\n", &dane_mapa.czas);
    fscanf_s(file, "predkosc=%d\n", &dane_mapa.predkosc);
    fclose(file);

    return dane_mapa;
}

void rusz_samochod(Samochody tab[], DaneMapa dane_mapa) {
    for (int i = 0; i < dane_mapa.wysokosc_mapy; i++) {
        if (tab[i].pasy == 0) {
            if (tab[i].czekaj == 0) {
                tab[i].widocznosc = 1;
                tab[i].droga_przejechana++;

                // Przesuwanie samochodów w lewo/prawo
                if (tab[i].droga_przejechana >= tab[i].droga_potrzebna) {
                    if (tab[i].kierunek == 0) {
                        tab[i].pozycja++;
                    }
                    else {
                        tab[i].pozycja--;
                    }
                    tab[i].droga_przejechana %= tab[i].droga_potrzebna;
                }
            }
            else {
                tab[i].czekaj--;
            }


            // Samochody wracaja na drugą strone
            srand(time(0));
            if (tab[i].pozycja > dane_mapa.szerokosc_mapy - 1 and tab[i].kierunek == 0) {
                tab[i].pozycja = 0;
                tab[i].widocznosc = 0;
                tab[i].czekaj = rand() % 50;
            }
            else if (tab[i].pozycja < 0 and tab[i].kierunek == 1) {
                tab[i].pozycja = dane_mapa.szerokosc_mapy - 1;
                tab[i].widocznosc = 0;
                tab[i].czekaj = rand() % 50;
            }
        }
    }

}

void rysuj_mape(DaneMapa dane_mapa, char** mapa) {
    system("cls");
    for (int i = 0; i < dane_mapa.wysokosc_mapy; i++) {
        for (int j = 0; j < dane_mapa.szerokosc_mapy; j++) {
            cout << mapa[i][j];
        }
        cout << endl;
    }
}

bool stworz_mape(int x, int y, Samochody tab[], DaneMapa dane_mapa, char** mapa) {
    bool zmiany = 0;
    char znak;
    for (int i = 0; i < dane_mapa.wysokosc_mapy; i++) {
        if (tab[i].pasy != 1 and x == tab[i].pozycja and i == y) {
            return 1;
        }
        for (int j = 0; j < dane_mapa.szerokosc_mapy; j++) {
            znak = mapa[i][j];

            if (i == y && j == x) {
                mapa[i][j] = '#'; // Żaba
            }
            else if (tab[i].pasy == 1) {
                mapa[i][j] = '-'; // Pasy
            }
            else if (tab[i].pozycja == j and tab[i].widocznosc == 1) {
                mapa[i][j] = '='; // Samochody
            }
            else {
                mapa[i][j] = '.'; // Pola
            }

            if (znak != mapa[i][j]) {
                zmiany = 1;
            }
        }
    }

    if (zmiany == 1)
    {
        rysuj_mape(dane_mapa, mapa);
    }
    return 0;
}

int ruch_plus(int z) {
    return ++z;
}

int ruch_minus(int z) {
    return --z;
}

void rusz_zabe(int* x, int* y, DaneMapa dane_mapa) {
    if (_kbhit()) {
        char ruch = _getch();
        int xx = *x, yy = *y;

        if (ruch == 'w' && yy > 0) {
            *y = ruch_minus(yy);
        }
        else if (ruch == 's' && yy < dane_mapa.wysokosc_mapy - 1) {
            *y = ruch_plus(yy);
        }
        else if (ruch == 'd' && xx < dane_mapa.szerokosc_mapy - 1) {
            *x = ruch_plus(xx);
        }
        else if (ruch == 'a' && xx > 0) {
            *x = ruch_minus(xx);
        }
    }
}

void samochody_generowanie(Samochody tab[], DaneMapa dane_mapa) {
    srand(time(0));

    for (int i = 0; i < dane_mapa.wysokosc_mapy; i++) {
        tab[i].pozycja = rand() % dane_mapa.szerokosc_mapy;
        tab[i].droga_przejechana = rand() % 10 + dane_mapa.predkosc - 1;
        tab[i].droga_potrzebna = rand() % 10 + dane_mapa.predkosc;
        tab[i].kierunek = rand() % 2;

        int losuj = rand() % 7;
        if (losuj > 5) {
            tab[i].pasy = 1;
        }
    }
    tab[0].pasy = 1;
    tab[dane_mapa.wysokosc_mapy - 1].pasy = 1;
}

void result(bool win) {
    system("cls");

    if (win) {
        cout << "wygrales";
    }
    else {
        cout << "przegrales";
    }
}

int main() {
    DaneMapa dane_mapa = Load_DaneMapa(); // Wszytanie parametrów mapy

    int x = dane_mapa.szerokosc_mapy / 2; // Ustalenie Pozycji startowej żaby
    int y = dane_mapa.wysokosc_mapy - 1;
    bool win = 1;

    char** mapa = new char* [dane_mapa.wysokosc_mapy]; // Tworzymy tablicę mapy gry
    for (int i = 0; i < dane_mapa.wysokosc_mapy; i++) {
        mapa[i] = new char[dane_mapa.szerokosc_mapy];
    }

    time_t start_time = time(0); // Czas rozpoczęcia gry

    Samochody* tablica_samochodow = new Samochody[dane_mapa.wysokosc_mapy];
    samochody_generowanie(tablica_samochodow, dane_mapa); //Generowanie wszystkich danych dla samochodów

    while (y != 0) {
        rusz_zabe(&x, &y, dane_mapa);

        int remaining_time = dane_mapa.czas - static_cast<int>(difftime(time(0), start_time));

        if (stworz_mape(x, y, tablica_samochodow, dane_mapa, mapa) == 1 or remaining_time <= 0) {
            win = 0;
            break;
        }

        rusz_samochod(tablica_samochodow, dane_mapa);


        //cout << remaining_time;

    }

    result(win);

    return 0;
}
