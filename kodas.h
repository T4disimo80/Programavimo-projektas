#ifndef KODAS_H_INCLUDED
#define KODAS_H_INCLUDED


struct Korta{

int rusis; //vynai, bugnai, sirdys, kryziai
int reiksme; //2-14  2-10 B D K A 13*4=52

};

struct Kalade{

struct Korta *kortos;
int kiekis; //kiek kortu kaladeje

};

struct Zaidejas{

char vardas[50];
struct Kalade ranka;

};

struct Zaidimas{

struct Zaidejas zaidejas1;
struct Zaidejas zaidejas2;
int EjimuSk; //kelintas ejimas
int EjimuMax;

};

int skaitymas(char pavadinimas[], struct Zaidimas *z, struct Kalade *k);
int KortaApacia(struct Kalade *k, struct Korta korta);
//struct Korta KortaVirsus(struct Kalade *k);
int Maisymas(struct Kalade *k);
int Dalinti(struct Zaidimas *z, struct Kalade *k);
int Ejimas(struct Zaidimas *z);

#endif // KODAS_H_INCLUDED
