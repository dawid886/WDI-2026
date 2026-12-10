#include <stdio.h>
#include <stdlib.h>

#define MAX 6

void czysc_bufor(void)
{
    int c;

    while ((c = getchar()) != '\n' && c != EOF)
        ;
    if (c == EOF)
        exit(1);
}

int wczytaj_liczbe(const char *komunikat, int min, int max)
{
    int x;

    do {
        printf("%s (od %d do %d): ", komunikat, min, max);
        if (scanf("%d", &x) != 1) {
            czysc_bufor();
            x = min - 1;
        }
    } while (x < min || x > max);

    return x;
}

void wczytaj_rozmiar(int *w, int *k)
{
    *w = wczytaj_liczbe("Podaj liczbe wierszy", 1, MAX);
    *k = wczytaj_liczbe("Podaj liczbe kolumn", 1, MAX);
}

void wczytaj_macierz(int m[MAX][MAX], int w, int k)
{
    int i, j;

    printf("\nPodaj wartosci macierzy %dx%d:\n", w, k);
    for (i = 0; i < w; i++) {
        for (j = 0; j < k; j++) {
            printf("m[%d][%d] = ", i, j);
            while (scanf("%d", &m[i][j]) != 1) {
                czysc_bufor();
                printf("Blad! m[%d][%d] = ", i, j);
            }
        }
    }
}

void wyswietl_macierz(int m[MAX][MAX], int w, int k)
{
    int i, j;

    printf("\nMacierz %dx%d:\n\n", w, k);
    for (i = 0; i < w; i++) {
        for (j = 0; j < k; j++) {
            printf("%8d", m[i][j]);
        }
        printf("\n");
    }
}

int mnoz_macierze(int a[MAX][MAX], int wa, int ka,
                  int b[MAX][MAX], int wb, int kb,
                  int c[MAX][MAX])
{
    int i, j, n;

    if (ka != wb)
        return -1;

    for (i = 0; i < wa; i++) {
        for (j = 0; j < kb; j++) {
            c[i][j] = 0;
            for (n = 0; n < ka; n++)
                c[i][j] += a[i][n] * b[n][j];
        }
    }
    return 0;
}

int main(void)
{
    int a[MAX][MAX], b[MAX][MAX], c[MAX][MAX];
    int wa, ka, wb, kb;

    printf("--- Macierz A ---\n");
    wczytaj_rozmiar(&wa, &ka);
    wczytaj_macierz(a, wa, ka);

    printf("\n--- Macierz B ---\n");
    wczytaj_rozmiar(&wb, &kb);
    wczytaj_macierz(b, wb, kb);

    wyswietl_macierz(a, wa, ka);
    wyswietl_macierz(b, wb, kb);

    if (mnoz_macierze(a, wa, ka, b, wb, kb, c) == 0) {
        printf("\n--- Wynik A * B ---");
        wyswietl_macierz(c, wa, kb);
    } else {
        printf("\nBlad: liczba kolumn A musi byc rowna liczbie wierszy B.\n");
    }

    return 0;
}
