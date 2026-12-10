#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PILKARZY 20
#define MAX_DRUZYN 4
#define MAX_W_DRUZYNIE 5
#define MAX_MECZOW 6
#define DL 40
#define DL_POWODU 80

/* ===== Etapy 1, 2, 5, 6: typy ===== */
enum kategoria { TRAMPKARZ, JUNIOR, SENIOR };
enum stan_meczu { ZAPLANOWANY, ROZEGRANY, ODWOLANY };
enum rezultat { WYGRANA, PRZEGRANA, REMIS };

struct pilkarz {
    char imie[DL], nazwisko[DL];
    int wiek;
    enum kategoria kat;
    int zajety;                       /* 1 = miejsce w tablicy uzyte */
};

struct druzyna {
    char nazwa[DL];
    enum kategoria kat;
    int sklad[MAX_W_DRUZYNIE];        
    int liczba;
};

struct mecz {
    int d1, d2;                       
    enum stan_meczu stan;
    union {
        struct { int g1, g2; } wynik; 
        char powod[DL_POWODU];        
    } dane;
};

struct liga {
    int istnieje;
    enum kategoria kat;
    int druzyny[MAX_DRUZYN];
    int liczba_druzyn;
    struct mecz mecze[MAX_MECZOW];
    int liczba_meczow;
};

struct pilkarz pilkarze[MAX_PILKARZY];
struct druzyna druzyny[MAX_DRUZYN];
int liczba_druzyn = 0;
struct liga liga;

void czytaj_tekst(const char *pytanie, char *bufor, int rozmiar)
{
    int c;
    do {
        printf("%s: ", pytanie);
        if (fgets(bufor, rozmiar, stdin) == NULL)
            exit(0);
        if (strchr(bufor, '\n') == NULL)
            while ((c = getchar()) != '\n' && c != EOF)
                ;
        bufor[strcspn(bufor, "\n")] = '\0';
    } while (bufor[0] == '\0');
}

int czytaj_liczbe(const char *pytanie, int min, int max)
{
    char linia[32], smiec;
    int x;
    while (1) {
        printf("(%d-%d) ", min, max);
        czytaj_tekst(pytanie, linia, sizeof linia);
        if (sscanf(linia, "%d %c", &x, &smiec) == 1 && x >= min && x <= max)
            return x;
        printf("Niepoprawna wartosc.\n");
    }
}

enum kategoria kategoria_wieku(int wiek)
{
    if (wiek <= 14) return TRAMPKARZ;
    if (wiek <= 18) return JUNIOR;
    return SENIOR;
}

const char *nazwa_kategorii(enum kategoria k)
{
    const char *nazwy[] = { "TRAMPKARZ", "JUNIOR", "SENIOR" };
    return nazwy[k];
}

void wypisz_pilkarza(const struct pilkarz *p)
{
    printf("%s %s, wiek %d, %s\n", p->imie, p->nazwisko, p->wiek,
           nazwa_kategorii(p->kat));
}

int druzyna_pilkarza(int p)
{
    int i, j;
    for (i = 0; i < liczba_druzyn; i++)
        for (j = 0; j < druzyny[i].liczba; j++)
            if (druzyny[i].sklad[j] == p)
                return i;
    return -1;
}

int wybierz_pilkarza(void)
{
    int i, n, ile = 0;
    for (i = 0; i < MAX_PILKARZY; i++)
        if (pilkarze[i].zajety) {
            printf("%2d. ", i + 1);
            wypisz_pilkarza(&pilkarze[i]);
            ile++;
        }
    if (ile == 0) {
        printf("Brak pilkarzy.\n");
        return -1;
    }
    n = czytaj_liczbe("Numer pilkarza", 1, MAX_PILKARZY) - 1;
    if (!pilkarze[n].zajety) {
        printf("Nie ma takiego pilkarza.\n");
        return -1;
    }
    return n;
}

