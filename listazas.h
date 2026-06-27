#ifndef LISTAZAS_H
#define LISTAZAS_H

#include "naplo.h"

/* Listázási függvények deklarációi */
void listaz_nap(Esemeny **naplo, int esemenyekszama, int ev, int honap, int nap);
void listaz_het(Esemeny **naplo, int esemenyekszama, int ev, int honap, int het);
void listaz_honap(Esemeny **naplo, int esemenyekszama, int ev, int honap);

#endif // LISTAZAS_H
