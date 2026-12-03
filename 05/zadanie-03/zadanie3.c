#include <stdio.h>

static int suma_i_iloczyn_cyfr(int liczba, long *suma, long *iloczyn)
{
    unsigned long n;
    long s = 0;
    long p = 1;

    if (suma == NULL || iloczyn == NULL) {
        return 0;
    }

    if (liczba == 0) {
        *suma = 0;
        *iloczyn = 0;
        return 1;
    }

    if (liczba < 0) {
        n = (unsigned long)(-(liczba + 1)) + 1;
    } else {
        n = (unsigned long)liczba;
    }

    while (n > 0) {
        long cyfra = (long)(n % 10);
        s += cyfra;
        p *= cyfra;
        n /= 10;
    }

    *suma = s;
    *iloczyn = p;
    return 1;
}

int main(void)
{
    int liczba;
    long suma = 0;
    long iloczyn = 1;
    int warunek_i;
    int warunek_ii;

    printf("podaj liczbe a ja sprawdze:I: suma jej cyfr jest rowna tej liczbie, lub warunek II: iloczyn jej cyfr jest rowny tej liczbie\n");


    if (scanf("%d", &liczba) != 1) {
        printf("to nie jest liczba calkowita\n");
        return 1;
    }

    if (!suma_i_iloczyn_cyfr(liczba, &suma, &iloczyn)) {
        printf("blad\n");
        return 1;
    }

    warunek_i = (suma == (long)liczba) ? 1 : 0;
    warunek_ii = (iloczyn == (long)liczba) ? 1 : 0;


    if (warunek_i && warunek_ii) {
        printf("spelnia oba warunki (I i II)\n");
    } else if (warunek_i) {
        printf("spelnia warunek I (suma cyfr == liczba)\n");
    } else if (warunek_ii) {
        printf("spelnia warunek II (iloczyn cyfr == liczba)\n");
    } else {
        printf("nie spelnia zadnego warunku\n");
    }

    return 0;
}