int wybierz_druzyne(void)
{
    int i;
    if (liczba_druzyn == 0) {
        printf("Brak druzyn.\n");
        return -1;
    }
    for (i = 0; i < liczba_druzyn; i++)
        printf("%d. %s (%s, %d/%d)\n", i + 1, druzyny[i].nazwa,
               nazwa_kategorii(druzyny[i].kat), druzyny[i].liczba,
               MAX_W_DRUZYNIE);
    return czytaj_liczbe("Numer druzyny", 1, liczba_druzyn) - 1;
}

/* ===== Etap 3: pilkarze ===== */
void wczytaj_dane_pilkarza(struct pilkarz *p)
{
    czytaj_tekst("Imie", p->imie, DL);
    czytaj_tekst("Nazwisko", p->nazwisko, DL);
    p->wiek = czytaj_liczbe("Wiek", 10, 99);
    p->kat = kategoria_wieku(p->wiek);
    p->zajety = 1;
}

void dodaj_pilkarza(void)
{
    int i;
    for (i = 0; i < MAX_PILKARZY; i++)
        if (!pilkarze[i].zajety) {
            wczytaj_dane_pilkarza(&pilkarze[i]);
            printf("Dodano jako nr %d.\n", i + 1);
            return;
        }
    printf("Limit pilkarzy osiagniety.\n");
}

void edytuj_pilkarza(void)
{
    struct pilkarz nowy;
    int p = wybierz_pilkarza(), d;
    if (p < 0) return;
    wczytaj_dane_pilkarza(&nowy);
    d = druzyna_pilkarza(p);
    if (d >= 0 && nowy.kat != druzyny[d].kat) {
        printf("Zmiana odrzucona: kategoria niezgodna z druzyna.\n");
        return;
    }
    pilkarze[p] = nowy;
    printf("Zapisano.\n");
}

void usun_pilkarza(void)
{
    int p = wybierz_pilkarza();
    if (p < 0) return;
    if (druzyna_pilkarza(p) >= 0) {
        printf("Najpierw usun pilkarza z druzyny.\n");
        return;
    }
    pilkarze[p].zajety = 0;
    printf("Usunieto.\n");
}

void utworz_druzyne(void)
{
    struct druzyna *d;
    if (liczba_druzyn == MAX_DRUZYN) {
        printf("Limit druzyn osiagniety.\n");
        return;
    }
    d = &druzyny[liczba_druzyn];
    czytaj_tekst("Nazwa druzyny", d->nazwa, DL);
    printf("0 - TRAMPKARZ, 1 - JUNIOR, 2 - SENIOR\n");
    d->kat = (enum kategoria)czytaj_liczbe("Kategoria", 0, 2);
    d->liczba = 0;
    liczba_druzyn++;
    printf("Utworzono druzyne.\n");
}

void dopisz_do_druzyny(void)
{
    int d = wybierz_druzyne(), p;
    if (d < 0) return;
    if (druzyny[d].liczba == MAX_W_DRUZYNIE) {
        printf("Druzyna jest pelna.\n");
        return;
    }
    p = wybierz_pilkarza();
    if (p < 0) return;
    if (druzyna_pilkarza(p) >= 0)
        printf("Pilkarz nalezy juz do druzyny.\n");
    else if (pilkarze[p].kat != druzyny[d].kat)
        printf("Niezgodna kategoria wiekowa.\n");
    else {
        druzyny[d].sklad[druzyny[d].liczba++] = p;
        printf("Dopisano.\n");
    }
}

void usun_z_druzyny(void)
{
    int p = wybierz_pilkarza(), d, i;
    if (p < 0) return;
    d = druzyna_pilkarza(p);
    if (d < 0) {
        printf("Pilkarz nie ma druzyny.\n");
        return;
    }
    for (i = 0; druzyny[d].sklad[i] != p; i++)
        ;
    druzyny[d].sklad[i] = druzyny[d].sklad[--druzyny[d].liczba];
    printf("Usunieto z druzyny.\n");
}

void utworz_lige(void)
{
    if (liga.istnieje) {
        printf("Liga juz istnieje.\n");
        return;
    }
    printf("0 - TRAMPKARZ, 1 - JUNIOR, 2 - SENIOR\n");
    liga.kat = (enum kategoria)czytaj_liczbe("Kategoria ligi", 0, 2);
    liga.istnieje = 1;
    printf("Utworzono lige.\n");
}

