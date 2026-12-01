#include <iostream>
#include <time.h>
#include <cstdlib>
#include <curses.h>
#define MAX_NAME_LENGTH 20
using namespace std;

/////////////////////////////////////////////////////////////
//////////////////////////STRUKTURY//////////////////////////
/////////////////////////////////////////////////////////////
struct D_p {
    int szerokosc_mapy = 0;
    int wysokosc_mapy = 0;
    int czas = 30;
    int seed = 1;
    int ilosc_samochodow = 15;
    int x_zaba = 0;
    int y_zaba = 0;
    int help_button = 0;
    bool czyna = 0;
    int predkosc = 1;
    char zapisany_klawisz;
    char shape_zaba = '#';
    int boc_predkosc = 1;
    int samochody_predkosc_czas = 1;
};

struct Boc {
    int x = 0;
    int y = 0;
    int predkosc = 100000;
    int za_ile_ruch = 0;
    int czas = 0;
    char znak_pod = '-';
};

struct T_s {
    int dlugosc = 1;
    int predkosc = 1;
    int droga_przejechana = 1;
    bool przyjacielski = 0;
    bool czy_zmiana_pozycji = 0;
    bool zatrzymujacy = 0;
};

struct M_s {
    int nr_auta = 0;
    int pozycja_startowa = 0;
    int czekaj = 0;
    int wygeneruj_dlugosc = 0;
    bool kierunek = 0;
    bool pasy = 0;
};


/////////////////////////////////////////////////////////////
//////////////////WCZYTYWANIE I GENEROWANIE//////////////////
/////////////////////STRUKTUR I PLIKÓW///////////////////////
/////////////////////////////////////////////////////////////

D_p Load_D_p() {
    D_p d_m;
    FILE* file;
    errno_t err = fopen_s(&file, "config.txt", "r");

    if (err != 0 || file == nullptr) {
        cout << "błąd wczytania pliku";
    }

    fscanf_s(file, "szerokosc_mapy=%d\n", &d_m.szerokosc_mapy);
    fscanf_s(file, "wysokokosc_mapy=%d\n", &d_m.wysokosc_mapy);
    fscanf_s(file, "czas=%d\n", &d_m.czas);
    fscanf_s(file, "ilosc_samochodow=%d\n", &d_m.ilosc_samochodow);
    fscanf_s(file, "predkosc=%d\n", &d_m.samochody_predkosc_czas);
    fscanf_s(file, "bocian=%d\n", &d_m.boc_predkosc);
    fscanf_s(file, "zaba=%c\n", &d_m.shape_zaba);
    
    d_m.seed = 1;

    d_m.x_zaba = d_m.szerokosc_mapy / 2;
    d_m.y_zaba = d_m.wysokosc_mapy - 1;

    fclose(file);
    return d_m;
}

Boc Load_Boc(D_p d_p) {
    Boc boc;
    boc.predkosc = d_p.boc_predkosc;
    boc.x = d_p.x_zaba;
    boc.y = d_p.y_zaba;
    boc.czas = 10;
    return boc;
}

void T_s_generowanie(T_s tab[], D_p d_p) {
    srand(d_p.seed);

    for (int i = 0; i < d_p.ilosc_samochodow; i++){
        tab[i].dlugosc = rand() % 5 + 3; 
        tab[i].predkosc = (rand() % 5) + 5;
        tab[i].droga_przejechana = (rand() % (tab[i].predkosc)) + 1;

        int losuj = rand() % 10;
        if (losuj > 6) {
            tab[i].przyjacielski = 1;
        }
        
        if (tab[i].przyjacielski == 0) {
            losuj = rand() % 9;
            if (losuj > 5) {
                tab[i].zatrzymujacy = 1;
            }
        }
    }
}

void M_s_generowanie(M_s tab[], D_p d_p) {
    srand(d_p.seed);

    tab[0].pasy = 1;
    tab[d_p.wysokosc_mapy - 1].pasy = 1;

    for (int i = 1; i < d_p.wysokosc_mapy; i++) {
        tab[i].nr_auta = rand() % d_p.ilosc_samochodow;
        tab[i].pozycja_startowa = rand() % d_p.szerokosc_mapy;
        tab[i].kierunek = rand() % 2;

        int losuj = rand() % 7;
        if (losuj > 4 and tab[i - 1].pasy == 0 and i != d_p.wysokosc_mapy - 2) {
            tab[i].pasy = 1;
        }
    }
}

