#include <conio.h>
#include <iostream>
#include <ctime>
#include <cstdlib>
#include <windows.h>
using namespace std;

struct Samochody {
    int długosc = 1;
    int predkosc = 1;
    int droga = 0;
    int pozycja = 0;
    bool kierunek = 0;
    bool pasy = 0;
};

struct DaneMapa {
    int szerokosc_mapy = 0;
    int wysokosc_mapy = 0;
    int czas = 30;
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
    fclose(file);

    return dane_mapa;
}

void rusz_samochod(int i, Samochody tab[], DaneMapa dane_mapa) {
    tab[i].droga += tab[i].predkosc;

    // Przesuwanie samochodów w lewo/prawo
    if (tab[i].droga >= 20 and tab[i].kierunek == 0) {
        tab[i].pozycja++;
        tab[i].droga %= 20;
    } else if (tab[i].droga >= 20 and tab[i].kierunek == 1) {
        tab[i].pozycja--;
        tab[i].droga %= 20;
    }


    // Samochody wracaja na drugą strone
    if (tab[i].pozycja > dane_mapa.szerokosc_mapy - 1 and tab[i].kierunek == 0) {
        tab[i].pozycja = 0;
    } else if (tab[i].pozycja < 0 and tab[i].kierunek == 1) {
        tab[i].pozycja = dane_mapa.szerokosc_mapy - 1;
    }
}

bool rysuj_mape(int x, int y, Samochody tab[], DaneMapa dane_mapa) {
    for (int i = 0; i < dane_mapa.wysokosc_mapy; i++) {
        if (x == tab[i].pozycja and i == y and tab[i].pasy != 1) {
            return 1;
        }
        for (int j = 0; j < dane_mapa.szerokosc_mapy; j++) {
            if (i == y && j == x) {
                cout << "#"; // Żaba
            } else if(tab[i].pasy == 1){
                cout << "-"; // Pasy
            } else if (tab[i].pozycja == j) {
                cout << "="; // Samochody
            } else {
                cout << "."; // Pola
            }
        }
        if (tab[i].pasy == 0) {
            rusz_samochod(i, tab, dane_mapa);
        }
        
   
        cout << endl;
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

    int predkosc[] = { 2,4,5,10,20 };

    for (int i = 0; i < dane_mapa.wysokosc_mapy; i++) {
        tab[i].pozycja = rand() % dane_mapa.szerokosc_mapy;
        tab[i].predkosc = predkosc[rand() % 6];
        tab[i].droga = rand() % 11;
        tab[i].kierunek = rand() % 2;

        int losuj = rand() % 7;
        if (losuj > 5) {
            tab[i].pasy = 1;
        }
    }
    tab[0].pasy = 1;
    tab[dane_mapa.wysokosc_mapy - 1].pasy = 1;
}

void result (bool win) {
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

    time_t start_time = time(0); // Czas rozpoczęcia gry

    Samochody* tab = new Samochody[dane_mapa.wysokosc_mapy];
    samochody_generowanie(tab, dane_mapa); //Generowanie wszystkich danych dla samochodów

    while (y != 0) {
         rusz_zabe(&x, &y, dane_mapa);

         int remaining_time = dane_mapa.czas - static_cast<int>(difftime(time(0), start_time));

         system("cls");
         
         if (rysuj_mape(x, y, tab, dane_mapa) or remaining_time<=0) {
             win = 0;
             break;
         }

         cout << remaining_time;

         Sleep(100);
    }

    result(win);

    return 0;
}
