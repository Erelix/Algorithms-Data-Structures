#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//*******************Klaidų pranešimai******************************
char KLAIDA_1[] = "Nepavyko prideti naujo bloko.";
char KLAIDA_2[] = "Susietas sarasas yra tuscias.";
//******************************************************************

//*******************Požymių skaitliukai****************************
int pernesimas = 0;
int pasiskolinimas = 0;
int neigiamas = 0;
//******************************************************************

typedef struct Blokas{
  char turinys;
  struct Blokas *kitas;
} Blokas;

void atspausdintiKlaidosPranesima(int klaidos_kodas);
void apkeistiGalvas(Blokas** galva_1, Blokas** galva_2);
void sukurtiBloka(Blokas** galva, char simbolis);
void palyginimasSusietuSarasu(Blokas *galva_1, Blokas *galva_2);
void issaugotiDideliINT(Blokas** galva, char * duotasSkaicius);
int suskaiciuotiBlokuSkaiciu(Blokas* galva);
void nustatytiRezultatoZenklaBlokais (Blokas** galva_1, Blokas** galva_2);
void atimtiDideliusINT(Blokas** rezulto_glava, Blokas* galva_1, Blokas* galva_2);
int nustatytiDideliuINTzenklus(Blokas** galva_1, Blokas** galva_2);
void sumuotiDideliusINT(Blokas** rezulto_glava, Blokas* galva_1, Blokas* galva_2);
void atspausdintiSusietaSarasa(Blokas *galva);
void nunulinitiVisusPozymiuSkaitliukus();


void atspausdintiKlaidosPranesima(int klaidos_kodas) {
	printf("Klaidos kodas ( %d ) ", klaidos_kodas);
	switch(klaidos_kodas){
		case 1:
			printf("%s", KLAIDA_1);
			break;
		case 2:
			printf("%s", KLAIDA_2);
			break;
	}
}

void apkeistiGalvas (Blokas** galva_1, Blokas** galva_2) {
	Blokas * laikinas;
	laikinas = *galva_1;
	*galva_1 = *galva_2;
	*galva_2 = laikinas;
}

void sukurtiBloka(Blokas** galva, char simbolis) {
		Blokas* naujasBlokas = (Blokas*)malloc(sizeof(Blokas));
	
		//Patikrinama ar pavyko sukurti bloką
		if (naujasBlokas == NULL) {
			atspausdintiKlaidosPranesima(1);
			return;
		}
	
		//Naujam blokui priskiriamas paduotas simbolis
		naujasBlokas->turinys = simbolis;
	
		//Naujas blokas "pointina" į prieš tai buvusį primą bloką.
		naujasBlokas->kitas = (*galva);
	
		//Susieto sąrašo galva dabar yra naujai sukurtas blokas
		(*galva) = naujasBlokas;	
}

void palyginimasSusietuSarasu (Blokas *galva_1, Blokas *galva_2) {
	while((galva_1 != NULL) && (galva_2 != NULL)){
		if (galva_2->turinys > galva_1->turinys){
			apkeistiGalvas(&galva_1, &galva_1);
			neigiamas = 1;
			return;
		}	
		galva_1 = galva_1->kitas;
		galva_2 = galva_2->kitas;
	}
}

void issaugotiDideliINT (Blokas** galva, char * duotasSkaicius) {
	//Ciklas išsaugantis didelį intą į susietą sąrašą
	for (int elementoNumeris = 0; elementoNumeris < strlen(duotasSkaicius); ++elementoNumeris) {
		sukurtiBloka(galva, duotasSkaicius[elementoNumeris]);
	}	
}

int suskaiciuotiBlokuSkaiciu (Blokas* galva) {
	int skaitliukas = 0;
	while (galva != NULL) {
		galva = galva->kitas;
		++skaitliukas;
	}
	return skaitliukas;
}

void nustatytiRezultatoZenklaBlokais (Blokas** galva_1, Blokas** galva_2) {
	int turinio_bloku_skaicius = suskaiciuotiBlokuSkaiciu(*galva_1);
	int ateminio_bloku_skaicius = suskaiciuotiBlokuSkaiciu(*galva_2);
	
	if (turinio_bloku_skaicius < ateminio_bloku_skaicius) {
		apkeistiGalvas(galva_1, galva_2);
		neigiamas = 1;
	} else if (turinio_bloku_skaicius == ateminio_bloku_skaicius) {
		Blokas * laikinas = NULL;
		sumuotiDideliusINT(galva_1, *galva_1, laikinas);
		sumuotiDideliusINT(galva_2, *galva_2, laikinas);
		palyginimasSusietuSarasu(*galva_1, *galva_2);
		sumuotiDideliusINT(galva_1, *galva_1, laikinas);
		sumuotiDideliusINT(galva_2, *galva_2, laikinas);
	}
}


