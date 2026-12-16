#include <stdio.h>

int n, polowa, suma_polowa;
int a[13];
int wybrane[13];   

int szukaj(int idx, int ile, int suma) {
    if (ile == polowa)
        return suma == suma_polowa;

    for (int i = idx + 1; i <= n; i++) {
        if (n - i + 1 < polowa - ile) break;
        wybrane[ile] = i;
        if (szukaj(i, ile + 1, suma + a[i])) return 1;
    }
    return 0;
}

int main(void) {

    printf("Podaj parzysta liczbe elementow n (od 2 do 12): ");
    if (scanf("%d", &n) != 1) return 1;

    printf("Podaj %d liczb calkowitych z zakresu 1-30 (oddzielone spacjami): ", n);
    int razem = 0;
    for (int i = 1; i <= n; i++) {
        scanf("%d", &a[i]);
        razem += a[i];
    }

    printf("\nSuma wszystkich elementow: %d\n", razem);
    if (razem % 2 != 0) {
        printf("Suma jest nieparzysta, wiec podzial jest niemozliwy.\n");
        printf("Wynik: ");
        printf("brak\n");
        return 0;
    }

    polowa = n / 2;
    suma_polowa = razem / 2;

    wybrane[0] = 1;         
    printf("Wynik (indeksy pierwszej grupy): ");            
    if (szukaj(1, 1, a[1])) {
        for (int i = 0; i < polowa; i++) {
            if (i > 0) printf(" ");
            printf("%d", wybrane[i]);
        }
        printf("\n");
    } else {
        printf("brak\n");
    }
    return 0;
}