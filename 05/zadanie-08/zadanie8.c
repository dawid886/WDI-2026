#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 3

int tab[N][N][N][N][N]; 

int wczytaj_indeks(const char *nazwa)
{
    int x;

    do {
        printf("Podaj %s (1-%d): ", nazwa, N);
        if (scanf("%d", &x) != 1) {
            while (getchar() != '\n')
                ;
            x = 0;
        }
    } while (x < 1 || x > N);

    return x - 1;
}

void losuj(void)
{
    int a, b, c, d, e;

    for (a = 0; a < N; a++)
        for (b = 0; b < N; b++)
            for (c = 0; c < N; c++)
                for (d = 0; d < N; d++)
                    for (e = 0; e < N; e++)
                        tab[a][b][c][d][e] = rand() % 10;
}

void wypisz_warstwe(int a, int b, int c, int d)
{
    int e;

    printf("|");
    for (e = 0; e < N; e++)
        printf(" %d |", tab[a][b][c][d][e]);
    printf("\n");
}

void wypisz_kostke(int a, int b, int c)
{
    int d;

    printf("Kostka %d:\n", c + 1);
    for (d = 0; d < N; d++)
        wypisz_warstwe(a, b, c, d);
    printf("\n");
}

void wypisz_zestaw(int a, int b)
{
    int c;

    printf("=== Zestaw %d ===\n\n", b + 1);
    for (c = 0; c < N; c++)
        wypisz_kostke(a, b, c);
}

void wypisz_zbior(int a)
{
    int b;

    printf("##### Zbior %d #####\n\n", a + 1);
    for (b = 0; b < N; b++)
        wypisz_zestaw(a, b);
}

void wyswietl(void)
{
    int poziom, a, b, c, d;

    printf("\nCo wyswietlic?\n");
    printf("1 - cala tablice\n");
    printf("2 - zbior\n");
    printf("3 - zestaw\n");
    printf("4 - kostke\n");
    printf("5 - warstwe\n");
    printf("Wybor: ");
    scanf("%d", &poziom);
    printf("\n");

    switch (poziom) {
    case 1:
        for (a = 0; a < N; a++)
            wypisz_zbior(a);
        break;
    case 2:
        a = wczytaj_indeks("ZBIOR");
        printf("\n");
        wypisz_zbior(a);
        break;
    case 3:
        a = wczytaj_indeks("ZBIOR");
        b = wczytaj_indeks("ZESTAW");
        printf("\n");
        wypisz_zestaw(a, b);
        break;
    case 4:
        a = wczytaj_indeks("ZBIOR");
        b = wczytaj_indeks("ZESTAW");
        c = wczytaj_indeks("KOSTKA");
        printf("\n");
        wypisz_kostke(a, b, c);
        break;
    case 5:
        a = wczytaj_indeks("ZBIOR");
        b = wczytaj_indeks("ZESTAW");
        c = wczytaj_indeks("KOSTKA");
        d = wczytaj_indeks("WARSTWA");
        printf("\n");
        wypisz_warstwe(a, b, c, d);
        printf("\n");
        break;
    default:
        printf("Nieprawidlowy wybor.\n");
    }
}

void edytuj(void)
{
    int poziom, a, b, c, d, e, x;

    printf("\nCo edytowac?\n");
    printf("1 - pojedyncza wartosc\n");
    printf("2 - cala warstwe (%d wartosci)\n", N);
    printf("3 - cala kostke (%d wartosci)\n", N * N);
    printf("Wybor: ");
    scanf("%d", &poziom);

    if (poziom < 1 || poziom > 3) {
        printf("Nieprawidlowy wybor.\n");
        return;
    }

    a = wczytaj_indeks("ZBIOR");
    b = wczytaj_indeks("ZESTAW");
    c = wczytaj_indeks("KOSTKA");

    if (poziom == 1) {
        d = wczytaj_indeks("WARSTWA");
        e = wczytaj_indeks("WIERSZ");
        printf("Aktualna wartosc: %d\n", tab[a][b][c][d][e]);
        printf("Nowa wartosc: ");
        scanf("%d", &x);
        tab[a][b][c][d][e] = x;
    } else if (poziom == 2) {
        d = wczytaj_indeks("WARSTWA");
        printf("Aktualna warstwa:\n");
        wypisz_warstwe(a, b, c, d);
        for (e = 0; e < N; e++) {
            printf("tab[%d][%d][%d][%d][%d] = ", a + 1, b + 1, c + 1, d + 1, e + 1);
            scanf("%d", &tab[a][b][c][d][e]);
        }
    } else {
        printf("Aktualna kostka:\n");
        wypisz_kostke(a, b, c);
        for (d = 0; d < N; d++) {
            for (e = 0; e < N; e++) {
                printf("tab[%d][%d][%d][%d][%d] = ", a + 1, b + 1, c + 1, d + 1, e + 1);
                scanf("%d", &tab[a][b][c][d][e]);
            }
        }
    }

    printf("\nZapisano zmiany.\n");
}

int main(void)
{
    int opcja;

    srand((unsigned int)time(NULL));
    losuj();

    do {
        printf("\n===== MENU =====\n");
        printf("1 - Wyswietl\n");
        printf("2 - Edytuj\n");
        printf("3 - Losuj tablice ponownie\n");
        printf("0 - Koniec\n");
        printf("Wybor: ");
        if (scanf("%d", &opcja) != 1) {
            while (getchar() != '\n')
                ;
            opcja = -1;
        }

        switch (opcja) {
        case 1:
            wyswietl();
            break;
        case 2:
            edytuj();
            break;
        case 3:
            losuj();
            printf("Tablica wylosowana ponownie.\n");
            break;
        case 0:
            printf("Koniec programu.\n");
            break;
        default:
            printf("Nieprawidlowa opcja.\n");
        }
    } while (opcja != 0);

    return 0;
}