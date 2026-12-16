#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    srand((unsigned int)time(NULL));
    int wylosowana = rand() % 10000;

    char kod[5];
    snprintf(kod, sizeof(kod), "%04d", wylosowana);

    char proba[16];
    int licznik_prob = 0;

    printf("Odgadnij czterocyfrowy kod sejfu (np. 0037).\n");

    while (1) {
        if (scanf("%15s", proba) != 1) {
            break;
        }

        licznik_prob++;

        int x = 0; 
        int y = 0; 

        int uzyte_kod[4] = {0, 0, 0, 0};
        int uzyte_proba[4] = {0, 0, 0, 0};

        for (int i = 0; i < 4; i++) {
            if (proba[i] == kod[i]) {
                x++;
                uzyte_kod[i] = 1;
                uzyte_proba[i] = 1;
            }
        }

        for (int i = 0; i < 4; i++) {
            if (uzyte_proba[i]) {
                continue;
            }
            for (int j = 0; j < 4; j++) {
                if (!uzyte_kod[j] && proba[i] == kod[j]) {
                    y++;
                    uzyte_kod[j] = 1;
                    break;
                }
            }
        }

        printf("%d | %d\n", x, y);

        if (x == 4) {
            printf("Wygrana w %d probach!\n", licznik_prob);
            break;
        }
    }

    return 0;
}