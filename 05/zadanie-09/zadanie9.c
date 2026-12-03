#include <stdio.h>

#define MAX 6

int wczytaj_liczbe(const char *komunikat, int min, int max)
{
    int x;

    do {
        printf("%s (%d-%d): ", komunikat, min, max);
        if (scanf("%d", &x) != 1) {
            while (getchar() != '\n')
                ;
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
            scanf("%d", &m[i][j]);
        }
    }
}

void wyswietl_macierz(int m[MAX][MAX], int w, int k)
{
    int i, j;

    printf("\nMacierz %dx%d:\n\n", w, k);
    for (i = 0; i < w; i++) {
        for (j = 0; j < k; j++) {
            printf("%4d", m[i][j]);
        }
        printf("\n");
    }
}

int main(void)
{
    int m[MAX][MAX];
    int w, k;

    wczytaj_rozmiar(&w, &k);
    wczytaj_macierz(m, w, k);
    wyswietl_macierz(m, w, k);

    return 0;
}