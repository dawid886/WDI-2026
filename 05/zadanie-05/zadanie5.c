#include <stdio.h>

#define N 4

int main(void)
{
    int tab[N][N];
    int i, j;

    printf("Podaj wartosci do tablicy %dx%d:\n", N, N);
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("tab[%d][%d] = ", i, j);
            scanf("%d", &tab[i][j]);
        }
    }

    printf("\nZawartosc tablicy:\n\n");
    for (i = 0; i < N; i++) {
        
        for (j = 0; j < N; j++) {
            printf(" %4d ", tab[i][j]);
        }
        printf("\n");
    }

    return 0;
}