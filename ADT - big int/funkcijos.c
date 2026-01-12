#include "aprasai.h"

void atspausdintiKlaidosPranesima(int klaidos_kodas) {
	printf("~ Klaidos kodas %d. ", klaidos_kodas);
	switch(klaidos_kodas){
		case 1:
			printf("%s", KLAIDA_1);
			break;
		case 2:
			printf("%s", KLAIDA_2);
			break;
		case 3:
			printf("%s", KLAIDA_3);
			break;
		case 4:
			printf("%s", KLAIDA_4);
			break;
		case 5:
			printf("%s", KLAIDA_5);
			break;
		case 6:
			printf("%s", KLAIDA_6);
			break;
		case 7:
			printf("%s", KLAIDA_7);
			break;
		case 8:
			printf("%s", KLAIDA_8);
			break;
		case 9:
			printf("%s", KLAIDA_9);
			break;
	}
	printf("\n");
}

//Jei yra netinkamas simbolis, gražina 1
int patikrintiArYraNetinkamuSimboliu (char* duotasSkaicius) {
	int elementoNumeris = 0;
	int ilgis = strlen(duotasSkaicius);
	int yraNetinkamasSimbolis = 0;
	if (duotasSkaicius[elementoNumeris] == '-')
		++elementoNumeris;
		
	while (elementoNumeris < ilgis && yraNetinkamasSimbolis == 0) {
		//Jeigu yra mažiau už 0 ir daugiau už 9 simbolius ASCII lentelėje
		if (duotasSkaicius[elementoNumeris]<48 || duotasSkaicius[elementoNumeris] > 57)
			++yraNetinkamasSimbolis;
		++elementoNumeris;
	}
	return yraNetinkamasSimbolis;
}
	
void sunaikintiDideliINT (DidelisINT* didelisInt) {
	Blokas* salinamasBlokas;
	//Ciklas šalinantis blokus vieną po kito iki kol pasiekiama NULL
    while (didelisInt->galva != NULL) {
		salinamasBlokas = didelisInt->galva;
		didelisInt->galva = didelisInt->galva->kitas;
        free(salinamasBlokas);
    }
}

void pasalintiVisusNereikaligusNulius (DidelisINT* didelisInt) {
	Blokas* salinamasBlokas;
	//Ciklas šalinantis nulius iki pirmojo pasitaikiusio ne nulio arba NULL.
	while (didelisInt->galva->turinys == 48 && didelisInt->galva->kitas != NULL) {
		salinamasBlokas = didelisInt->galva;
		didelisInt->galva = didelisInt->galva->kitas;
        free(salinamasBlokas);
	}
}

void inicializuotiDideliINT (DidelisINT* didelisInt) {
	didelisInt->galva = NULL;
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
	
	//Naujas blokas "pointina" į prieš tai buvusį primą bloką
	naujasBlokas->kitas = *galva;
	
	//Susieto sąrašo galva dabar yra naujai sukurtas blokas
	*galva = naujasBlokas;	
}

void issaugotiDideliINT (DidelisINT* didelisInt, char* duotasSkaicius) {
	int skaitmenuSkaicius = 6;
	
	if (didelisInt->galva != NULL) {
		atspausdintiKlaidosPranesima(6);
		return;
	}
	
	int elementoNumeris = 0;
	
	if (duotasSkaicius[elementoNumeris] == '-') {
		++skaitmenuSkaicius;
	}
	
	if (strlen(duotasSkaicius) > skaitmenuSkaicius){
		atspausdintiKlaidosPranesima(9);
//		goto nulis;
		return;
	}

	//Pažiūrima, ar duotas skaičius neigiamas ir atitinkamai nustatomas ženklas.
	if (duotasSkaicius[elementoNumeris] == '-'){
		didelisInt->zenklas = 1;
		++elementoNumeris;
	} else {
		didelisInt->zenklas = 0;
	}
	
	
	int duotoSkaiciausIlgis = strlen(duotasSkaicius);
	//Praleidžiami visi nereikalingi nuliai
	while (duotasSkaicius[elementoNumeris] == 48) {
		++elementoNumeris;
	}

	//Ciklas išsaugantis didelį intą į susietą sąrašą
	for (; elementoNumeris < duotoSkaiciausIlgis; ++elementoNumeris) {
		sukurtiBloka(&(didelisInt->galva), duotasSkaicius[elementoNumeris]);
	}	
	
	//Tuo atveju, jei buvo pateikta vien nuliai
	if (didelisInt->galva == NULL) {
//		nulis:
		char* rodykleINuli = "0";
		sukurtiBloka(&(didelisInt->galva), *rodykleINuli);
		didelisInt->zenklas = 0;
	}
	
}

