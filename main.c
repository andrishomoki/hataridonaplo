#include "debugmalloc.h"
#include <stdio.h>
#include <stdlib.h>
#include "naplo.h"
#include "listazas.h"
#include "fajlkezeles.h"
#include "felhasznaloi.h"

/* Főprogram */

int main(){
    Esemeny **naplo = NULL;
    int esemenyekszama = 0;
    int valasztas;

    char valasz;
    printf("Szeretnel fajlbol betolteni esemenyeket? (i/n) ");
    scanf("%c", &valasz);
    urit_bemenet();
    while(valasz != 'i' && valasz != 'I' && valasz != 'n' && valasz != 'N'){
        printf("Kerem csak 'i', 'I', 'n', vagy 'N' karaktereket adj meg! ");
        scanf("%c" ,&valasz);
        urit_bemenet();
    }
    if(valasz == 'i' || valasz == 'I'){
        betolt_fajlbol_felhasznaloi(&naplo, &esemenyekszama);
        printf("%d esemeny betoltve a fajlbol.\n", esemenyekszama);
    }
    else{
        printf("Nem tortent fajlbol betoltes. Uj naplot kezdesz.\n");
    }

    while(1){
        printf("===Hataridonaplo===\n");
        printf("1. Uj esemeny\n");
        printf("2. Esemeny modositasa\n");
        printf("3. Esemeny torlese\n");
        printf("4. Esemeny listazasa napra\n");
        printf("5. Esemeny listazasa hetre\n");
        printf("6. Esemeny listazasa honapra\n");
        printf("7. Esemeny keresese nev szerint\n");
        printf("8. Kilepes (mentes fajlba)\n");
        printf("Valasztas: ");

        if(scanf("%d", &valasztas) != 1){
            printf("Hibas valasztas!\n");
            break;
        }
        while(getchar() != '\n');

        switch(valasztas){
            case 1: uj_esemeny_felhasznaloi(&naplo, &esemenyekszama); break;
            case 2: modosit_esemeny_felhasznaloi(naplo, esemenyekszama); break;
            case 3: torol_esemeny_felhasznaloi(&naplo, &esemenyekszama); break;
            case 4: listaz_nap_felhasznaloi(naplo, esemenyekszama); break;
            case 5: listaz_het_felhasznaloi(naplo, esemenyekszama); break;
            case 6: listaz_honap_felhasznaloi(naplo, esemenyekszama); break;
            case 7: keres_nev_felhasznaloi(naplo, esemenyekszama); break;
            case 8:
                mentes_fajlba_felhasznaloi(naplo, esemenyekszama);

                for(int i = 0; i < esemenyekszama; i++)
                    free(naplo[i]);
                free(naplo);

                printf("Kilepes.\n");
                return 0;
            default:
                printf("Ervenytelen valasztas.\n");
        }
    }
    return 0;
}