/////////////////////////////////////////////////////////////
////////////////////////////TIMER////////////////////////////
/////////////////////////////////////////////////////////////

void start_timer(int* start_time) {
    *start_time = clock();
}

bool timer(clock_t* lastTime, float sec) {

    clock_t current_time = clock();

    if ((current_time - *lastTime) >= CLOCKS_PER_SEC / sec) {
        *lastTime = current_time;
        return true;
    }
    return false;
}

void Aktualizuj_czas(int* remaining_time, int* last_time, int time_multiplier) {
    int current_time = clock();
    int elapsed_time = (current_time - *last_time) / CLOCKS_PER_SEC;

    if (elapsed_time > 0) {
        *remaining_time -= elapsed_time * time_multiplier;
        *last_time = current_time;
    }
}


/////////////////////////////////////////////////////////////
////////////////////////POBIERANIE///////////////////////////
//////////////////////////DANYCH/////////////////////////////
/////////////////////////////////////////////////////////////

void save_stats(const char* nickname, int score, int lvl) {
    FILE* file;
    errno_t err = fopen_s(&file, "stats.txt", "a"); // Bezpieczna wersja fopen
    if (err != 0 || file == NULL) {
        mvprintw(3, 0, "Blad zapisu do pliku!");
        refresh();
        return;
    }
    fprintf(file, "Nick: %s\tLvl: %d\tPunkty: %d\n", nickname, lvl , score);
    fclose(file);
}

void get_user_nick(char* nickname, int max_length) {
    int index = 0;
    int ch;

    printw("Podaj swoj nick (max %d znakow): ", max_length - 1);
    refresh();

    while (1) {
        ch = getch();
        if (ch == '\n' || ch == '\r') {
            break;
        }
        if (ch == 127 || ch == 8) {
            if (index > 0) {
                index--;
                nickname[index] = '\0';
                mvprintw(3, index, " ");
                move(3, index);
                refresh();
            }
        }
        else if (index < max_length - 1 && ch != ERR) {
            nickname[index] = (char)ch;
            index++;
            nickname[index] = '\0';
            mvprintw(3, index - 1, "%c", ch);
            refresh();
        }
    }

    nickname[index] = '\0';
}


/////////////////////////////////////////////////////////////
/////////////////////////////TEST////////////////////////////
/////////////////////////////////////////////////////////////

void Zobacz_struktury(T_s t_s[], M_s m_s[], D_p d_p) {
    clear();
    for (int i = 0; i < d_p.ilosc_samochodow; i++) {
        cout << "Dlugosc:"
            << t_s[i].dlugosc
            << "| Predkosc:" << t_s[i].predkosc
            << "| Droga:" << t_s[i].droga_przejechana
            << "| Przyjacielski:" << t_s[i].przyjacielski << endl;
    }

    cout << endl << endl << endl;

    for (int i = 0; i < d_p.wysokosc_mapy; i++) {
        cout << m_s[i].kierunek << " "
            << m_s[i].pasy << " "
            << m_s[i].czekaj << endl;
    }

    cout << d_p.szerokosc_mapy << " " << d_p.wysokosc_mapy << " " << d_p.czas << " " << d_p.seed << " " << d_p.ilosc_samochodow << " " << d_p.x_zaba << " " << d_p.y_zaba;
} //Test uzupełniania struktur


/////////////////////////////////////////////////////////////
//////////////////////////RYSOWANIE//////////////////////////
/////////////////////////////////////////////////////////////

void show_stats(const char* filename) {
    clear();
    FILE* file;
    errno_t err = fopen_s(&file, "stats.txt", "r"); // Otwórz plik w trybie do odczytu
    if (err != 0 || file == NULL) {
        printf("Nie udalo sie otworzyc pliku!");
        return;
    }

    char line[100];
    int row = 0;
    printw("Statystyki: \n");

    while (fgets(line, sizeof(line), file) != NULL) {
        printw("%s", line);  // Wyświetl każdą linię z pliku
    }
    fclose(file);
}

