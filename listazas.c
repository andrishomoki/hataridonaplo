#include "debugmalloc.h"
#include <stdio.h>
#include <stdlib.h>
#include "listazas.h"

/* Ebben a modulban vannak a listázási műveletek logikai részei,
amelyek elvégezhetőek az eseményeken a naplóban */

/* Események listázása adott napra a naplóban */
void listaz_nap(Esemeny **naplo, int esemenyekszama, int ev, int honap, int nap){
    /* Szúrt eseményeknek memóriafoglalás (pointertömb) */
    Esemeny **szurt = malloc(esemenyekszama * sizeof(Esemeny*));
    int db = 0;
    for(int i = 0; i < esemenyekszama; i++){
        if(naplo[i]->ev == ev && naplo[i]->honap == honap && naplo[i]->nap == nap)
            szurt[db++] = naplo[i];
    }
    if(db == 0){
        printf("Nincs esemeny ezen a napon.\n");
        free(szurt);
        return;
    }
    /* Bubble sort rendezés */
    for(int i = db-1; i > 0; i--){
        for(int j = 0; j < i; ++j){
            Esemeny *a = szurt[j];
            Esemeny *b = szurt[j+1];
            if(a->ev > b->ev ||
               (a->ev == b->ev && a->honap > b->honap) ||
               (a->ev == b->ev && a->honap == b->honap && a->nap > b->nap) ||
               (a->ev == b->ev && a->honap == b->honap && a->nap == b->nap && a->ora > b->ora) ||
               (a->ev == b->ev && a->honap == b->honap && a->nap == b->nap && a->ora == b->ora && a->perc > b->perc))
            {/* Dátum szerint növekvő sorrendbe rendezés */
                Esemeny *temp = szurt[j];
                szurt[j] = szurt[j+1];
                szurt[j+1] = temp;
            }
        }
    }

    printf("Esemenyek %04d-%02d-%02d:\n", ev, honap, nap);
    for(int i = 0; i < db; i++){
        Esemeny *e = szurt[i];
        /* Kilistázott kiírás */
        printf("%02d:%02d | %s | %s | %s\n", e->ora, e->perc, e->nev, e->hely, e->megjegyzes);
    }
    free(szurt);
}

/* Események rendezése hét szerint a naplóban */
void listaz_het(Esemeny **naplo, int esemenyekszama, int ev, int honap, int het){
        Esemeny **szurt = malloc(esemenyekszama * sizeof(Esemeny*));
        int db = 0;
        for(int i = 0; i < esemenyekszama; i++){
            /* Adott hónap felbontása 7 napos blokkokra */
            int hanyadik_het = (naplo[i]->nap - 1)/7 + 1;
            if(naplo[i]->ev == ev && naplo[i]->honap == honap && hanyadik_het == het)
                szurt[db++] = naplo[i];
        }
        if(db == 0){
            printf("Nincs esemeny ezen a heten ebben a honapban.\n");
            free(szurt);
            return;
        }
        /* Bubble sort rendezés */
        for(int i = db-1; i > 0; i--){
            for(int j = 0; j < i; ++j){
                Esemeny *a = szurt[j];
                Esemeny *b = szurt[j+1];
                if(a->ev > b->ev ||
                    (a->ev == b->ev && a->honap > b->honap) ||
                    (a->ev == b->ev && a->honap == b->honap && a->nap > b->nap) ||
                    (a->ev == b->ev && a->honap == b->honap && a->nap == b->nap && a->ora > b->ora) ||
                    (a->ev == b->ev && a->honap == b->honap && a->nap == b->nap && a->ora == b->ora && a->perc > b->perc))
                {
                Esemeny *temp = szurt[j];
                szurt[j] = szurt[j+1];
                szurt[j+1] = temp;
                }
            }
        }


        printf("Esemenyek %04d. %02d. honap %d. het a honapban:\n", ev, honap, het);
        for(int i = 0; i < db; i++){
            Esemeny *e = szurt[i];
            /* Kilistázott események kiírása */
            printf("%04d-%02d-%02d %02d:%02d | %s | %s | %s\n", e->ev, e->honap, e->nap, e->ora, e->perc, e->nev, e->hely, e->megjegyzes);
        }
        free(szurt);
}

/* Események hónap szerinti listázása a naplóban */
void listaz_honap(Esemeny **naplo, int esemenyekszama, int ev, int honap){
    Esemeny **szurt = malloc(esemenyekszama * sizeof(Esemeny*));
    int db = 0;
    for(int i = 0; i < esemenyekszama; i++){
        if(naplo[i]->ev == ev && naplo[i]->honap == honap)
            szurt[db++] = naplo[i];
    }
    if(db == 0){
        printf("Nincs esemeny ebben a honapban.\n");
        free(szurt);
        return;
    }
    /* Bubble sort rendezés */
    for(int i = db-1; i > 0; i--){
            for(int j = 0; j < i; ++j){
                Esemeny *a = szurt[j];
                Esemeny *b = szurt[j+1];
                if(a->ev > b->ev ||
                    (a->ev == b->ev && a->honap > b->honap) ||
                    (a->ev == b->ev && a->honap == b->honap && a->nap > b->nap) ||
                    (a->ev == b->ev && a->honap == b->honap && a->nap == b->nap && a->ora > b->ora) ||
                    (a->ev == b->ev && a->honap == b->honap && a->nap == b->nap && a->ora == b->ora && a->perc > b->perc))
                {
                Esemeny *temp = szurt[j];
                szurt[j] = szurt[j+1];
                szurt[j+1] = temp;
                }
            }
    }


    printf("Esemenyek %04d-%02d:\n", ev, honap);
    for(int i = 0; i < db; i++){
        Esemeny *e = szurt[i];
        printf("%04d-%02d-%02d %02d:%02d | %s | %s | %s\n", e->ev, e->honap, e->nap, e->ora, e->perc, e->nev, e->hely, e->megjegyzes);
    }
    free(szurt);
}
