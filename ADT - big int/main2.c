#include "aprasai.h"

//AUTORIUS: Adrian Klimaševski

//*******************Skaitliukai******************************
int praleistiZenkluNustatyma = 0;
int praleistiDidieliuINTpalyginima = 0;
int praleistiKartojimaOperacijos = 0;
//************************************************************

int main () {
	clock_t laikas; 
	double uztruktasLaikas;
	
	DidelisINT num_1, num_2, suma, skirtumas, sandauga, dalmuo;
	inicializuotiDideliINT(&num_1);
	inicializuotiDideliINT(&num_2);
	inicializuotiDideliINT(&suma);
	inicializuotiDideliINT(&skirtumas);
	inicializuotiDideliINT(&sandauga);
	inicializuotiDideliINT(&dalmuo);
	
	//printf("\nPirmas apverstas didelis INT:\n");
	//sukurtiDideliINT(&num_1, "-651561345621");
	//atspausdintiDideliINT(num_1);
	
	//printf("Antras apverstas didelis INT:\n");
	//sukurtiDideliINT(&num_2, "1234651");
	//atspausdintiDideliINT(num_2);

	int iseitiIsProgramos = 0;
	int vartotojoIvestis1, vartotojoIvestis2;
	char pirmasSkaicius[10]; 
	char antrasSkaicius[10]; 
	
	
	while (iseitiIsProgramos == 0){
		pirmasEtapas:
		printf("\n\n----------- Pirmas meniu ------------");
		printf("\n 1. Ivesti pirma skaiciu.");
		printf("\n 2. Ivesti antra skaiciu.");
		printf("\n 3. Pereiti prie aritmetiniu veiksmu.");
		printf("\n 4. Iseiti is programos.");
		
		printf("\nOpcija: ");
		if ((scanf(" %d", &vartotojoIvestis1) == 1) && (getchar() == '\n')) {
			switch(vartotojoIvestis1){
				case 1:
					if (num_1.galva != NULL)
						sunaikintiDideliINT(&num_1);
					
					printf("\nPirmas skaicius: ");
					if ((scanf("%s", &pirmasSkaicius) == 1) && (getchar() == '\n')) {
						sukurtiDideliINT(&num_1, pirmasSkaicius);
						if (num_1.galva != NULL){
							printf("\nPirmas skaicius issaugotas.");
						}
						
					} else {
						while(getchar() != '\n')
							;
					}
					break;
					
					
				case 2:
				
					if (num_2.galva != NULL)
						sunaikintiDideliINT(&num_2);
					
					printf("\nAntras skaicius: ");
					if ((scanf("%s", &antrasSkaicius) == 1) && (getchar() == '\n')) {
						sukurtiDideliINT(&num_2, antrasSkaicius);
						
						if (num_2.galva != NULL){
							printf("\nAntras skaicius issaugotas.");
						}
					} else {
						while(getchar() != '\n')
							;
					}
					break;
				case 3:
					if (num_1.galva == NULL || num_2.galva == NULL){
						if (num_1.galva == NULL){
							atspausdintiKlaidosPranesima(7);
						}
						if (num_2.galva == NULL){
							atspausdintiKlaidosPranesima(8);
						}
					} else {
						printf("\nIvesti skaiciai issaugoti.");
						printf("\nPirmas skaicius: %s", pirmasSkaicius);
						printf("\nAntras skaicius: %s", antrasSkaicius);
						goto antrasEtapas;
					}
					break;		
				case 4:
					++iseitiIsProgramos;
					break;	
					
			}	
			
			
	
		} else {
			while(getchar() != '\n')
				;
		}
		
	}
	
	
	while(iseitiIsProgramos == 0){
	antrasEtapas:
	
	printf("\n\n----------- Antras meniu -----------");
	printf("\n 1. Apskaiciuoti suma.");
	printf("\n 2. Apskaiciuoti skirtuma.");
	printf("\n 3. Apskaiciuoti sandauga.");
	printf("\n 4. Apskaiciuoti dalmeni.");
	printf("\n 5. Grizti pakeisti ivestus skaicius.");
	printf("\n 6. Iseiti is programos.\n");
	printf("\nOpcija: ");
	
	if ((scanf(" %d", &vartotojoIvestis2) == 1) && (getchar() == '\n')){
			switch(vartotojoIvestis2){
				case 1:
					printf("\nGauta suma:\n");
					laikas = clock(); 
					//Suma = dėmuo + dėmuo
					sumuotiDideliusINT(&suma, num_1, num_2);
					laikas = clock() - laikas; 
					uztruktasLaikas = ((double)laikas)/CLOCKS_PER_SEC;
		
					atspausdintiDideliINT(suma);
					sunaikintiDideliINT(&suma);
					printf("Suma apskaiciuoti uztruko: %lf sek.\n", uztruktasLaikas);
					break;
				case 2:
					
					laikas = clock(); 
					//Skirtumas = Turinys - Atemenys()
					atimtiDideliusINT(&skirtumas, num_1, num_2);
					laikas = clock() - laikas; 
					uztruktasLaikas = ((double)laikas)/CLOCKS_PER_SEC;
	
					printf("\nGautas skirtumas:\n");
					atspausdintiDideliINT(skirtumas);
					sunaikintiDideliINT(&skirtumas);
					printf("Atimti apskaiciuoti uztruko: %lf sek.\n", uztruktasLaikas);
				break;
				
				case 3:
					laikas = clock(); 
					//Sandauga = dauginamasis * dauginamasis		
					daugintiDideliusINT(&sandauga, num_1, num_2);
					laikas = clock() - laikas; 
					uztruktasLaikas = ((double)laikas)/CLOCKS_PER_SEC;
	
					printf("\nGauta sandauga:\n");
					atspausdintiDideliINT(sandauga);
					sunaikintiDideliINT(&sandauga);
					printf("Daugyba apskaiciuoti uztruko: %lf sek.\n", uztruktasLaikas);
				break;
				
				case 4:	
					laikas = clock(); 
					//Dalmuo = dalinys : dalmuo
					dalintiDideliusINT(&dalmuo, num_1, num_2);
					laikas = clock() - laikas; 
					uztruktasLaikas = ((double)laikas)/CLOCKS_PER_SEC;
	
					printf("\nGautas dalmuo:\n");
					atspausdintiDideliINT(dalmuo);
					sunaikintiDideliINT(&dalmuo);
					printf("Dalyba apskaiciuoti uztruko: %lf sek.\n", uztruktasLaikas);
					praleistiDidieliuINTpalyginima = 0;
				break;
				
				case 5:
					goto pirmasEtapas;
				break;
				
				case 6:
					++iseitiIsProgramos;
				break;
			}
			
		} else {
			while(getchar() != '\n')
				;
		}
	}
		
	sunaikintiDideliINT(&num_1);
	sunaikintiDideliINT(&num_2);
	
}
