#include <stdio.h>

#define ANZAHL_BUCHSTABEN 26

int main(void) {
    int iZaehler = 0;
    char cBuchstabe = 'A';

    printf("Buchstabe\tDez in ASCII-Tabelle\n");
    while (iZaehler < ANZAHL_BUCHSTABEN) {
        printf("%c\t\t%d\n", cBuchstabe, (int)cBuchstabe);
        iZaehler++;
        cBuchstabe++;
    }

    return 0;
}
