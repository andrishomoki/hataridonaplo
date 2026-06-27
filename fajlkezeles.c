#include "debugmalloc.h"
#include "fajlkezeles.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Események mentése fájlba */
void mentes_fajlba(Esemeny **naplo, int esemenyekszama, const char *fajlnev){
    FILE *f = fopen(fajlnev, "w");
    if(!f)
        return;
    for(int i = 0; i < esemenyekszama; i++){
        /* Fájlba írás (formátum fontos!) */
        fprintf(f, "%04d-%02d-%02d %02d:%02d %-20s %-20s %-40s\n", naplo[i]->ev, naplo[i]->honap, naplo[i]->nap,
                naplo[i]->ora, naplo[i]->perc, naplo[i]->hely, naplo[i]->nev, naplo[i]->megjegyzes);
    }
    fclose(f);
}

/* Események betöltése egy már létezõ fájlból */
void betolt_fajlbol(Esemeny ***naplo, int *esemenyekszama, const char *fajlnev){
    FILE *f = fopen(fajlnev, "r");
    if(!f)
        return;
    /* Átmeneti változók a beolvasáshoz */
    int ev, honap, nap, ora, perc;
    char hely[100], nev[100], megjegyzes[200];
    /* Fájl soronkénti feldolgozása (formátum fontos!) */
    while(fscanf(f, "%d-%d-%d %d:%d %99s %99s %199s[^\n]", &ev, &honap, &nap, &ora, &perc, hely, nev, megjegyzes) == 8){
        *naplo = realloc(*naplo, (*esemenyekszama + 1) * sizeof(Esemeny*));
        (*naplo)[*esemenyekszama] = malloc(sizeof(Esemeny));
        (*naplo)[*esemenyekszama]->ev = ev;
        (*naplo)[*esemenyekszama]->honap = honap;
        (*naplo)[*esemenyekszama]->nap = nap;
        (*naplo)[*esemenyekszama]->ora = ora;
        (*naplo)[*esemenyekszama]->perc = perc;
        strcpy((*naplo)[*esemenyekszama]->hely, hely);
        strcpy((*naplo)[*esemenyekszama]->nev, nev);
        strcpy((*naplo)[*esemenyekszama]->megjegyzes, megjegyzes);
        (*esemenyekszama)++;
    }
    fclose(f);
}