void znajdz_kolor(char znak, D_p d_p) {
    int kolor = 0;
    if (znak == d_p.shape_zaba) {
        kolor = 1;
    }  
    else if (znak == '.') {
        kolor = 2;
    }
    else if (znak == '-' or znak == '|') {
        kolor = 3;
    }
    else if (znak == '=') {
        kolor = 4;
    }
    else if (znak == '+' and d_p.help_button == 0) {
        kolor = 7;
    }
    else if (znak == '+' and d_p.help_button == 1) {
        kolor = 5;
    }
    else if (znak == '~') {
        kolor = 6;
    }

    attron(COLOR_PAIR(kolor));
    addch(znak);
    attroff(COLOR_PAIR(kolor));
}

void Kolor() {
    start_color();

    init_pair(1, COLOR_WHITE, 22);
    init_pair(2, COLOR_WHITE, COLOR_BLACK);
    init_pair(3, COLOR_WHITE, COLOR_GREEN);
    init_pair(4, COLOR_WHITE, COLOR_BLUE);
    init_pair(5, COLOR_WHITE, COLOR_YELLOW);
    init_pair(6, COLOR_BLACK, COLOR_WHITE);
    init_pair(7, COLOR_WHITE, COLOR_RED);
}

void Wyswietl_ekran_glowny(int miejsce) {
    clear();
    printw(" Graj\n");
    printw(" Ustawienia\n");
    printw(" Statystyki\n\n");
    printw("Pawel Gusmann\n");
    printw("s203564");
    move(miejsce, 0);
    addch('>');
}

void Wyswietl_ekran_leveli(int miejsce) {
    clear();
    printw(" LVL 1\n");
    printw(" LVL 2\n");
    printw(" LVL 3 - KLASYCZNY\n");
    printw(" LVL 4\n");
    move(miejsce, 0);
    addch('>');
}

void Wyswietl_Ustawienia(D_p d_p) {
    clear();
    printw("szerokosc_mapy = %d\n", d_p.szerokosc_mapy);
    printw("wysokosc_mapy = %d\n", d_p.wysokosc_mapy);
    printw("zaba = %c\n", d_p.shape_zaba);
    printw("czas = %d\n", d_p.czas);
    printw("bocian = %d\n", d_p.boc_predkosc);
    printw("ilosc_samochodow = %d\n", d_p.ilosc_samochodow);
}

int Generuj_poczatkowe_samochody_do_rysowania (M_s m_s[], D_p d_p, T_s t_s[], int i, int j){
    int dlugosc = t_s[m_s[i].nr_auta].dlugosc;
    m_s[i].wygeneruj_dlugosc = t_s[m_s[i].nr_auta].dlugosc;
    int ile;
    if (dlugosc + m_s[i].pozycja_startowa > d_p.szerokosc_mapy) {
        ile = d_p.szerokosc_mapy - m_s[i].pozycja_startowa;
    }
    else {
        ile = dlugosc;
    }
    for (int k = 0; k < ile; k++) {
        m_s[i].wygeneruj_dlugosc--;

        if (t_s[m_s[i].nr_auta].przyjacielski == 1)
            znajdz_kolor('+', d_p);
        else
            znajdz_kolor('=', d_p);
        j++;
    }
    j--;

    if (m_s[i].kierunek == 0) {
        m_s[i].wygeneruj_dlugosc = 0;
    }

    return j;
}

void Wyswietl_plansze(M_s m_s[], D_p d_p, T_s t_s[]) {
    clear();
    srand(d_p.seed);
    for (int i = 0; i < d_p.wysokosc_mapy; i++) {
        int losuj_wolny = rand() % d_p.szerokosc_mapy;
        for (int j = 0; j < d_p.szerokosc_mapy; j++) {
            if (i == d_p.y_zaba && j == d_p.x_zaba) {
                znajdz_kolor(d_p.shape_zaba, d_p);
            }
            else if (m_s[i].pasy == 1) {
                int losuj = rand() % 7;
                if (losuj < 5 or losuj_wolny == j) {
                    znajdz_kolor('-', d_p);
                }
                else {
                    znajdz_kolor('|', d_p);
                }
            }
            else if (m_s[i].pozycja_startowa == j ) {
                j = Generuj_poczatkowe_samochody_do_rysowania(m_s, d_p, t_s, i , j);
            }
            else {
                znajdz_kolor('.', d_p);
            }
        }
        printw("\n");
    }
} 

