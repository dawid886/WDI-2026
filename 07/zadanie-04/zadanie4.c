#include <stdio.h>

int main(void) {
    int n, cel;
    printf("Podaj liczbe osob i numer osoby do pozostania: ");
    if (scanf("%d %d", &n, &cel) != 2) return 1;

    for (int k = 1; k <= n; k++) {
        int osoby[30];
        int kolej[30];          
        int ile = n;            
        int odp = 0;            
        int poz = 0;            

        for (int i = 0; i < n; i++) osoby[i] = i + 1;

        while (ile > 1) {
            int idx = (poz + k - 1) % ile;

            kolej[odp++] = osoby[idx];

            for (int j = idx; j < ile - 1; j++)
                osoby[j] = osoby[j + 1];
            ile--;

            poz = idx % ile;
        }

        if (osoby[0] == cel) {
            printf("Krok: %d\n", k);
            printf("Odpadaja:");
            for (int i = 0; i < odp; i++) printf(" %d", kolej[i]);
            printf("\n");
            printf("Pozostaje: %d\n", osoby[0]);
            return 0;
        }
    }

    printf("brak\n");
    return 0;
}