void sukurtiDideliINT (DidelisINT* didelisInt, char * duotasSkaicius) {
	inicializuotiDideliINT(didelisInt);
	issaugotiDideliINT(didelisInt, duotasSkaicius);
}

void atspausdintiDideliINT (DidelisINT didelisInt) {
	//Patikrinama ar susietas sąrašas yra ne tuščias
	if (didelisInt.galva == NULL) {  
        atspausdintiKlaidosPranesima(2);  
        return; 
    }  
	//Pažiūrima, ar yra ženklas ir atitinkamai atspausdinama su arba be 
	if(didelisInt.zenklas == 1)
		printf("-");
	
	Blokas * dabartinis = didelisInt.galva;
	while (dabartinis != NULL) { 
		printf("%c", dabartinis->turinys);  
		dabartinis = dabartinis->kitas;
	}
	printf("\n");
}

int nustatytiDideliuINTzenklus (DidelisINT pirmasINT, DidelisINT antrasINT) {
	int tolimesniVeiksmai;
	int pirmoINTzenklas = pirmasINT.zenklas;
	int antroINTzenklas = antrasINT.zenklas;
	
	// Teigiamas - T - 0; Neigiamas - N - 1
	if (pirmoINTzenklas == 1 && antroINTzenklas == 0){
		// N ir T
		tolimesniVeiksmai = 0;
		
	} else if (pirmoINTzenklas == 0 && antroINTzenklas == 1) {
		// T ir N
		tolimesniVeiksmai = 1;
		
	} else if (pirmoINTzenklas == 1 && antroINTzenklas == 1) {
		// N ir N
		tolimesniVeiksmai = 2;
		
	} else {
		// T ir T
		tolimesniVeiksmai = 3;
	}
	return tolimesniVeiksmai;
}

void sumuotiDideliusINT(DidelisINT* rezultatasINT, DidelisINT pirmasINT, DidelisINT antrasINT) {

	if (rezultatasINT->galva != NULL && praleistiZenkluNustatyma == 0) {
		atspausdintiKlaidosPranesima(5);
		return;
	}	
	
	int pernesimas = 0;
	int tolimesniVeiksmai = nustatytiDideliuINTzenklus(pirmasINT, antrasINT);
	
	if (praleistiZenkluNustatyma == 1) {
		goto toliau;
	}
	
	switch(tolimesniVeiksmai) {
		case 0:
			// N ir T
			praleistiZenkluNustatyma = 1;
			atimtiDideliusINT(rezultatasINT, antrasINT, pirmasINT);
			break;
		case 1:
			// T ir N
			praleistiZenkluNustatyma = 1;
			atimtiDideliusINT(rezultatasINT, pirmasINT, antrasINT);
			break;
		case 2:
			// N ir N
			rezultatasINT->zenklas = 1;
			break;
		case 3:
			// T ir T
			rezultatasINT->zenklas = 0;
			break;
	}
	
	if (tolimesniVeiksmai > 1){
		toliau:
		int demuo_1, demuo_2, suma;

		while ((pirmasINT.galva != NULL) || (antrasINT.galva != NULL) || (pernesimas != 0)) {
		
			//Patikrinama, ar blokai egzistuoja, jei ne - priskiria 0
			demuo_1 = (pirmasINT.galva != NULL) ? (pirmasINT.galva->turinys - 48) : 0;
			demuo_2 = (antrasINT.galva != NULL) ? (antrasINT.galva->turinys - 48) : 0;
	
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
			sukurtiBloka(&(rezultatasINT->galva), suma+48);
		
			//Perėjimas prie sekančių blokų/skaitmenų
			if(pirmasINT.galva != NULL)
				pirmasINT.galva = pirmasINT.galva->kitas;
		
			if(antrasINT.galva != NULL)
				antrasINT.galva = antrasINT.galva->kitas;	
		}
	}
	praleistiZenkluNustatyma = 0;
}

