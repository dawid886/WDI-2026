#include <stdio.h>

int main(void) {
    int masa;
    if (scanf("%d", &masa) != 1 || masa < 1 || masa > 40) {
        printf("Podaj liczbe calkowita z zakresu 1-40.\n");
        return 1;
    }

    int odwazniki[4] = {1, 3, 9, 27};
    int stan[4] = {0, 0, 0, 0}; 
    int temp = masa;
    int uzyte = 0;

    for (int i = 0; i < 4; i++) {
        int reszta = temp % 3;
        temp /= 3;

        if (reszta == 1) {
            stan[i] = 1;  
            uzyte++;
        } else if (reszta == 2) {
            stan[i] = -1; 
            temp += 1;    
            uzyte++;
        }
    }

    printf("Lewa: ");
    int pierwszy = 1;
    for (int i = 0; i < 4; i++) {
        if (stan[i] == -1) {
            if (!pierwszy) {
                printf(", ");
            }
            printf("%d", odwazniki[i]);
            pierwszy = 0;
        }
    }
    if (pierwszy) {
        printf("brak");
    }
    printf("\n");

    printf("Prawa: ");
    pierwszy = 1;
    for (int i = 0; i < 4; i++) {
        if (stan[i] == 1) {
            if (!pierwszy) {
                printf(", ");
            }
            printf("%d", odwazniki[i]);
            pierwszy = 0;
        }
    }
    if (pierwszy) {
        printf("brak");
    }
    printf("\n");

    printf("Liczba odwaznikow: %d\n", uzyte);

    return 0;
}