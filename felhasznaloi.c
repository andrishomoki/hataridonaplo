#include "debugmalloc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "felhasznaloi.h"
#include "naplo.h"
#include "listazas.h"
#include "fajlkezeles.h"

/* Ebben a modulban vannak a határidõnapló mûködéséhez szükséges függvények felhasználói interkcióra
kifejlesztett függvényei, elkülönítve a különbözõ határidõnaplót múködtetõ függvények logikai részétõl */

/* Adott hónap hány napos (szökőéveket is figyelembe véve) */
int napok_honapban(int honap, int ev){
    switch(honap){
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            return 31;
        case 4: case 6: case 9: case 11:
            return 30;
        case 2:
            if((ev % 4 == 0 && ev % 100 != 0) || (ev % 400 == 0))
                return 29;
            else
                return 28;
        default:
            return 0;
    }
}

/* Szöveg-jellegű sorok beolvasása a standard inputról */
void beolvas_sor(char *sor, int meret){
    fgets(sor, meret, stdin);
    sor[strcspn(sor, "\n")] = '\0';
}

/* Fennmaradó karakterek törlése a sorból a következő beolvasás előtt */
void urit_bemenet(){
    int c;
    while((c = getchar()) != '\n' && c != EOF);
}

/* Adott esemény beolvasása */
void beolvas_esemeny(Esemeny *e){
    /* Egy adott esemény dátum-jellegű jellemzőinek beolvasása */
    printf("Ev: ");
    while(scanf("%d", &e->ev) != 1 || e->ev < 1){
        printf("Hibas ev! Pozitiv szamot adj meg: ");
        urit_bemenet();
    }
    urit_bemenet();

    do{
        printf("Honap (1-12): ");
        if(scanf("%d", &e->honap) != 1){
            printf("Hibas formatum! Probald ujra.\n");
            urit_bemenet();
            continue;
        }
        if(e->honap < 1 || e->honap > 12)
            printf("Ervenytelen datum! A honapot 1 es 12 kozott add meg.\n");
        urit_bemenet();
    } while(e->honap < 1 || e->honap > 12);

    int maxnap = napok_honapban(e->honap, e->ev);
    do{
        printf("Nap (1-%d): ", maxnap);
        if(scanf("%d", &e->nap) != 1){
            printf("Hibas formatum! Probald ujra.\n");
            urit_bemenet();
            continue;
        }
        if(e->nap < 1 || e->nap > maxnap)
            printf("Ebben a honapban csak %d nap van. Probald ujra.\n", maxnap);
        while(getchar() != '\n');
    } while(e->nap < 1 || e->nap > maxnap);

    do{
        printf("Ora (0-23): ");
        if(scanf("%d", &e->ora) != 1){
            printf("Hibas formatum! Probald ujra.\n");
            while(getchar() != '\n');
            continue;
        }
        if(e->ora < 0 || e->ora > 23)
            printf("Ervenytelen ora! 0 es 23 kozott add meg.\n");
        urit_bemenet();
    } while(e->ora < 0 || e->ora > 23);

    do{
        printf("Perc (0-59): ");
        if(scanf("%d", &e->perc) != 1){
            printf("Hibas formatum! Probald ujra.\n");
            urit_bemenet();
            continue;
        }
        if(e->perc < 0 || e->perc > 59)
            printf("Ervenytelen perc! 0 es 59 kozott add meg.\n");
        urit_bemenet();
    } while(e->perc < 0 || e->perc > 59);

    /* Egy adott esemény szöveg-jellegű jellemzőinek beolvasása */
    printf("Hely: ");
    beolvas_sor(e->hely, sizeof(e->hely));

    printf("Nev: ");
    beolvas_sor(e->nev, sizeof(e->nev));

    printf("Megjegyzes: ");
    beolvas_sor(e->megjegyzes, sizeof(e->megjegyzes));
}

void uj_esemeny_felhasznaloi(Esemeny ***naplo, int *esemenyekszama){
    Esemeny uj;
    beolvas_esemeny(&uj);
    /* Az uj_esemeny függvény meghívásával végrehajtódik az esemény
    naplóhoz adásának művelete */
    uj_esemeny(naplo, esemenyekszama, &uj);
    printf("Esemeny hozzaadva.\n");
}

void modosit_esemeny_felhasznaloi(Esemeny **naplo, int esemenyekszama){
    char nev[100];
    printf("Add meg a modositando esemeny nevet: ");
    beolvas_sor(nev, 100);
    /* keres_nev ha megtalálta az adott nevű eseményt, akkor
    visszaadja annak az eseménynek a pointerét, ha nem találta meg,
    NULL pointert ad vissza */
    Esemeny *e = keres_nev(naplo, esemenyekszama, nev);
    if(e){
        printf("Uj adatok megadasa: \n");
        beolvas_esemeny(e);
        printf("Esemeny modositva.\n");
    }
    else
        printf("Esemeny nem talalhato.\n");
}

