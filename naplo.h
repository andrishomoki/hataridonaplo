#ifndef NAPLO_H
#define NAPLO_H

/* Esemeny struktúra definíciója */
typedef struct{
    int ev, honap, nap;
    int ora, perc;
    char hely[100];
    char nev[100];
    char megjegyzes[200];
} Esemeny;

/* Események kezeléséhez szükséges függvénydeklarációk */
void uj_esemeny(Esemeny ***naplo, int *esemenyekszama, Esemeny *uj);
int modosit_esemeny(Esemeny **naplo, int esemenyekszama, const char *nev, const Esemeny *uj_adatok);
int torol_esemeny(Esemeny ***naplo, int *esemenyekszama, const char *nev);
Esemeny* keres_nev(Esemeny **naplo, int esemenyekszama, const char *nev);
int idorend(const void *a, const void *b);

#endif // NAPLO_H