void Ekran_koncowy(bool wygrana, int stat, bool time, int lvl) {
    clear();  // Wyczyść ekran w trybie curses

    if (wygrana == 1 and time == 1) {
        printw("Wygrales\n");
    }
    else {
        printw("Przegrales\n");
    }
    printw("Punkty: %d\n", stat);

    char nickname[MAX_NAME_LENGTH];

    get_user_nick(nickname, MAX_NAME_LENGTH);
    save_stats(nickname, stat, lvl);
}

void zmien_kolor_p(D_p d_p, M_s m_s[], T_s t_s[]) {
    for (int i = 0; i < d_p.wysokosc_mapy; i++) {
        if (t_s[m_s[i].nr_auta].przyjacielski) {
            for (int j = 0; j < d_p.szerokosc_mapy; j++) {
                char znak = mvinch(i, j);
                if (znak == '+') {
                    znajdz_kolor('+', d_p);
                }
            }
        }
    }
}

/////////////////////////////////////////////////////////////
////////////////////////RUCH OBIEKTÓW////////////////////////
/////////////////////////////////////////////////////////////

void Przesun(int x, int y, char znak, char znak_tlo, D_p d_p, int p_y, int p_x) {
    move(x, y);
    znajdz_kolor(znak_tlo, d_p);

    move(x + p_x, y + p_y);
    znajdz_kolor(znak, d_p);

    refresh();

}

void Umiesc_obiekt(int x, int y, char znak, D_p d_p) {
    move(x, y);
    znajdz_kolor(znak, d_p);

    refresh();
}


/////////////////////////////////////////////////////////////
////////////////////////////T_s//////////////////////////////
//////////////////////////SAMOCHODY//////////////////////////              
////////////////////////////TYPY/////////////////////////////
/////////////////////////////////////////////////////////////

void Przesun_t_s(T_s t_s[], D_p d_p) {
    //Dodawanie drogi przejechanej i sprawdzanie czy zaszły zmiany w pozycji
    static clock_t lastTime = 0;

    if (timer(&lastTime, d_p.samochody_predkosc_czas) == 1) {
        for (int i = 0; i < d_p.ilosc_samochodow; i++) {

            t_s[i].droga_przejechana++;

            if (t_s[i].droga_przejechana >= t_s[i].predkosc) {
                t_s[i].czy_zmiana_pozycji = 1;
                t_s[i].droga_przejechana %= t_s[i].predkosc;
            }
        }
    }
}

void Resetuj_zmiane_pozycji(T_s t_s[], D_p d_p) {
    //Zmiana z powrotem ze nie zaszly zmiany
    for (int i = 0; i < d_p.ilosc_samochodow; i++) {
        t_s[i].czy_zmiana_pozycji = 0;
    }
}


/////////////////////////////////////////////////////////////
////////////////////////////M_s//////////////////////////////
//////////////////////////SAMOCHODY//////////////////////////
///////////////////////////MIEJSCE///////////////////////////
/////////////////////////////////////////////////////////////

bool Kolizja_zaba_auto(int y, int x, D_p& d_p) {
    char znak = mvinch(y, x);
    if (znak == '=' or znak == '+' and d_p.help_button == 0) {
        return 1;
    }
    else if (znak == '+' and d_p.help_button == 1) {
        d_p.czyna = 1;
    }

    return 0;
}

bool Kolizja_auto_zaba(int y, int x, D_p& d_p) {
    char znak = mvinch(y, x);
    if (znak == '=' or znak == '+') {
        return 1;
    }
    else if (znak == '~') {
        return 1;
    }

    return 0;
}

