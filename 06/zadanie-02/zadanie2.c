#include <stdio.h>

#define N 3

int main(void)
{
    int tablica[N][N];
    int i, j;

    printf("Podaj 9 liczb calkowitych:\n");
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("tablica[%d][%d] = ", i, j);
            if (scanf("%d", &tablica[i][j]) != 1) {
                printf("Blad: to nie jest liczba calkowita.\n");
                return 1;
            }
        }
    }

    printf("\nTranspozycja:\n");
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%6d", tablica[j][i]);
        }
        printf("\n");
    }

    return 0;
}
