#include <limits.h>
#include <stdio.h>

int odwroc_liczbe(int liczba, int *odwrocona)
{
    int znak = 1;
    unsigned long n;
    unsigned long rev = 0;
    unsigned long limit;

    if (odwrocona == NULL) {
        return -1;
    }

    if (liczba < 0) {
        znak = -1;
        n = (unsigned long)(-(liczba + 1)) + 1;
        limit = (unsigned long)INT_MAX + 1;
    } else {
        n = (unsigned long)liczba;
        limit = (unsigned long)INT_MAX;
    }

    while (n > 0) {
        unsigned long cyfra = n % 10;

        if (rev > (limit - cyfra) / 10) {
            return -1;
        }

        rev = rev * 10 + cyfra;
        n = n / 10;
    }

    if (znak == -1) {
        if (rev == (unsigned long)INT_MAX + 1) {
            *odwrocona = INT_MIN;
        } else {
            *odwrocona = -(int)rev;
        }
    } else {
        *odwrocona = (int)rev;
    }

    return 1;
}

int main(void)
{
    int liczba = 0;
    int wynik = 0;

    printf("podaj liczbe: ");
    if (scanf("%d", &liczba) != 1) {
        printf("to nie jest liczba\n");
        return 1;
    }

    printf("liczba jako lancuch znakow: ");
    if (odwroc_liczbe(liczba, &wynik) == 1) {
        printf("%d\n", wynik);
    } else {
        printf("Przepelnienie\n");
    }

    return 0;
}