//Generowanie nowych aut w przypadku ich braku lub dogenerowywanie aut
void Pozycje_auta(T_s t_s[], M_s m_s[], D_p d_p, int i, int x, int x1, bool czy_wystapily) {
    if (m_s[i].wygeneruj_dlugosc > 0) {
        if (t_s[m_s[i].nr_auta].przyjacielski == 1)
            Umiesc_obiekt(i, x, '+', d_p);
        else
            Umiesc_obiekt(i, x, '=', d_p);
        m_s[i].wygeneruj_dlugosc--;
    }
    else if (czy_wystapily == 0) {
        static int j = 0;
        j++;
        bool czy_wrap = 0;

        if (j > 4) {
            j = 0;
            czy_wrap = 1;
        }

        if (czy_wrap != 1) {
            m_s[i].nr_auta = (m_s[i].nr_auta + 1) % d_p.ilosc_samochodow;
            m_s[i].czekaj = 6000;
        }
        m_s[i].wygeneruj_dlugosc = t_s[m_s[i].nr_auta].dlugosc;
    }
}

void Narysuj_auto_prawo(M_s m_s[], D_p d_p, int i, T_s t_s[], Boc& boc) {
    bool czy_wystapily = 0;
    int x = 0, x1 = d_p.szerokosc_mapy - 1;

    char czy_auto = mvinch(i, x1);
    if (czy_auto == '+' or czy_auto == '=') {
        char znak_tlo = mvinch(i, x1 - 1);

        Umiesc_obiekt(i, x1, znak_tlo, d_p);
    }

    for (int j = d_p.szerokosc_mapy - 2; j >= 0; j--) {
        char znak = mvinch(i, j);
        char znak_tlo = mvinch(i, j - 1);

        if (znak_tlo == ERR or d_p.shape_zaba == znak_tlo) {
            znak_tlo = '.';
        }

        if (znak == '=' or znak == '+') {
            czy_wystapily = 1;
            Przesun(i, j, znak, znak_tlo, d_p, 1, 0);
        }
        else if (znak == '~') {
            Przesun(i, j, boc.znak_pod, '~', d_p, 1, 0);

            if (j - 1 < 0) {
                if (m_s[i].wygeneruj_dlugosc > 0) {
                    if (t_s[m_s[i].nr_auta].przyjacielski == 1) {
                        boc.znak_pod = '+';
                    }
                    else {
                        boc.znak_pod = '=';
                    }
                }
            }
            else {
                boc.znak_pod = mvinch(i, j - 1);
            }
        }
    }
    Pozycje_auta(t_s, m_s, d_p, i, x, x1, czy_wystapily);
}

void Narysuj_auto_lewo(M_s m_s[], D_p d_p, int i, T_s t_s[], Boc& boc) {
    bool czy_wystapily = 0;
    int x = d_p.szerokosc_mapy - 1, x1 = 0;

    char czy_auto = mvinch(i, x1);
    if (czy_auto == '+' or czy_auto == '=') {
        char znak_tlo = mvinch(i, x1 + 1);

        Umiesc_obiekt(i, x1, znak_tlo, d_p);
    }

    for (int j = 1; j <= d_p.szerokosc_mapy - 1; j++) {
        char znak = mvinch(i, j);
        char znak_tlo = mvinch(i, j + 1);

        if (znak_tlo == ' ' or d_p.shape_zaba == znak_tlo) {
            znak_tlo = '.';
        }

        if (znak == '=' or znak == '+') {
            czy_wystapily = 1;
            Przesun(i, j, znak, znak_tlo, d_p, -1, 0);
        }
        else if (znak == '~') {
            Przesun(i, j, boc.znak_pod, '~', d_p, -1, 0);
            if (j + 1 > d_p.szerokosc_mapy - 1) {
                if (m_s[i].wygeneruj_dlugosc > 0) {
                    if (t_s[m_s[i].nr_auta].przyjacielski == 1) {
                        boc.znak_pod = '+';
                    }
                    else {
                        boc.znak_pod = '=';
                    }
                }
            }
            else {
                boc.znak_pod = mvinch(i, j + 1);
            }
        }
    }
    Pozycje_auta(t_s, m_s, d_p, i, x, x1, czy_wystapily);
}

void Narysuj_auto(M_s m_s[], D_p d_p, int i, T_s t_s[], Boc& boc) {

    if (m_s[i].kierunek == 0) {
        Narysuj_auto_prawo(m_s, d_p, i, t_s, boc);
    }
    else if (m_s[i].kierunek == 1) {
        Narysuj_auto_lewo(m_s, d_p, i, t_s, boc);
    }
}