int w_lidze(int d)
{
    int i;
    for (i = 0; i < liga.liczba_druzyn; i++)
        if (liga.druzyny[i] == d)
            return 1;
    return 0;
}

void dodaj_do_ligi(void)
{
    int d;
    if (!liga.istnieje) {
        printf("Najpierw utworz lige.\n");
        return;
    }
    d = wybierz_druzyne();
    if (d < 0) return;
    if (druzyny[d].kat != liga.kat)
        printf("Niezgodna kategoria wiekowa.\n");
    else if (w_lidze(d))
        printf("Druzyna jest juz w lidze.\n");
    else {
        liga.druzyny[liga.liczba_druzyn++] = d;
        printf("Dodano do ligi.\n");
    }
}

int dodaj_mecz(int d1, int d2)
{
    int i;
    struct mecz *m;
    for (i = 0; i < liga.liczba_meczow; i++) {
        m = &liga.mecze[i];
        if ((m->d1 == d1 && m->d2 == d2) || (m->d1 == d2 && m->d2 == d1))
            return 0;
    }
    if (liga.liczba_meczow == MAX_MECZOW)
        return 0;
    m = &liga.mecze[liga.liczba_meczow++];
    m->d1 = d1;
    m->d2 = d2;
    m->stan = ZAPLANOWANY;
    return 1;
}

void utworz_mecz(void)
{
    int d1, d2;
    if (liga.liczba_druzyn < 2) {
        printf("W lidze musza byc co najmniej 2 druzyny.\n");
        return;
    }
    d1 = wybierz_druzyne();
    d2 = wybierz_druzyne();
    if (d1 == d2 || !w_lidze(d1) || !w_lidze(d2))
        printf("Wybierz dwie rozne druzyny z ligi.\n");
    else if (dodaj_mecz(d1, d2))
        printf("Utworzono mecz.\n");
    else
        printf("Mecz tej pary juz istnieje.\n");
}

void generuj_terminarz(void)
{
    int i, j, dodane = 0;
    struct mecz tmp;
    if (liga.liczba_druzyn < 2) {
        printf("W lidze musza byc co najmniej 2 druzyny.\n");
        return;
    }
    for (i = 0; i < liga.liczba_druzyn; i++)
        for (j = i + 1; j < liga.liczba_druzyn; j++)
            dodane += dodaj_mecz(liga.druzyny[i], liga.druzyny[j]);
    if (dodane == 0) {
        printf("Wszystkie mecze juz istnieja.\n");
        return;
    }
    /* tasowanie Fishera-Yatesa */
    for (i = liga.liczba_meczow - 1; i > 0; i--) {
        j = rand() % (i + 1);
        tmp = liga.mecze[i];
        liga.mecze[i] = liga.mecze[j];
        liga.mecze[j] = tmp;
    }
    printf("Dodano meczow: %d. Kolejnosc wylosowana.\n", dodane);
}

enum rezultat okresl_rezultat(int g1, int g2)
{
    if (g1 > g2) return WYGRANA;
    if (g1 < g2) return PRZEGRANA;
    return REMIS;
}

void wypisz_mecz(const struct mecz *m, const char *n1, const char *n2)
{
    const char *opisy[] = { "WYGRANA", "PRZEGRANA", "REMIS" };
    printf("%s - %s: ", n1, n2);
    switch (m->stan) {
    case ZAPLANOWANY:
        printf("zaplanowany\n");
        break;
    case ROZEGRANY:
        printf("%d:%d (%s: %s)\n", m->dane.wynik.g1, m->dane.wynik.g2, n1,
               opisy[okresl_rezultat(m->dane.wynik.g1, m->dane.wynik.g2)]);
        break;
    case ODWOLANY:
        printf("odwolany, powod: %s\n", m->dane.powod);
        break;
    }
}

void pokaz_terminarz(void)
{
    int i;
    if (liga.liczba_meczow == 0) {
        printf("Brak meczow.\n");
        return;
    }
    printf("\nTerminarz ligi %s:\n", nazwa_kategorii(liga.kat));
    for (i = 0; i < liga.liczba_meczow; i++) {
        printf("%d. ", i + 1);
        wypisz_mecz(&liga.mecze[i], druzyny[liga.mecze[i].d1].nazwa,
                    druzyny[liga.mecze[i].d2].nazwa);
    }
}

