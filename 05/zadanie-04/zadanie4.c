#include <ctype.h>
#include <stdio.h>

static int czy_samogloska(char znak)
{
    int mala = tolower((unsigned char)znak);

    if (mala == 'a' || mala == 'e' || mala == 'i' || mala == 'o' || mala == 'u' || mala == 'y') {
        return 1;
    }

    return 0;
}

static int policz_samogloski(const char *slowo)
{
    int licznik = 0;
    size_t i = 0;

    if (slowo == NULL) {
        return 0;
    }

    while (slowo[i] != '\0') {
        if (czy_samogloska(slowo[i])) {
            ++licznik;
        }
        ++i;
    }

    return licznik;
}

int main(void)
{
    char slowo[21];
    int wynik;

    printf("podaj slowo(maks 20 znakow) a ja policze samogloski w tym slowie:");

    if (scanf("%20s", slowo) != 1) {
        printf("blad\n");
        return 1;
    }

    wynik = policz_samogloski(slowo);
    printf("%d\n", wynik);

    return 0;
}