bool Jazda_na_aucie(T_s t_s[], M_s m_s[], D_p& d_p, int i, Boc& boc) {
    int x;
    if (m_s[i].kierunek == 0) {
        x = 1;
    }
    else if (m_s[i].kierunek == 1) {
        x = -1;
    }
    char znak = mvinch(i, d_p.x_zaba - x);
    Narysuj_auto(m_s, d_p, i, t_s, boc);

    if (d_p.czyna == 1 and i == d_p.y_zaba) {
        Przesun(i, d_p.x_zaba, d_p.shape_zaba, znak, d_p, x, 0);
        if (d_p.x_zaba >= d_p.szerokosc_mapy - 1 and x == 1) {
            return 1;
        }
        else if (d_p.x_zaba <= 0 and x == -1) {
            return 1;
        }
        d_p.x_zaba += x;
    }
    return 0;
}

bool Przesun_auta(T_s t_s[], M_s m_s[], D_p& d_p, Boc& boc) {
    //Przesuwanie fizycznie samochody
    for (int i = 0; i < d_p.wysokosc_mapy; i++) {
        if (m_s[i].pasy == 0) {
            //Time interval between cars
            if (m_s[i].czekaj > 0) {
                m_s[i].czekaj--;
            }
            //Wybieram jakiego typu auto znajduje sie na tej lini i czy jego pozycja była zmieniona
            else if (t_s[m_s[i].nr_auta].czy_zmiana_pozycji == 1 and t_s[m_s[i].nr_auta].przyjacielski == 1) { //Przyjacielskie
                if (Jazda_na_aucie(t_s, m_s, d_p, i, boc) == 1) {
                    return 1;
                }
            }
            else if (t_s[m_s[i].nr_auta].czy_zmiana_pozycji == 1 and t_s[m_s[i].nr_auta].zatrzymujacy == 1 and d_p.y_zaba != i) { //Wrogie zatrzymujace sie
                Narysuj_auto(m_s, d_p, i, t_s, boc);
            }
            else if (t_s[m_s[i].nr_auta].czy_zmiana_pozycji == 1 and t_s[m_s[i].nr_auta].zatrzymujacy == 0) { // Wrogie nie zatrzymujace sie
                Narysuj_auto(m_s, d_p, i, t_s, boc);
            }
        }
    }
    return 0;
}

bool Auta(T_s t_s[], M_s m_s[], D_p& d_p, Boc& boc, bool help_button_zmiana) {
    Przesun_t_s(t_s, d_p);

    if (Przesun_auta(t_s, m_s, d_p, boc) == 1 or Kolizja_auto_zaba(d_p.y_zaba, d_p.x_zaba, d_p) == 1) {
        return 1;
    }

    if (d_p.help_button != help_button_zmiana) {
        zmien_kolor_p(d_p, m_s, t_s);
    }

    if (d_p.czyna == 1 and d_p.help_button == 0) {
        return 1;
    }

    Resetuj_zmiane_pozycji(t_s, d_p);

    return 0;
}


/////////////////////////////////////////////////////////////
///////////////////////////WEJŚCIE///////////////////////////
/////////////////////////////////////////////////////////////

bool WSAD(D_p& d_p, char znak_tlo, char znak) {
    int x = 0, y = 0;

    if (znak == 'w' and d_p.y_zaba > 0) {
        x = 0;
        y = -1;
    }
    else if (znak == 'a' and d_p.x_zaba > 0) {
        x = -1;
        y = 0;
    }
    else if (znak == 'd' and d_p.x_zaba < d_p.szerokosc_mapy - 1) {
        x = 1;
        y = 0;
    }
    else if (znak == 's' and d_p.y_zaba < d_p.wysokosc_mapy - 1) {
        x = 0;
        y = 1;
    }

    char znak_static = mvinch(d_p.y_zaba + y, d_p.x_zaba + x);
    if (znak_static != '|') {
        d_p.czyna = 0;
        if (Kolizja_zaba_auto(d_p.y_zaba + y, d_p.x_zaba + x, d_p) == 1) {
            return 1;
        }
        Przesun(d_p.y_zaba, d_p.x_zaba, d_p.shape_zaba, znak_tlo, d_p, x, y);
        d_p.y_zaba += y;
        d_p.x_zaba += x;
    }
    return 0;
}