int palygintiDideliusINTpoBloka (DidelisINT pirmasINT, DidelisINT antrasINT) {
	int pasitaikeDidesnis = 0, isseitiIsCiklo = 0;
	//Ciklas lyginantis blokų reikšmes

	while(pirmasINT.galva != NULL && antrasINT.galva != NULL && pasitaikeDidesnis == 0 && isseitiIsCiklo == 0){
		if (pirmasINT.galva->turinys > antrasINT.galva->turinys) {
			++isseitiIsCiklo;
		} else if (pirmasINT.galva->turinys < antrasINT.galva->turinys) {
			++pasitaikeDidesnis;
		} else {
			pirmasINT.galva = pirmasINT.galva->kitas;
			antrasINT.galva = antrasINT.galva->kitas;
		}
	}
	//Jei abu skaičiai vienodi ir antras ne didesnis už pirmą - 0, jei antras didesnis už pirmą - 1
	return pasitaikeDidesnis;
}

void palygintiDideliusINT (DidelisINT* rezultatasINT, DidelisINT pirmasINT, DidelisINT antrasINT) {

	int pirmoINTblokuSkaiciuokle = 0, antroINTblokuSkaiciuokle = 0;
	Blokas* laikinas1;
	Blokas* laikinas2;
	laikinas1 = pirmasINT.galva;
	laikinas2 = antrasINT.galva;
	
	//Ciklas skaiciuojantis blokus tarsi skaitmenis
	while (pirmoINTblokuSkaiciuokle == antroINTblokuSkaiciuokle && (laikinas1 != NULL || laikinas2 != NULL)) {
		if (laikinas1 != NULL){
			++pirmoINTblokuSkaiciuokle;
			laikinas1 = laikinas1->kitas;
		}
		if (laikinas2 != NULL){
			++antroINTblokuSkaiciuokle;
			laikinas2 = laikinas2->kitas;
		}
	}
	
	if (pirmoINTblokuSkaiciuokle < antroINTblokuSkaiciuokle) {

		praleistiZenkluNustatyma = 1;
		praleistiDidieliuINTpalyginima = 1;

		rezultatasINT->zenklas = 1;
		atimtiDideliusINT(rezultatasINT, antrasINT, pirmasINT);

		praleistiZenkluNustatyma = 1;
		praleistiKartojimaOperacijos = 1;
		
	} else if (pirmoINTblokuSkaiciuokle == antroINTblokuSkaiciuokle) {
		DidelisINT apverstasPirmasINT, apverstasAntrasINT, laikinasINT;

		//Inicializavimas
		inicializuotiDideliINT(&apverstasPirmasINT);
		inicializuotiDideliINT(&apverstasAntrasINT);
		inicializuotiDideliINT(&laikinasINT);

		praleistiZenkluNustatyma = 1;
		apverstasPirmasINT.zenklas = 0;
		//Apverčiamas intas ir išsagomas laikinu intu
		sumuotiDideliusINT(&apverstasPirmasINT, pirmasINT, laikinasINT);
		praleistiZenkluNustatyma = 1;
		apverstasPirmasINT.zenklas = 0;
		//Apverčiamas intas ir išsagomas laikinu intu
		sumuotiDideliusINT(&apverstasAntrasINT, antrasINT, laikinasINT);

		int arReikiaApkeisti = palygintiDideliusINTpoBloka(apverstasPirmasINT, apverstasAntrasINT);
		//Atminties atlaisvinimas
		sunaikintiDideliINT(&laikinasINT);
		sunaikintiDideliINT(&apverstasPirmasINT);	
		sunaikintiDideliINT(&apverstasAntrasINT);	
		
		if (arReikiaApkeisti > 0) {
			rezultatasINT->zenklas = 1;
			praleistiZenkluNustatyma = 1;
			praleistiDidieliuINTpalyginima = 1;
			atimtiDideliusINT(rezultatasINT, antrasINT, pirmasINT);
			praleistiZenkluNustatyma = 1;
			praleistiKartojimaOperacijos = 1;
		} else {
			rezultatasINT->zenklas = 0;
		}
		
	} else {
		rezultatasINT->zenklas = 0;
	}
}


