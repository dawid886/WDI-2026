
#include <stdio.h>
#include <stdlib.h>
 
#define MIN -1000
#define MAX 1000
 
struct punkt {
    int x;
    int y;
};
 
int wczytaj_wspolrzedna(const char *nazwa)
{
    int x, wynik, c;
 
    while (1) {
        printf("%s (od %d do %d): ", nazwa, MIN, MAX);
        wynik = scanf("%d", &x);
        if (wynik == 1 && x >= MIN && x <= MAX)
            return x;
        if (wynik == EOF)
            exit(1);
 
        while ((c = getchar()) != '\n' && c != EOF)
            ;
        printf("Niepoprawna wartosc.\n");
    }
}
 
struct punkt wczytaj_punkt(int numer)
{
    struct punkt p;
 
    printf("Punkt %d:\n", numer);
    p.x = wczytaj_wspolrzedna("x");
    p.y = wczytaj_wspolrzedna("y");
    return p;
}
 
int odleglosc_miejska(struct punkt a, struct punkt b)
{
    return abs(a.x - b.x) + abs(a.y - b.y);
}
 
int main(void)
{
    struct punkt p1 = wczytaj_punkt(1);
    struct punkt p2 = wczytaj_punkt(2);
 
    printf("Odleglosc miejska: %d\n", odleglosc_miejska(p1, p2));
    return 0;
}