bool Wejscie(D_p& d_p, bool pasy) {
    char znak = getch();

    static clock_t lastTime = 0;

    if (timer(&lastTime, 5) == 1) {

        if (znak == ERR) {
            znak = d_p.zapisany_klawisz;
        }

        char znak_tlo = '.';
        if (pasy == 1) {
            znak_tlo = '-';
        }

        if (znak == ' ') {
            if (d_p.help_button == 0) {
                d_p.help_button = 1;
            }
            else {
                d_p.help_button = 0;
            }
        }

        if (d_p.czyna == 1) {
            znak_tlo = '+';
        }

        if (znak == 'q') {
            return 1;
        }

        if (znak == 'w' or znak == 's' or znak == 'a' or znak == 'd') {
            if (WSAD(d_p, znak_tlo, znak) == 1) {
                return 1;
            }
        }

        d_p.zapisany_klawisz = NULL;


    }
    else {
        if (znak != ERR) {
            d_p.zapisany_klawisz = znak;
        }
    }


    return 0;
}


/////////////////////////////////////////////////////////////
////////////////////////////BOCIAN///////////////////////////
/////////////////////////////////////////////////////////////

bool Ruch_boc (Boc& boc){
    static clock_t lastTime = 0;

    if (timer(&lastTime, boc.predkosc) == 1) {
        boc.za_ile_ruch = 0;
        return 1;
    }
    return 0;
}

void Bocian(Boc& boc, D_p d_p) {
    char bocian = mvinch(boc.y, boc.x );
    if (bocian != '~') {
        boc.znak_pod = bocian;
        Umiesc_obiekt(boc.y, boc.x, '~', d_p);
    }
   
    if (Ruch_boc(boc) == 1) {
        int x = 0, y = 0;
        if (boc.y > d_p.y_zaba) {//w
            y = -1;
        }
        if (boc.x > d_p.x_zaba) {//a
            x = -1;
        }
        if (boc.x < d_p.x_zaba) {//d
            x = 1;
        }
        if (boc.y < d_p.y_zaba) {//s
            y = 1;
        }
        char znak = boc.znak_pod;
        boc.znak_pod = mvinch(boc.y + y, boc.x + x);

        if (boc.znak_pod == d_p.shape_zaba) {
            if (d_p.czyna == 1) {
                boc.znak_pod = '+';
            }
            else {
                boc.znak_pod = '-';
            }
        }

        Przesun(boc.y, boc.x, '~', znak, d_p, x, y);

        boc.y += y;
        boc.x += x;
    }
}


/////////////////////////////////////////////////////////////
/////////////////////////////LVL/////////////////////////////
/////////////////////////////////////////////////////////////

//lvl1 - Auta przyjacielskie bez zatrzymujacych sie, bez bociana
void lvl1(T_s t_s[], D_p d_p) {
    for (int i = 0; i < d_p.ilosc_samochodow; i++) {
        t_s[i].przyjacielski = 1;
        t_s[i].zatrzymujacy = 0;
    }
}

//lvl2 - Auta przyjacielskie i wrogie zatrzymujace sie bez bociana

//lvl3 - Auta przyjacielskie i wrogie zatrzymujace sie z bocianem - KLASYCZEK wszystkie opcje

//lvl4 - Auta wrogie bez zatrzymujacych sie z bocianem 
void lvl4(T_s t_s[], D_p d_p) {
    for (int i = 0; i < d_p.ilosc_samochodow; i++) {
        t_s[i].przyjacielski = 0;
        t_s[i].zatrzymujacy = 0;
    }
}

bool Level(T_s t_s[], Boc& boc, D_p d_p, int* lvl) {
    Kolor();
    int miejsce = 0;
    Wyswietl_ekran_leveli(miejsce);

    char znak = ' ';
    noecho();

    while (true) {
        znak = getch();

        if (znak == 'q') {
            return 0;
        }

        if (znak == 'w' and miejsce > 0) {
            Przesun(miejsce, 0, '>', ' ', d_p, 0, -1);
            miejsce--;
        }
        else if (znak == 's' and miejsce < 3) {
            Przesun(miejsce, 0, '>', ' ', d_p, 0, 1);
            miejsce++;
        }
        else if (znak == '\n') {
            if (miejsce == 0) {
                lvl1(t_s, d_p);
                *lvl = 1;
                boc.czas = d_p.czas + 1;
                return 1;
            }
            else if (miejsce == 1) {
                *lvl = 2;
                boc.czas = d_p.czas + 1;
                return 1;
            }
            else if (miejsce == 2) {
                *lvl = 3;
                return 1;
            }
            else if (miejsce == 3) {
                *lvl = 4;
                lvl4(t_s, d_p);
                return 1;
            }
        }
    }
}


