#include "debugmalloc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "naplo.h"

/* Ebben a modulban vannak a határidónaplón elvégezhetõ
mûveletek megvalósításának logikai részei (kivéve a listázások) */

/* Új esemény hozzáadása a naplóhoz */
void uj_esemeny(Esemeny ***naplo, int *esemenyekszama, Esemeny *uj){
    Esemeny **ujtomb = realloc(*naplo, (*eseme  nyekszama + 1) * sizeof(Esemeny*));
    if(ujtomb == NULL)
        return;
    /* napló pointerét frissítjük a megnövelt tömbre */
    *naplo = ujtomb;
    (*naplo)[*esemenyekszama] = malloc(sizeof(Esemeny));
    if((*naplo)[*esemenyekszama] == NULL)
        return;
    /* struktúra másolása a tömb utolsó elemére mutató memóriára */
    *(*naplo)[*esemenyekszama] = *uj;
    (*esemenyekszama)++;
}

/* Esemény módosítása a naplóban */
int modosit_esemeny(Esemeny **naplo, int esemenyekszama, const char *nev, const Esemeny *uj_adatok){
    for(int i = 0; i < esemenyekszama; i++){
        /* névegyezés esetén esemény adatainak másolása
        (frissítés az új adatokkal) */
        if(strcmp(naplo[i]->nev, nev) == 0){
            naplo[i]->ev = uj_adatok->ev;
            naplo[i]->honap = uj_adatok->honap;
            naplo[i]->nap = uj_adatok->nap;
            naplo[i]->ora = uj_adatok->ora;
            naplo[i]->perc = uj_adatok->perc;
            strcpy(naplo[i]->hely, uj_adatok->hely);
            strcpy(naplo[i]->nev, uj_adatok->nev);
            strcpy(naplo[i]->megjegyzes, uj_adatok->megjegyzes);
            return 1;
        }
    }
    return 0;
}

/* Esemény törlése a naplóból */
int torol_esemeny(Esemeny ***naplo, int *esemenyekszama, const char *nev){
    for(int i = 0; i < *esemenyekszama; i++){
        /* megadott név megkeresése, majd a memória felszabadítása */
        if(strcmp((*naplo)[i]->nev, nev) == 0){
            free((*naplo)[i]);
            /*a pointerek eltolása, hogy a tömbben ne legyen üres hely
            a törlés után */
            for(int j = i; j < *esemenyekszama - 1; j++)
                (*naplo)[j] = (*naplo)[j+1];
            (*esemenyekszama)--;
            *naplo = realloc(*naplo, (*esemenyekszama) * sizeof(Esemeny*));
            return 1;
        }
    }
    return 0;
}

/* Esemény keresése név alapján a naplóban */
Esemeny* keres_nev(Esemeny **naplo, int esemenyekszama, const char *nev){
    for(int i = 0; i < esemenyekszama; i++){
        if(strcmp(naplo[i]->nev, nev) == 0)
            return naplo[i];
    }
    return NULL;
}

