#include <limits.h>
#include <stdio.h>

void inicjalizuj_tablice_ascii(char ascii[256])
{
    int i;
    for (i = 0; i < 256; ++i) {
        ascii[i] = (char)i;
    }
}

int int_na_napis(int liczba, char *bufor, size_t rozmiar_bufora, const char ascii[256])
{
    unsigned long n;
    char odwrocony[32];
    int idx = 0;
    int pos = 0;
    int ujemna = 0;

    if (bufor == NULL || rozmiar_bufora == 0 || ascii == NULL) {
        return 0;
    }

    if (liczba == 0) {
        if (rozmiar_bufora < 2) {
            return 0;
        }
        bufor[0] = ascii[48];
        bufor[1] = '\0';
        return 1;
    }

    if (liczba < 0) {
        ujemna = 1;
        n = (unsigned long)(-(liczba + 1)) + 1;
    } else {
        n = (unsigned long)liczba;
    }

    while (n > 0) {
        int cyfra = (int)(n % 10);
        odwrocony[idx++] = ascii[48 + cyfra];
        n /= 10;
    }

    if (ujemna) {
        odwrocony[idx++] = ascii[45];
    }

    if ((size_t)idx + 1 > rozmiar_bufora) {
        return 0;
    }

    while (idx > 0) {
        --idx;
        bufor[pos++] = odwrocony[idx];
    }
    bufor[pos] = '\0';

    return 1;
}

int main(void)
{
    char ascii[256];
    char napis[32];
    int liczba;

    inicjalizuj_tablice_ascii(ascii);

    printf("podaj liczbe calkowita: ");
    if (scanf("%d", &liczba) != 1) {
        printf("to nie jest liczba calkowita\n");
        return 1;
    }

    printf("liczba jako lancuch znakow: ");
    if (int_na_napis(liczba, napis, sizeof(napis), ascii)) {
        printf("%s\n", napis);
    } else {
        printf("Bufor za maly\n");
    }

    return 0;
}