/////////////////////////////////////////////////////////////
//////////////////////////MAIN LOOPS/////////////////////////
/////////////////////////////////////////////////////////////

void Gameloop(T_s t_s[], M_s m_s[], D_p& d_p, Boc& boc, int lvl) {
    int start_time;
    start_timer(&start_time);
    int remaining_time = d_p.czas;
    bool wygrana = 1;
    int max_y_zaba = d_p.wysokosc_mapy;

    nodelay(stdscr, TRUE);

    while (d_p.y_zaba != 0 and remaining_time > 0) {
        bool help_button_zmiana = d_p.help_button;

        if (d_p.czas - remaining_time > boc.czas) {
            Bocian(boc, d_p);
        }

        if (Wejscie(d_p, m_s[d_p.y_zaba].pasy) == 1 or Auta(t_s, m_s, d_p, boc, help_button_zmiana)) {
            wygrana = 0;
            break;
        }

        if (d_p.help_button == 1) {
            Aktualizuj_czas(&remaining_time, &start_time, 2);
        }
        else {
            Aktualizuj_czas(&remaining_time, &start_time, 1);
        }

        mvprintw(0, d_p.szerokosc_mapy + 2, "Time left:");
        mvprintw(1, d_p.szerokosc_mapy + 2, "%d seconds", remaining_time);

        if (max_y_zaba > d_p.y_zaba) {
            max_y_zaba = d_p.y_zaba;
        }
    }

    nodelay(stdscr, FALSE);

    if (remaining_time <= 0) {
        wygrana = 0;
    }

    Ekran_koncowy(wygrana, remaining_time + (d_p.wysokosc_mapy - max_y_zaba - 1) * 100, remaining_time, lvl);
}

void Gra(D_p d_p) {

    srand(time(0));
    d_p.seed = rand() % 100000;
    
    T_s* t_s = new T_s[d_p.ilosc_samochodow];
    T_s_generowanie(t_s, d_p);

    M_s* m_s = new M_s[d_p.wysokosc_mapy];
    M_s_generowanie(m_s, d_p);

    Boc boc = Load_Boc(d_p);
    //Zobacz_struktury(T_s, M_s, d_p);
    int lvl;
    if (Level(t_s, boc, d_p, &lvl) == 1) {
        Wyswietl_plansze(m_s, d_p, t_s);
        Gameloop(t_s, m_s, d_p, boc, lvl);
    }
}

void Ekran_glowny(){
    D_p d_p = Load_D_p();

    Kolor();
    int miejsce = 0;
    Wyswietl_ekran_glowny(miejsce);

    char znak = ' ';
    noecho();

    while (znak != 'q') {
        znak = getch();

        if (znak == 'w' and miejsce > 0) {
            Przesun(miejsce, 0, '>', ' ', d_p, 0, -1);
            miejsce--;
        } else if (znak == 's' and miejsce < 2) {
            Przesun(miejsce, 0, '>', ' ', d_p, 0, 1);
            miejsce++;
        } else if (znak == '\n') {
            if (miejsce == 0) {
                Gra(d_p);
                Wyswietl_ekran_glowny(miejsce);
            } else if (miejsce == 1){
                int znak_u = 'a';
                Wyswietl_Ustawienia(d_p);
                while (znak_u != 'q') {
                    znak_u = getch();
                }
                Wyswietl_ekran_glowny(miejsce);
            }
            else if (miejsce == 2) {
                int znak_u = 'a';
                show_stats("stats.txt");
                while (znak_u != 'q') {
                    znak_u = getch();
                }
                Wyswietl_ekran_glowny(miejsce);
            }
        }
    }
}

int main() {
    initscr();
    Ekran_glowny();
    endwin();
  
    return 0;
}
