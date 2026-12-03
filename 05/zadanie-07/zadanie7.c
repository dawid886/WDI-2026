#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10

int main(void)
{
    int tab[N][N][N];
    int w, i, j;

    srand((unsigned int)time(NULL));

    for (w = 0; w < N; w++) {
        for (i = 0; i < N; i++) {
            for (j = 0; j < N; j++) {
                tab[w][i][j] = rand() % 10;
            }
        }
    }

    for (w = 0; w < N; w++) {
        printf("Warstwa %d:\n\n", w + 1);
        for (i = 0; i < N; i++) {
            printf("|");
            for (j = 0; j < N; j++) {
                printf(" %d |", tab[w][i][j]);
            }
            printf("\n");
        }
        printf("\n");
    }

    return 0;
}