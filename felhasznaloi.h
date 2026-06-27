#ifndef FELHASZNALOI_H
#define FELHASZNALOI_H

#include "naplo.h"

/* Felhasználói interakcióra kifejlesztett függvények deklarációi */
int napok_honapban(int honap, int ev);
void beolvas_sor(char *sor, int meret);
void urit_bemenet();
void beolvas_esemeny(Esemeny *e);
void uj_esemeny_felhasznaloi(Esemeny ***naplo, int *esemenyekszama);
void modosit_esemeny_felhasznaloi(Esemeny **naplo, int esemenyekszama);
void torol_esemeny_felhasznaloi(Esemeny ***naplo, int *esemenyekszama);
void keres_nev_felhasznaloi(Esemeny **naplo, int esemenyekszama);
void listaz_nap_felhasznaloi(Esemeny **naplo, int esemenyekszama);
void listaz_het_felhasznaloi(Esemeny **naplo, int esemenyekszama);
void listaz_honap_felhasznaloi(Esemeny **naplo, int esemenyekszama);
void betolt_fajlbol_felhasznaloi(Esemeny ***naplo, int *esemenyekszama);
void mentes_fajlba_felhasznaloi(Esemeny **naplo, int esemenyekszama);

#endif // FELHASZNALOI_H
