#ifndef FAJLKEZELES_H
#define FAJLKEZELES_H

#include "naplo.h"

/* Fájlkezelõ függvénydeklarációk */
void betolt_fajlbol(Esemeny ***naplo, int *esemenyekszama, const char *fajlnev);
void mentes_fajlba(Esemeny **naplo, int esemenyekszama, const char *fajlnev);

#endif // FAJLKEZELES_H
