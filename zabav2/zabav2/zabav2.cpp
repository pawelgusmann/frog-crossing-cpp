#include <conio.h>
#include <iostream>
#include <ctime>
#include <windows.h>
#include <cstdlib>
using namespace std;

const int map_size = 11;

struct Samochody {
    int długosc = 1;
    int szybkosc = 10;
    int pozycja = 0;
};

void rysuj_mape(int x, int y, Samochody tab[]) {
    for (int i = 0; i < map_size; i++) {
        for (int j = 0; j < map_size; j++) {
            if (i == y && j == x) {
                cout << "#";
            }
            else if (i != 0 and i != map_size - 1 and tab[i + 1].pozycja == j) {
                cout << "=";
            }
            else {
                cout << ".";
            }
        }
        if (tab[i].pozycja == map_size - 1) {
            tab[i].pozycja = 0;
        }
        else {
            tab[i].pozycja++;
        }
        cout << endl;
    }
}

int ruch_plus(int z) {
    return ++z;
}

int ruch_minus(int z) {
    return --z;
}

void rusz_zabe(int* x, int* y) {
    int xx = *x, yy = *y;
    char ruch = _getch();

    if (ruch == 'w' && yy > 0) {
        *y = ruch_minus(yy);
    }
    else if (ruch == 's' && yy < map_size - 1) {
        *y = ruch_plus(yy);
    }
    else if (ruch == 'd' && xx < map_size - 1) {
        *x = ruch_plus(xx);
    }
    else if (ruch == 'a' && xx > 0) {
        *x = ruch_minus(xx);
    }
}

struct ObecneDane {
    int szerokosc_mapy = 0;
    int wysokosc_mapy = 0;
};



ObecneDane Load_Obecne_dane() {
    ObecneDane obecne_dane;
    FILE* file;
    errno_t err = fopen_s(&file, "config.txt", "r");

    if (err != 0 || file == nullptr) {
        cout << "błąd wczytania pliku";
    }

    fscanf_s(file, "width=%d\n", &obecne_dane.szerokosc_mapy);
    fscanf_s(file, "height=%d\n", &obecne_dane.wysokosc_mapy);

    return obecne_dane;
}

/*
Samochody Load_samochody() {
    Samochody samochody;
    fscanf_s(file, "dlugosc=%d\n", &obecne_dane.szerokosc_mapy);
    fscanf_s(file, "height=%d\n", &obecne_dane.wysokosc_mapy);
    fclose(file);
}*/

int main()
{
    ObecneDane obecne_dane = Load_Obecne_dane();

    int x, y, czas = 0;
    y = obecne_dane.wysokosc_mapy - 1;
    x = obecne_dane.szerokosc_mapy / 2;

    Samochody* tab = new Samochody[obecne_dane.wysokosc_mapy - 1];

    for (int i = 0; i < map_size; i++) {
        tab[i].pozycja = rand() % (map_size - 1);
    }

    while (y != 0) {
        if (_kbhit()) {
            system("cls");
            rysuj_mape(x, y, tab);
            rusz_zabe(&x, &y);
        }
        Sleep(1);

        czas++;
        if (czas == 200)
        {
            system("cls");
            rysuj_mape(x, y, tab);
            czas = 0;
        }

    }

    system("cls");
    rysuj_mape(x, y, tab);

    return 0;
}
