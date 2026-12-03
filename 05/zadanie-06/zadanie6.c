#include <stdio.h>

#define N 4

int main(void)
{
    int tab[N][N];
    int i, j, k, tmp;

    printf("Podaj wartosci do tablicy %dx%d:\n", N, N);
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("tab[%d][%d] = ", i, j);
            scanf("%d", &tab[i][j]);
        }
    }

    for (i = 0; i < N; i++) {
        for (j = 0; j < N - 1; j++) {
            for (k = 0; k < N - 1 - j; k++) {
                if (tab[i][k] > tab[i][k + 1]) {
                    tmp = tab[i][k];
                    tab[i][k] = tab[i][k + 1];
                    tab[i][k + 1] = tmp;
                }
            }
        }
    }

    printf("\nTablica po posortowaniu wierszy:\n\n");
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%4d", tab[i][j]);
        }
        printf("\n");
    }

    return 0;
}