void torol_esemeny_felhasznaloi(Esemeny ***naplo, int *esemenyekszama){
    char nev[100];
    printf("Add meg a torlendo esemeny nevet: ");
    beolvas_sor(nev, 100);
    /* a torol_esemeny, ha sikeresen törölt egy eseményt, akkor 1-gyel tér
    vissza (int típusú) így egyszerűen betehető a feltételbe */
    if(torol_esemeny(naplo, esemenyekszama, nev))
        printf("Esemeny torolve.\n");
    else
        printf("Esemeny nem talalhato.\n");
}

void keres_nev_felhasznaloi(Esemeny **naplo, int esemenyekszama){
    char nev[100];
    printf("Add meg a keresendo esemeny nevet: ");
    beolvas_sor(nev, 100);
    /* a keres_nev ha talált a megadott névvel megegyező nevű
    eseményt, akkor visszaadja az adott esemény pointerét,
    egyébként a NULL pointert adja vissza. */
    Esemeny *e = keres_nev(naplo, esemenyekszama, nev);
    if(e)
        printf("Talalt esemeny: \n%04d-%02d-%02d %02d:%02d | %s | %s | %s\n", e->ev, e->honap, e->nap, e->ora, e->perc, e->nev, e->hely, e->megjegyzes);
    else
        printf("Esemeny nem talalhato.\n");
}

void listaz_nap_felhasznaloi(Esemeny **naplo, int esemenyekszama){
    int ev, honap, nap;
    printf("Add meg a napot (ev honap nap): ");
    if(scanf("%d %d %d", &ev, &honap, &nap) != 3){
        printf("Hibas bemenet!\n");
        urit_bemenet();
        return;
    }
    urit_bemenet();
    /* listaz_nap megnézi a naplóban, hogy az adott datumhoz
    vannak -e események, és kiírja azokat */
    listaz_nap(naplo, esemenyekszama, ev, honap, nap);
}

void listaz_het_felhasznaloi(Esemeny **naplo, int esemenyekszama){
    int ev, honap, het;
    /* A felhasználótól várt formátum itt kiemelten fontos */
    printf("Add meg az evet a honapot es, hogy hanyadik het az adott honapban (ev honap het): ");
    if(scanf("%d %d %d", &ev, &honap, &het) != 3){
        printf("Hibas bemenet!\n");
        urit_bemenet();
        return;
    }
    urit_bemenet();
    /* listaz_het megkeresi a naplóban az adott dátumon belüli
    hét szerint az eseményeket, és kiírja azokat */
    listaz_het(naplo, esemenyekszama, ev, honap, het);
}

void listaz_honap_felhasznaloi(Esemeny **naplo, int esemenyekszama){
    int ev, honap;
    printf("Add meg az evet es a honapot (ev honap): ");
    if(scanf("%d %d", &ev, &honap) != 2){
        printf("Hibas bemenet!\n");
        urit_bemenet();
        return;
    }
    urit_bemenet();
    /* listaz_honap megkeresi az adott dátumon belüli
    hónap szerinti eseményeket, és kiírja azokat */
    listaz_honap(naplo, esemenyekszama, ev, honap);
}

void betolt_fajlbol_felhasznaloi(Esemeny ***naplo, int *esemenyekszama){
    /* lokális karaktertömb */
    char fajlnev[100];
    printf("Add meg a fajl nevet a betolteshez: ");
    /* fájlnév beolvasása (sortörés eltávolításával) */
    beolvas_sor(fajlnev, 100);
    /* betolt_fajlbol ténylegesen megnyitja a fájlt, beolvassa az eseményeket,
    és feltölti a napló tömbjét */
    betolt_fajlbol(naplo, esemenyekszama, fajlnev);
    printf("Adatok betoltve a fajlbol.\n");
}

void mentes_fajlba_felhasznaloi(Esemeny **naplo, int esemenyekszama){
    char fajlnev[100];
    printf("Add meg a fajl nevet a menteshez: ");
    beolvas_sor(fajlnev, 100);
    /* mentes_fajlba ténylegesen megnyitja a fájlt írásra,
    és soronként elmenti az eseményeket a megadott formátumban */
    mentes_fajlba(naplo, esemenyekszama, fajlnev);
    printf("Adatok elmentve a fajlba.\n");
}