void atimtiDideliusINT (DidelisINT* rezultatasINT, DidelisINT pirmasINT, DidelisINT antrasINT) {
	
	if (rezultatasINT->galva != NULL && praleistiZenkluNustatyma == 0) {
		atspausdintiKlaidosPranesima(5);
		return;
	}
	//praleistiDidieliuINTpalyginima = 0;

	int pasiskolinimas = 0;
	int tolimesniVeiksmai = nustatytiDideliuINTzenklus(pirmasINT, antrasINT);
	if (praleistiZenkluNustatyma == 1) {
		goto toliau;
	}
	switch(tolimesniVeiksmai) {
		case 0: // N ir T
			rezultatasINT->zenklas = 1;
			praleistiZenkluNustatyma = 1;
			sumuotiDideliusINT(rezultatasINT, pirmasINT, antrasINT);

			break;
		case 1: // T ir N
			rezultatasINT->zenklas = 0;
			praleistiZenkluNustatyma = 1;
			sumuotiDideliusINT(rezultatasINT, pirmasINT, antrasINT);
			break;
		case 2: // N ir N
			praleistiZenkluNustatyma = 1;
			atimtiDideliusINT(rezultatasINT, antrasINT, pirmasINT);
			tolimesniVeiksmai = 0;
			break;
		case 3: // T ir T
			break;
	}
	if (tolimesniVeiksmai > 1) {
		toliau:
		
		if (praleistiDidieliuINTpalyginima == 0)
			palygintiDideliusINT(rezultatasINT, pirmasINT, antrasINT);

		if (praleistiKartojimaOperacijos == 1)
			goto pabaiga;
		
		int turinys, ateminys, skirtumas;

		while ((pirmasINT.galva != NULL) || (antrasINT.galva != NULL) || (pasiskolinimas != 0)) {
			//Patikrinama, ar blokas egzistuoja, jei ne - priskiria 0
			turinys = (pirmasINT.galva != NULL) ? (pirmasINT.galva->turinys - 48) : 0;
			ateminys = (antrasINT.galva != NULL) ? (antrasINT.galva->turinys - 48) : 0;
		
			
			if (turinys <  ateminys + pasiskolinimas) {
				skirtumas = turinys + 10 - ateminys - pasiskolinimas;
				pasiskolinimas = 1;
			} else {
				skirtumas = turinys - ateminys - pasiskolinimas;
				pasiskolinimas = 0;
			}
			
			//Rezultatas išsaugomas naujame bloke, pridėtame prie rezultato susieto sąrašo
			sukurtiBloka(&(rezultatasINT->galva), skirtumas+48);
	
			//Perėjimas prie sekančių blokų/skaitmenų
			if(pirmasINT.galva != NULL)
				pirmasINT.galva = pirmasINT.galva->kitas;
		
			if(antrasINT.galva != NULL)
				antrasINT.galva = antrasINT.galva->kitas;
		}
		
	}	
	pasalintiVisusNereikaligusNulius(rezultatasINT);
	pabaiga:
	
	//Atstatomi visi požymių skaitliukai
	praleistiDidieliuINTpalyginima = 0;
	praleistiZenkluNustatyma = 0;
	praleistiKartojimaOperacijos = 0;
}

