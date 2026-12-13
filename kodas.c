#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "kodas.h"

int skaitymas(char pavadinimas[], struct Zaidimas *z, struct Kalade *k){

    struct Korta kort;

    FILE *fptr;

    fptr = fopen(pavadinimas,"r");

    if(fptr == NULL){
        printf("Klaida skaitant faila");
        return 1;
    }

    if(fscanf(fptr, "%49s %49s %d", z->zaidejas1.vardas, z->zaidejas2.vardas, &z->EjimuMax) != 3){
        fclose(fptr);
        return 1;
    }

    while(fscanf(fptr, "%d %d", &kort.rusis, &kort.reiksme) == 2){

        if (KortaApacia(k, kort) != 0) {

            free(k->kortos);
            k->kortos = NULL;
            k->kiekis = 0;
            fclose(fptr);
            return 1;
        }

    }

    fclose(fptr);

    return 0;

}


int KortaApacia(struct Kalade *k, struct Korta korta) {
    if (k == NULL) {
        return 1;
    }

    struct Korta *temp = realloc(k->kortos, (k->kiekis + 1) * sizeof(struct Korta));
    if (temp == NULL) {
        printf("realloc klaida\n");
        return 1;
    }

    k->kortos = temp;
    k->kortos[k->kiekis] = korta;
    k->kiekis++;

    return 0;
}

struct Korta KortaVirsus(struct Kalade *k){

    struct Korta virsutine = {0};

    if(k == NULL || k->kiekis == 0){
        return virsutine;
    }

    virsutine = k->kortos[0];


    for (int i = 0; i < k->kiekis - 1; i++) {
        k->kortos[i] = k->kortos[i + 1];
    }

    k->kiekis--;

    return virsutine;

}

int Maisymas(struct Kalade *k){

    int b = 0;
    struct Korta temp = {0};

    if(k == NULL || k->kiekis == 0){
        return 1;
    }

    for(int i = 0; i < k->kiekis; i++){

        b = rand() % k->kiekis;
        temp = k->kortos[i];
        k->kortos[i] = k->kortos[b];
        k->kortos[b] = temp;

    }

    return 0;
}

int Dalinti(struct Zaidimas *z, struct Kalade *k){
    if (z == NULL || k == NULL || k->kiekis == 0) {
        return 1;
    }

    for (int i = 0; i < k->kiekis; i++) {
        if (i % 2 == 0) {
            if (KortaApacia(&z->zaidejas1.ranka, k->kortos[i]) != 0){
                return 1;
            }
        }
        if(i % 2 != 0){
            if (KortaApacia(&z->zaidejas2.ranka, k->kortos[i]) != 0){
                return 1;
            }
        }


    }

    free(k->kortos);
    k->kortos = NULL;
    k->kiekis = 0;

    return 0;
}

int Ejimas(struct Zaidimas *z){

    if (z == NULL || z->zaidejas1.ranka.kiekis == 0 || z->zaidejas2.ranka.kiekis == 0) {
        return 1;
    }

    z->EjimuSk++;
    struct Kalade stalas = {0};
    int karas = 1;

    while (karas) {
        if (z->zaidejas1.ranka.kiekis == 0 || z->zaidejas2.ranka.kiekis == 0) {
            break;
        }

       struct Korta k1 = KortaVirsus(&z->zaidejas1.ranka);
       struct Korta k2 = KortaVirsus(&z->zaidejas2.ranka);

        KortaApacia(&stalas, k1);
        KortaApacia(&stalas, k2);

        printf("Ejimas %d: %s (%d) vs %s (%d)\n", z->EjimuSk, z->zaidejas1.vardas, k1.reiksme, z->zaidejas2.vardas, k2.reiksme);

        if (k1.reiksme > k2.reiksme) {
            while (stalas.kiekis > 0) {
                KortaApacia(&z->zaidejas1.ranka, KortaVirsus(&stalas));
            }
            karas = 0;
        } else if (k2.reiksme > k1.reiksme) {
            while (stalas.kiekis > 0) {
                KortaApacia(&z->zaidejas2.ranka, KortaVirsus(&stalas));
            }
            karas = 0;
        } else {
            printf("KARAS! \n");

            if (z->zaidejas1.ranka.kiekis > 1) {
                KortaApacia(&stalas, KortaVirsus(&z->zaidejas1.ranka));
            }
            if (z->zaidejas2.ranka.kiekis > 1) {
                KortaApacia(&stalas, KortaVirsus(&z->zaidejas2.ranka));
            }
        }
    }

    if (stalas.kiekis > 0) {
        if (z->zaidejas1.ranka.kiekis == 0) {
            while (stalas.kiekis > 0) {
                KortaApacia(&z->zaidejas2.ranka, KortaVirsus(&stalas));
            }
        } else {
            while (stalas.kiekis > 0) {
                KortaApacia(&z->zaidejas1.ranka, KortaVirsus(&stalas));
            }
        }
    }

    free(stalas.kortos);

    return 0;
}




