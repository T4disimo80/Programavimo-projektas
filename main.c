#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "kodas.h"

int main()
{

    srand(time(NULL));

    char pav[50];
    struct Zaidimas z = {0};
    struct Kalade k = {0};

    printf("Iveskite duomenu failo pavadinima: ");
    if(fgets(pav, sizeof(pav), stdin) != 0){
         pav[strcspn(pav, "\n")] = '\0';
    }

   /* printf("Zaidejo vardas: ");
     if(fgets(z.zaidejas1.vardas, sizeof(z.zaidejas1.vardas), stdin) != 0){
         z.zaidejas1.vardas[strcspn(z.zaidejas1.vardas, "\n")] = '\0';
    }

    strcpy(z.zaidejas2.vardas, "Kompiuteris");*/

   if (skaitymas(pav, &z, &k) != 0) {
        return 1;
    }

    Maisymas(&k);
    Dalinti(&z, &k);

    while (z.zaidejas1.ranka.kiekis > 0 && z.zaidejas2.ranka.kiekis > 0 && z.EjimuSk < z.EjimuMax) {

        Ejimas(&z);

        printf("Spauskite 'Enter' kitam ejimui");

        getchar();


    }

    printf("Baigta. Ejimai: %d | %s: %d | %s: %d\n",
           z.EjimuSk,
           z.zaidejas1.vardas, z.zaidejas1.ranka.kiekis,
           z.zaidejas2.vardas, z.zaidejas2.ranka.kiekis);

    free(z.zaidejas1.ranka.kortos);
    free(z.zaidejas2.ranka.kortos);
    free(k.kortos);

    return 0;
}

