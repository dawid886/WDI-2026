#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    srand((unsigned int)time(NULL));
    int sekretna = rand() % 100 + 1;
    int propozycja;
    int proby = 0;

    printf("Zgadnij liczbe calkowita z przedzialu od 1 do 100.\n");

    while (1) {
        printf("Podaj liczbe: ");
        if (scanf("%d", &propozycja) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            printf("Niepoprawne wejscie. Podaj liczbe calkowita.\n");
            continue;
        }

        if (propozycja < 1 || propozycja > 100) {
            printf("Liczba poza zakresem (dozwolone 1-100).\n");
            continue;
        }

        proby++;

        if (propozycja < sekretna) {
            printf("wieksza\n");
        } else if (propozycja > sekretna) {
            printf("mniejsza\n");
        } else {
            printf("trafiono; liczba prob: %d\n", proby);
            break;
        }
    }

    return 0;
}