void atimtiDideliusINT (Blokas** rezulto_glava, Blokas* galva_1, Blokas* galva_2) {
	int tolimesni_veiksmai = nustatytiDideliuINTzenklus(&galva_1, &galva_2);	
	switch(tolimesni_veiksmai) {
		case 0: // N ir T
			sumuotiDideliusINT(rezulto_glava, galva_1, galva_2);
			neigiamas = 1;
			break;
		case 1: // T ir N
			sumuotiDideliusINT(rezulto_glava, galva_1, galva_2);
			break;
		case 2: // N ir N
			apkeistiGalvas(&galva_1, &galva_1);
			break;
		case 3: // T ir T
			break;
	}
	
	if (tolimesni_veiksmai > 1) {
		int turinys, ateminys, skirtumas;
	
		while ((galva_1 != NULL) || (galva_2 != NULL) || (pasiskolinimas != 0)) {
		
			turinys = (galva_1 != NULL) ? (galva_1->turinys - 48) : 0;
			ateminys = (galva_2 != NULL) ? (galva_2->turinys - 48) : 0;
	
			if (turinys < ateminys) {
				skirtumas = turinys + 10 - ateminys - pasiskolinimas;
				pasiskolinimas = 1;
			} else {
				skirtumas = turinys - ateminys - pasiskolinimas;
				pasiskolinimas = 0;
			}
			sukurtiBloka(rezulto_glava, skirtumas+48);
	
			if(galva_1 != NULL)
				galva_1 = galva_1->kitas;
		
			if(galva_2 != NULL)
			galva_2 = galva_2->kitas;	
		}
	
		if (neigiamas == 1)
			sukurtiBloka(rezulto_glava, '-');
	}
	nunulinitiVisusPozymiuSkaitliukus();
}

int nustatytiDideliuINTzenklus (Blokas** galva_1, Blokas** galva_2) {
	int tolimesni_veiksmai;
	char turinys_galvos_1 = (*galva_1)->turinys;
	char turinys_galvos_2 = (*galva_2)->turinys;
	
	// Teigiamas - T ; Neigiamas - N
	if ((turinys_galvos_1 == '-') && (turinys_galvos_2 != '-')){
		*galva_1 = (*galva_1)->kitas;
		printf("test");
		// N ir T
		tolimesni_veiksmai = 0;
		
	} else if ((turinys_galvos_1 != '-') && (turinys_galvos_2 == '-')) {
		*galva_2 = (*galva_2)->kitas;
		printf("LAA");
		// T ir N
		tolimesni_veiksmai = 1;
		
	} else if ((turinys_galvos_1 == '-') && (turinys_galvos_2 == '-')) {
		*galva_1 = (*galva_1)->kitas;
		*galva_2 = (*galva_2)->kitas;
		printf("BBA");
		// N ir N
		tolimesni_veiksmai = 2;
		
	} else {
		printf("GG");
		// T ir T
		tolimesni_veiksmai = 3;
	}
	
	return tolimesni_veiksmai;
}

void sumuotiDideliusINT(Blokas** rezulto_glava, Blokas* galva_1, Blokas* galva_2) {
	
	int tolimesni_veiksmai = nustatytiDideliuINTzenklus(&galva_1, &galva_2);
		
	switch(tolimesni_veiksmai) {
		case 0:
			atimtiDideliusINT(rezulto_glava, galva_2, galva_1);
			break;
		case 1:
			atimtiDideliusINT(rezulto_glava, galva_1, galva_2);
			break;
		case 2:
			neigiamas = 1;
			break;
		case 3:
			break;
	}
	
	if (tolimesni_veiksmai > 1){
		int demuo_1, demuo_2, suma;
		while ((galva_1 != NULL) || (galva_2 != NULL) || (pernesimas != 0)) {
		
			//Patikrinama, ar blokas egzistuoja, jei ne - priskiria dėmeniui 0
			demuo_1 = (galva_1 != NULL) ? (galva_1->turinys - 48) : 0;
			demuo_2 = (galva_2 != NULL) ? (galva_2->turinys - 48) : 0;
	
			//Susumuojami dėmenys ir (jei buvo) pridedamas dar pernešimas
			suma = demuo_1 + demuo_2 + pernesimas;
		
			//Pernešimo nustatymas
			if (suma >= 10) {
				suma -= 10;
				pernesimas = 1;
			} else {
				pernesimas = 0;
			}
		
			//Rezultatas išsaugomas naujame bloke, pridėtame prie rezultato susieto sąrašo
			sukurtiBloka(rezulto_glava, suma+48);
		
			//Perėjimas prie sekančių blokų/skaitmenų
			if(galva_1 != NULL)
				galva_1 = galva_1->kitas;
		
			if(galva_2 != NULL)
				galva_2 = galva_2->kitas;	
		}
	
		if (neigiamas == 1)
			sukurtiBloka(rezulto_glava, '-');
	}
	nunulinitiVisusPozymiuSkaitliukus();
}

void nunulinitiVisusPozymiuSkaitliukus () {
	neigiamas = 0;
	pernesimas = 0;
	pasiskolinimas = 0;
}

void atspausdintiSusietaSarasa (Blokas *galva) {
	Blokas* dabartinis = galva;
	
	//Patikrinama ar susietas sąrašas yra ne tuščias.
	if (galva == NULL) {  
        atspausdintiKlaidosPranesima(2);  
        return; 
    }  
	while (dabartinis != NULL) { 
		printf("%c", dabartinis->turinys);  
		dabartinis = dabartinis->kitas;
	}
	printf("\n");
}


int main() {
	Blokas * galva_1 = NULL;
	Blokas * galva_2 = NULL;
	Blokas * rezultato_galva_1 = NULL;
	//Blokas * rezultato_galva_2 = NULL;
	
	char skaicius1[] = "-555500000000";
	char skaicius2[] = "3222";

	issaugotiDideliINT(&galva_1, skaicius1);
	issaugotiDideliINT(&galva_2, skaicius2);
	
	sumuotiDideliusINT(&rezultato_galva_1, galva_1, galva_2);
	//atimtiDideliusINT(&rezultato_galva_2, galva_1, galva_2);
	printf("\nREZ:\n");
	atspausdintiSusietaSarasa(rezultato_galva_1);
	//atspausdintiSusietaSarasa(rezultato_galva_2);
	
	return 0;
}