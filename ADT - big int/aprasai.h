#ifndef FUNC_DESCRIPTIONS
#define FUNC_DESCRIPTIONS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

extern char KLAIDA_1[];
extern char KLAIDA_2[];
extern char KLAIDA_3[];
extern char KLAIDA_4[];
extern char KLAIDA_5[];
extern char KLAIDA_6[];
extern char KLAIDA_7[];
extern char KLAIDA_8[];
extern char KLAIDA_9[];

extern int praleistiZenkluNustatyma;
extern int praleistiDidieliuINTpalyginima;
extern int praleistiKartojimaOperacijos;
extern int taVieninteleIsimtisSuDalyba;

typedef struct Blokas{
	char turinys;
  struct Blokas *kitas;
} Blokas;

typedef struct {
	Blokas* galva;
	int zenklas;
} DidelisINT;

void atspausdintiDideliINT(DidelisINT didelisInt);
int patikrintiArYraNetinkamuSimboliu (char* duotasSkaicius);
void atimtiDideliusINT (DidelisINT* rezultatasINT, DidelisINT pirmasINT, DidelisINT antrasINT);
void atspausdintiKlaidosPranesima(int klaidos_kodas);
void sunaikintiDideliINT (DidelisINT* didelisInt);
void pasalintiVisusNereikaligusNulius (DidelisINT* didelisInt);
void inicializuotiDideliINT (DidelisINT* didelisInt);
void issaugotiDideliINT (DidelisINT* didelisInt, char* duotasSkaicius);
void sukurtiDideliINT (DidelisINT* didelisInt, char * duotasSkaicius);
int nustatytiDideliuINTzenklus (DidelisINT pirmasINT, DidelisINT antrasINT);
void sumuotiDideliusINT(DidelisINT* rezultatasINT, DidelisINT pirmasINT, DidelisINT antrasINT);
int palygintiDideliusINTpoBloka (DidelisINT pirmasINT, DidelisINT antrasINT);
void palygintiDideliusINT (DidelisINT* rezultatasINT, DidelisINT pirmasINT, DidelisINT antrasINT);
void atimtiDideliusINT (DidelisINT* rezultatasINT, DidelisINT pirmasINT, DidelisINT antrasINT);
void daugintiDideliusINT (DidelisINT* rezultatasINT, DidelisINT pirmasINT, DidelisINT antrasINT);
void dalintiDideliusINT (DidelisINT* rezultatasINT, DidelisINT pirmasINT, DidelisINT antrasINT);

#endif