void daugintiDideliusINT (DidelisINT* rezultatasINT, DidelisINT pirmasINT, DidelisINT antrasINT) {

	if (rezultatasINT->galva != NULL) {
		atspausdintiKlaidosPranesima(5);
		return;
	}
	
	//Jeigu vienas arba 2 dauginamieji yra nuliai
	if ((pirmasINT.galva->turinys == 48 && pirmasINT.galva->kitas == NULL) || (antrasINT.galva->turinys == 48 && antrasINT.galva->kitas == NULL)) {
		rezultatasINT->zenklas = 0;
		sukurtiDideliINT(rezultatasINT, "0");
		return;
	}

	int tolimesniVeiksmai = nustatytiDideliuINTzenklus(pirmasINT, antrasINT);
	switch(tolimesniVeiksmai) {
		case 0:
			// N ir T
			rezultatasINT->zenklas = 1;
			break;
		case 1:
			// T ir N
			rezultatasINT->zenklas = 1;
			break;
		case 2:
			// N ir N
			rezultatasINT->zenklas = 0;
			break;
		case 3:
			// T ir T
			rezultatasINT->zenklas = 0;
			break;
	}
	
	//Inicializavimas
	DidelisINT apverstasAntrasINT, laikinasAntrasINT, nullINT;
	inicializuotiDideliINT(&apverstasAntrasINT);
	inicializuotiDideliINT(&laikinasAntrasINT);
	inicializuotiDideliINT(&nullINT);
	
	//Apverčiamas antrasINT ir išsaugomas
	praleistiZenkluNustatyma = 1;
	apverstasAntrasINT.zenklas = 0;
	sumuotiDideliusINT(&apverstasAntrasINT, antrasINT, nullINT);
	
	//Apverčiamas dar kartą antrasINT ir išsaugomas, dabar yra orginalus antrasINT
	praleistiZenkluNustatyma = 1;
	laikinasAntrasINT.zenklas = 0;
	sumuotiDideliusINT(&laikinasAntrasINT, apverstasAntrasINT, nullINT);
	sunaikintiDideliINT(&apverstasAntrasINT);
	
	//Sukuriamas didelis vienetinis intas
	DidelisINT vienetinisDidelisINT;
	inicializuotiDideliINT(&vienetinisDidelisINT);
	sukurtiDideliINT(&vienetinisDidelisINT, "1");
	
	DidelisINT laikinasLaikinasAntrasINT, laikinasSkaiciusA, laikinasSkaiciusB;
	inicializuotiDideliINT(&laikinasLaikinasAntrasINT);
	inicializuotiDideliINT(&laikinasSkaiciusA);
	inicializuotiDideliINT(&laikinasSkaiciusB);
	
	while (!(laikinasAntrasINT.galva->turinys == 48) || !(laikinasAntrasINT.galva->kitas == NULL)) {
		//a = b_atvirkscias + pirmasINT
		praleistiZenkluNustatyma = 1;
		sumuotiDideliusINT(&laikinasSkaiciusA, laikinasSkaiciusB, pirmasINT);
	
		sunaikintiDideliINT(&laikinasSkaiciusB);
	
		//b_atvirkscias = a + nullINT
		praleistiZenkluNustatyma = 1;
		sumuotiDideliusINT(&laikinasSkaiciusB, laikinasSkaiciusA, nullINT);
	
		sunaikintiDideliINT(&laikinasSkaiciusA);
		
		//--laikinasAntrasINT
			//Minusuojama
			praleistiZenkluNustatyma = 1;
			praleistiDidieliuINTpalyginima = 1;
			laikinasLaikinasAntrasINT.zenklas = 0;
			atimtiDideliusINT(&laikinasLaikinasAntrasINT, laikinasAntrasINT, vienetinisDidelisINT);
		
			sunaikintiDideliINT(&laikinasAntrasINT);
			//Apverčiama
			praleistiZenkluNustatyma = 1;
			laikinasLaikinasAntrasINT.zenklas = 0;
			sumuotiDideliusINT(&laikinasAntrasINT, laikinasLaikinasAntrasINT, nullINT);	
			sunaikintiDideliINT(&laikinasLaikinasAntrasINT);
	}
	praleistiZenkluNustatyma = 1;
	sumuotiDideliusINT(rezultatasINT, laikinasSkaiciusB, nullINT);
	
	sunaikintiDideliINT(&nullINT);
	sunaikintiDideliINT(&laikinasAntrasINT);
	sunaikintiDideliINT(&laikinasSkaiciusB);
	sunaikintiDideliINT(&vienetinisDidelisINT);
}