void rozstrzygnij_mecz(enum stan_meczu nowy)
{
    struct mecz *m;
    pokaz_terminarz();
    if (liga.liczba_meczow == 0) return;
    m = &liga.mecze[czytaj_liczbe("Numer meczu", 1, liga.liczba_meczow) - 1];
    if (m->stan != ZAPLANOWANY) {
        printf("Ten mecz ma juz stan koncowy.\n");
        return;
    }
    if (nowy == ROZEGRANY) {
        m->dane.wynik.g1 = czytaj_liczbe("Gole pierwszej druzyny", 0, 99);
        m->dane.wynik.g2 = czytaj_liczbe("Gole drugiej druzyny", 0, 99);
    } else {
        czytaj_tekst("Powod odwolania", m->dane.powod, DL_POWODU);
    }
    m->stan = nowy;
    wypisz_mecz(m, druzyny[m->d1].nazwa, druzyny[m->d2].nazwa);
}

void pokaz_sklady(void)
{
    int i, j;
    printf("\nPilkarze:\n");
    for (i = 0; i < MAX_PILKARZY; i++)
        if (pilkarze[i].zajety)
            wypisz_pilkarza(&pilkarze[i]);
    for (i = 0; i < liczba_druzyn; i++) {
        printf("\nDruzyna %s (%s):\n", druzyny[i].nazwa,
               nazwa_kategorii(druzyny[i].kat));
        for (j = 0; j < druzyny[i].liczba; j++)
            wypisz_pilkarza(&pilkarze[druzyny[i].sklad[j]]);
    }
}

void przyklady(void)
{
    struct pilkarz p = { "Jan", "Kowalski", 16, TRAMPKARZ, 1 };
    struct druzyna d = { "Orly", JUNIOR, { 0 }, 1 };
    struct mecz m1 = { 0, 1, ROZEGRANY, { { 2, 1 } } };
    struct mecz m2 = { 0, 1, ODWOLANY, { { 0, 0 } } };

    p.kat = kategoria_wieku(p.wiek);
    strcpy(m2.dane.powod, "ulewa");

    printf("=== Przyklady ===\nDruzyna %s (%s), zawodnik: ",
           d.nazwa, nazwa_kategorii(d.kat));
    wypisz_pilkarza(&p);
    wypisz_mecz(&m1, "Orly", "Sokoly");
    wypisz_mecz(&m2, "Orly", "Sokoly");
}

int main(void)
{
    srand((unsigned)time(NULL));
    przyklady();

    while (1) {
        printf("\n=== LIGA PILKARSKA ===\n"
               " 1. Dodaj pilkarza      2. Edytuj pilkarza\n"
               " 3. Usun pilkarza       4. Utworz druzyne\n"
               " 5. Dopisz do druzyny   6. Usun z druzyny\n"
               " 7. Utworz lige         8. Dodaj druzyne do ligi\n"
               " 9. Utworz mecz        10. Generuj terminarz\n"
               "11. Wpisz wynik        12. Odwolaj mecz\n"
               "13. Terminarz i wyniki 14. Pilkarze i druzyny\n"
               " 0. Koniec\n");
        switch (czytaj_liczbe("Opcja", 0, 14)) {
        case 0: return 0;
        case 1: dodaj_pilkarza(); break;
        case 2: edytuj_pilkarza(); break;
        case 3: usun_pilkarza(); break;
        case 4: utworz_druzyne(); break;
        case 5: dopisz_do_druzyny(); break;
        case 6: usun_z_druzyny(); break;
        case 7: utworz_lige(); break;
        case 8: dodaj_do_ligi(); break;
        case 9: utworz_mecz(); break;
        case 10: generuj_terminarz(); break;
        case 11: rozstrzygnij_mecz(ROZEGRANY); break;
        case 12: rozstrzygnij_mecz(ODWOLANY); break;
        case 13: pokaz_terminarz(); break;
        case 14: pokaz_sklady(); break;
        }
    }
}