#include <stdio.h>

#define MAX_ACCOUNTS 10
#define MAX_ZEICHEN 30
#define AKTIV 1
#define DEAKTIV 0
#define EINGABE_ENDE -1

struct Account {
    char sUserName[MAX_ZEICHEN];
    char sPassword[MAX_ZEICHEN];
    int iAccStat;
};

int main(void) {
    struct Account arrUserBase[MAX_ACCOUNTS];
    int iAccountCount = 0;

    printf("Bitte Accounts eingeben:\n\n");
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        int iStatus = 0;
        printf("Eingabe des %d. Accounts\n", i + 1);
        printf("Accountstatus (%d=deaktiv; %d=aktiv; %d=Eingabe beenden): ",
               DEAKTIV, AKTIV, EINGABE_ENDE);

        if (scanf("%d", &iStatus) != 1) {
            printf("Ungueltige Eingabe.\n");
            break;
        }

        if (iStatus == EINGABE_ENDE) {
            break;
        }

        if (iStatus != AKTIV && iStatus != DEAKTIV) {
            printf("Bitte nur %d, %d oder %d eingeben.\n\n", DEAKTIV, AKTIV, EINGABE_ENDE);
            i--;
            continue;
        }

        arrUserBase[i].iAccStat = iStatus;

        printf("Benutzername: ");
        if (scanf("%29s", arrUserBase[i].sUserName) != 1) {
            break;
        }

        printf("Passwort: ");
        if (scanf("%29s", arrUserBase[i].sPassword) != 1) {
            break;
        }

        iAccountCount++;
        printf("\n");
    }

    printf("\n--- Account-Datenbank ---\n");
    for (int i = 0; i < iAccountCount; i++) {
        printf("%d. Account: (Name=%s; Passwort=%s) ist %s\n",
               i + 1,
               arrUserBase[i].sUserName,
               arrUserBase[i].sPassword,
               (arrUserBase[i].iAccStat == AKTIV) ? "aktiv" : "deaktiv");
    }

    return 0;
}