void dalintiDideliusINT (DidelisINT* rezultatasINT, DidelisINT pirmasINT, DidelisINT antrasINT) {
	if (rezultatasINT->galva != NULL) {
		atspausdintiKlaidosPranesima(5);
		return;
	}
	//Jei dalmuo lygus nuliui
	if (antrasINT.galva->turinys == 48 && antrasINT.galva->kitas == NULL) {
        atspausdintiKlaidosPranesima(3);	
		return;
	}
	
	//Jei dalinys lygus nuliui
	if (pirmasINT.galva->turinys == 48 && pirmasINT.galva->kitas == NULL) {
		rezultatasINT->zenklas = 0;
		sukurtiDideliINT(rezultatasINT, "0");
		return;
	}
	
	int tolimesniVeiksmai = nustatytiDideliuINTzenklus(pirmasINT, antrasINT);
	switch(tolimesniVeiksmai) {
		case 0:
			// N ir T
			rezultatasINT->zenklas = 1;
			break;
		case 1:
			// T ir N
			rezultatasINT->zenklas = 1;
			break;
		case 2:
			// N ir N
			rezultatasINT->zenklas = 0;
			break;
		case 3:
			// T ir T
			rezultatasINT->zenklas = 0;
			break;
	}
	
	//Jei dalmuo lygus vienetui
	if (antrasINT.galva->turinys == 49 && antrasINT.galva->kitas == NULL) {
		DidelisINT nullINT;
		inicializuotiDideliINT(&nullINT);
		praleistiZenkluNustatyma = 1;
		sumuotiDideliusINT(rezultatasINT, pirmasINT, nullINT);
		sunaikintiDideliINT(&nullINT);
		return;
	}
	
	//Kadangi rezultato ženklas nustatytas, dalinio ir dalmens ženklai nunulinami 
	antrasINT.zenklas = 0;
	pirmasINT.zenklas = 0;
	
	//Inicializavimas
	DidelisINT apverstasPirmasINT, laikinasPirmasINT, nulinisINT;
	inicializuotiDideliINT(&nulinisINT);
	inicializuotiDideliINT(&laikinasPirmasINT);
	sukurtiDideliINT(&nulinisINT, "0");
	
	//Apverčiamas pirmasINT ir išsaugomas
	praleistiZenkluNustatyma = 1;
	apverstasPirmasINT.zenklas = 0;
	sumuotiDideliusINT(&apverstasPirmasINT, pirmasINT, nulinisINT);
	
	//Apverčiamas dar kartą pirmasINT ir išsaugomas, dabar yra orginalus pirmasINT
	praleistiZenkluNustatyma = 1;
	laikinasPirmasINT.zenklas = 0;
	sumuotiDideliusINT(&laikinasPirmasINT, apverstasPirmasINT, nulinisINT);
	sunaikintiDideliINT(&apverstasPirmasINT);
	
	//Sukuriamas didelis vienetinis intas
	DidelisINT vienetinisDidelisINT;
	inicializuotiDideliINT(&vienetinisDidelisINT);
	sukurtiDideliINT(&vienetinisDidelisINT, "1");
	
	//Inicializuojami Dideli INT reikalingi ciklui
	DidelisINT dalmensSkaiciuokle, laikinaDalmensSakiciuokle, laikinasSkirtumas;
	inicializuotiDideliINT(&dalmensSkaiciuokle);
	inicializuotiDideliINT(&laikinaDalmensSakiciuokle);
	inicializuotiDideliINT(&laikinasSkirtumas);
	
	//Ciklas atiminėjantis iš dalinio dalmenį iki kol skirtumas yra neigimas, tada iš ciklų įvykdyto skaičiaus atemamas 1 ir tai tampa dalmeniu
	
	int skirtumasNeigiamas = 0;
	while (skirtumasNeigiamas == 0) {
		atimtiDideliusINT(&laikinasSkirtumas, laikinasPirmasINT, antrasINT);
		sunaikintiDideliINT(&laikinasPirmasINT);

		if (laikinasSkirtumas.zenklas == 0) {	

			sumuotiDideliusINT(&laikinasPirmasINT, laikinasSkirtumas, nulinisINT);			
			sunaikintiDideliINT(&laikinasSkirtumas);
		//++dalmensSkaiciuokle
			//Pridedama
			praleistiZenkluNustatyma = 1;
			sumuotiDideliusINT(&laikinaDalmensSakiciuokle, dalmensSkaiciuokle, vienetinisDidelisINT);
		
			sunaikintiDideliINT(&dalmensSkaiciuokle);
			//Apverčiama
			praleistiZenkluNustatyma = 1;
			sumuotiDideliusINT(&dalmensSkaiciuokle, laikinaDalmensSakiciuokle, nulinisINT);	
			sunaikintiDideliINT(&laikinaDalmensSakiciuokle);	
		} else {
			sunaikintiDideliINT(&laikinasSkirtumas);
			++skirtumasNeigiamas;
		}

	}

	//Galutinai išsaugomas atsakymas
	praleistiZenkluNustatyma = 1;
	praleistiDidieliuINTpalyginima = 1;
	sumuotiDideliusINT(rezultatasINT, dalmensSkaiciuokle, nulinisINT);
	
	//Atlaisvinama atmintis
	sunaikintiDideliINT(&nulinisINT);
	sunaikintiDideliINT(&dalmensSkaiciuokle);
	sunaikintiDideliINT(&laikinasPirmasINT);
	sunaikintiDideliINT(&vienetinisDidelisINT);
}
