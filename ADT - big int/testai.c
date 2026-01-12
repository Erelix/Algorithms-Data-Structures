#include <assert.h>
#include "aprasai.h"
//*******************Skaitliukai******************************
int praleistiZenkluNustatyma = 0;
int praleistiDidieliuINTpalyginima = 0;
int praleistiKartojimaOperacijos = 0;
//************************************************************


int palygintiDideliusINTarLygus (DidelisINT pirmasINT, DidelisINT antrasINT) {
	int abuLygus = 0, isseitiIsCiklo = 0;
	while(pirmasINT.galva != NULL && antrasINT.galva != NULL && isseitiIsCiklo == 0){
		if (pirmasINT.galva->turinys != antrasINT.galva->turinys) {
			++isseitiIsCiklo;
		} else {
			pirmasINT.galva = pirmasINT.galva->kitas;
			antrasINT.galva = antrasINT.galva->kitas;
		}
	}
	if (pirmasINT.galva == NULL && antrasINT.galva == NULL && pirmasINT.zenklas == antrasINT.zenklas && isseitiIsCiklo == 0 ){
		++abuLygus;
	}
	return abuLygus;
}
	

void tikrintiValidacija () {
	assert(patikrintiArYraNetinkamuSimboliu("123") == 0);
	assert(patikrintiArYraNetinkamuSimboliu("-123") == 0);
	assert(patikrintiArYraNetinkamuSimboliu("-532-1") == 1);
	assert(patikrintiArYraNetinkamuSimboliu("-00005321") == 0);
	assert(patikrintiArYraNetinkamuSimboliu("") == 0);
	assert(patikrintiArYraNetinkamuSimboliu("1231dw0l") == 1);
	assert(patikrintiArYraNetinkamuSimboliu("a") == 1);
	assert(patikrintiArYraNetinkamuSimboliu("16/'].[") == 1);
	assert(patikrintiArYraNetinkamuSimboliu("\n123") == 1);
	assert(patikrintiArYraNetinkamuSimboliu("0") == 0);
}

void tikrintiSunaikinima () {
	DidelisINT skaicius;
	inicializuotiDideliINT(&skaicius);
	
	sukurtiDideliINT(&skaicius, "123");
	sunaikintiDideliINT(&skaicius);
	assert(skaicius.galva == NULL);
	
	sukurtiDideliINT(&skaicius, "");
	sunaikintiDideliINT(&skaicius);
	assert(skaicius.galva == NULL);
	
	sukurtiDideliINT(&skaicius, "-05161500");
	sunaikintiDideliINT(&skaicius);
	assert(skaicius.galva == NULL);
}

void tikrintiInicializacija () {
	DidelisINT skaicius;
	assert(skaicius.galva == NULL);
	
	inicializuotiDideliINT(&skaicius);
	assert(skaicius.galva == NULL);
}

void patikrintiPalyginima () {
	DidelisINT skaicius_1, skaicius_2;
	
	inicializuotiDideliINT(&skaicius_1);
	inicializuotiDideliINT(&skaicius_2);
	
	//Testas 1
	sukurtiDideliINT(&skaicius_1, "-05161500");
	sukurtiDideliINT(&skaicius_2, "-05161500");
	
	assert(palygintiDideliusINTarLygus(skaicius_1, skaicius_2));
	sunaikintiDideliINT(&skaicius_1);
	sunaikintiDideliINT(&skaicius_2);
	
	//Testas 2
	sukurtiDideliINT(&skaicius_1, "-05161500");
	sukurtiDideliINT(&skaicius_2, "05161500");
	
	assert(palygintiDideliusINTarLygus(skaicius_1, skaicius_2) == 0);
	sunaikintiDideliINT(&skaicius_1);
	sunaikintiDideliINT(&skaicius_2);
	
	//Testas 3	
	sukurtiDideliINT(&skaicius_1, "5161500");
	sukurtiDideliINT(&skaicius_2, "05161500");
	
	assert(palygintiDideliusINTarLygus(skaicius_1, skaicius_2));
	sunaikintiDideliINT(&skaicius_1);
	sunaikintiDideliINT(&skaicius_2);
	
	//Testas 4
	sukurtiDideliINT(&skaicius_1, "000000");
	sukurtiDideliINT(&skaicius_2, "0000");
	
	assert(palygintiDideliusINTarLygus(skaicius_1, skaicius_2));
	sunaikintiDideliINT(&skaicius_1);
	sunaikintiDideliINT(&skaicius_2);
	
	//Testas 5
	sukurtiDideliINT(&skaicius_1, "132");
	sukurtiDideliINT(&skaicius_2, "9561");
	
	assert(palygintiDideliusINTarLygus(skaicius_1, skaicius_2) == 0);
	sunaikintiDideliINT(&skaicius_1);
	sunaikintiDideliINT(&skaicius_2);
}


void tikrintiSudeti () {
	DidelisINT skaicius_1, skaicius_2, suma, atsakymas;
	
	inicializuotiDideliINT(&skaicius_1);
	inicializuotiDideliINT(&skaicius_2);
	inicializuotiDideliINT(&suma);
	inicializuotiDideliINT(&atsakymas);

	//Testas 1
	sukurtiDideliINT(&skaicius_1, "0");
	sukurtiDideliINT(&skaicius_2, "0");
	sukurtiDideliINT(&atsakymas, "0");
	
	sumuotiDideliusINT(&suma, skaicius_1, skaicius_2);
	assert(palygintiDideliusINTarLygus(suma, atsakymas));
	
	sunaikintiDideliINT(&suma);
	sunaikintiDideliINT(&atsakymas);
	sunaikintiDideliINT(&skaicius_1);
	sunaikintiDideliINT(&skaicius_2);
	
	//Testas 2
	sukurtiDideliINT(&skaicius_1, "000094561325646513");
	sukurtiDideliINT(&skaicius_2, "0009846519846598764597865479845679654987461");
	sukurtiDideliINT(&atsakymas, "4793360890420499745687954678956489156489");
	
	sumuotiDideliusINT(&suma, skaicius_1, skaicius_2);
	assert(palygintiDideliusINTarLygus(suma, atsakymas));
	
	sunaikintiDideliINT(&suma);
	sunaikintiDideliINT(&atsakymas);
	sunaikintiDideliINT(&skaicius_1);
	sunaikintiDideliINT(&skaicius_2);
	
	//Testas 3
	sukurtiDideliINT(&skaicius_1, "-6534685448974654986300");
	sukurtiDideliINT(&skaicius_2, "9849874656786453576534");
	sukurtiDideliINT(&atsakymas, "4320958971187029815133");
	
	sumuotiDideliusINT(&suma, skaicius_1, skaicius_2);
	assert(palygintiDideliusINTarLygus(suma, atsakymas));
	
	sunaikintiDideliINT(&suma);
	sunaikintiDideliINT(&atsakymas);
	sunaikintiDideliINT(&skaicius_1);
	sunaikintiDideliINT(&skaicius_2);
	
	//Testas 4
	sukurtiDideliINT(&skaicius_1, "-09498506501498498416");
	sukurtiDideliINT(&skaicius_2, "-0909494984949049849084980490498");
	sukurtiDideliINT(&atsakymas, "-419889874685553845859489494909");
	
	sumuotiDideliusINT(&suma, skaicius_1, skaicius_2);
	assert(palygintiDideliusINTarLygus(suma, atsakymas));
	
	sunaikintiDideliINT(&suma);
	sunaikintiDideliINT(&atsakymas);
	sunaikintiDideliINT(&skaicius_1);
	sunaikintiDideliINT(&skaicius_2);
	
	//Testas 5
	sukurtiDideliINT(&skaicius_1, "79846598876453798465094984400000");
	sukurtiDideliINT(&skaicius_2, "-40985679841540727898705487754");
	sukurtiDideliINT(&atsakymas, "64221987269173775221669131650897");
	
	sumuotiDideliusINT(&suma, skaicius_1, skaicius_2);
	assert(palygintiDideliusINTarLygus(suma, atsakymas));
	
	sunaikintiDideliINT(&suma);
	sunaikintiDideliINT(&atsakymas);
	sunaikintiDideliINT(&skaicius_1);
	sunaikintiDideliINT(&skaicius_2);

}

void tikrintiAtimti () {
	DidelisINT skaicius_1, skaicius_2, skirtumas, atsakymas;
	
	inicializuotiDideliINT(&skaicius_1);
	inicializuotiDideliINT(&skaicius_2);
	inicializuotiDideliINT(&skirtumas);
	inicializuotiDideliINT(&atsakymas);

	//Testas 1
	sukurtiDideliINT(&skaicius_1, "123");
	sukurtiDideliINT(&skaicius_2, "123");
	sukurtiDideliINT(&atsakymas, "0");
	
	atimtiDideliusINT(&skirtumas, skaicius_1, skaicius_2);
	assert(palygintiDideliusINTarLygus(skirtumas, atsakymas));
	
	sunaikintiDideliINT(&skirtumas);
	sunaikintiDideliINT(&atsakymas);
	sunaikintiDideliINT(&skaicius_1);
	sunaikintiDideliINT(&skaicius_2);
	
	//Testas 2
	sukurtiDideliINT(&skaicius_1, "97456");
	sukurtiDideliINT(&skaicius_2, "31154984");
	sukurtiDideliINT(&atsakymas, "-82575013");
	
	atimtiDideliusINT(&skirtumas, skaicius_1, skaicius_2);
	assert(palygintiDideliusINTarLygus(skirtumas, atsakymas));
	
	sunaikintiDideliINT(&skirtumas);
	sunaikintiDideliINT(&atsakymas);
	sunaikintiDideliINT(&skaicius_1);
	sunaikintiDideliINT(&skaicius_2);
	
	//Testas 3
	sukurtiDideliINT(&skaicius_1, "9874651329874659784651329784651321854");
	sukurtiDideliINT(&skaicius_2, "867453128964536874531244785627542178");
	sukurtiDideliINT(&atsakymas, "6769773209994800210192210190028917009");
	
	atimtiDideliusINT(&skirtumas, skaicius_1, skaicius_2);
	assert(palygintiDideliusINTarLygus(skirtumas, atsakymas));
	
	sunaikintiDideliINT(&skirtumas);
	sunaikintiDideliINT(&atsakymas);
	sunaikintiDideliINT(&skaicius_1);
	sunaikintiDideliINT(&skaicius_2);
	
	//Testas 4
	sukurtiDideliINT(&skaicius_1, "-79845612641197846512316845321846132");
	sukurtiDideliINT(&skaicius_2, "7986543197746");
	sukurtiDideliINT(&atsakymas, "-87834056813842321564879114621654897");
	
	atimtiDideliusINT(&skirtumas, skaicius_1, skaicius_2);
	assert(palygintiDideliusINTarLygus(skirtumas, atsakymas));
	
	sunaikintiDideliINT(&skirtumas);
	sunaikintiDideliINT(&atsakymas);
	sunaikintiDideliINT(&skaicius_1);
	sunaikintiDideliINT(&skaicius_2);
	
	//Testas 5
	sukurtiDideliINT(&skaicius_1, "-23545896133132564978465132987364798456115641");
	sukurtiDideliINT(&skaicius_2, "-13684515467984651317986543197746");
	sukurtiDideliINT(&atsakymas, "-59871921911864063384179926408881133169854532");
	
	atimtiDideliusINT(&skirtumas, skaicius_1, skaicius_2);
	assert(palygintiDideliusINTarLygus(skirtumas, atsakymas));
	
	sunaikintiDideliINT(&skirtumas);
	sunaikintiDideliINT(&atsakymas);
	sunaikintiDideliINT(&skaicius_1);
	sunaikintiDideliINT(&skaicius_2);
	
}

void tikrintiDaugyba () {

	DidelisINT skaicius_1, skaicius_2, sandauga, atsakymas;
	
	inicializuotiDideliINT(&skaicius_1);
	inicializuotiDideliINT(&skaicius_2);
	inicializuotiDideliINT(&sandauga);
	inicializuotiDideliINT(&atsakymas);

	//Testas 1
	sukurtiDideliINT(&skaicius_1, "98456897465132");
	sukurtiDideliINT(&skaicius_2, "3271");
	sukurtiDideliINT(&atsakymas, "277644806115250223");
	
	daugintiDideliusINT(&sandauga, skaicius_1, skaicius_2);
	assert(palygintiDideliusINTarLygus(sandauga, atsakymas));
	
	sunaikintiDideliINT(&sandauga);
	sunaikintiDideliINT(&atsakymas);
	sunaikintiDideliINT(&skaicius_1);
	sunaikintiDideliINT(&skaicius_2);
	
	//Testas 2
	sukurtiDideliINT(&skaicius_1, "-89746519987465984651876451");
	sukurtiDideliINT(&skaicius_2, "32196");
	sukurtiDideliINT(&atsakymas, "-6936124181581484546157598749882");
	
	daugintiDideliusINT(&sandauga, skaicius_1, skaicius_2);
	assert(palygintiDideliusINTarLygus(sandauga, atsakymas));
	
	sunaikintiDideliINT(&sandauga);
	sunaikintiDideliINT(&atsakymas);
	sunaikintiDideliINT(&skaicius_1);
	sunaikintiDideliINT(&skaicius_2);
	
	//Testas 3
	sukurtiDideliINT(&skaicius_1, "65433431");
	sukurtiDideliINT(&skaicius_2, "-101105");
	sukurtiDideliINT(&atsakymas, "-5521407465166");
	
	daugintiDideliusINT(&sandauga, skaicius_1, skaicius_2);
	assert(palygintiDideliusINTarLygus(sandauga, atsakymas));
	
	sunaikintiDideliINT(&sandauga);
	sunaikintiDideliINT(&atsakymas);
	sunaikintiDideliINT(&skaicius_1);
	sunaikintiDideliINT(&skaicius_2);
	
	//Testas 4
	sukurtiDideliINT(&skaicius_1, "49865984659874653129874651329788465132988465");
	sukurtiDideliINT(&skaicius_2, "-1");
	sukurtiDideliINT(&atsakymas, "-56488923156488792315647892135647895648956894");
	
	daugintiDideliusINT(&sandauga, skaicius_1, skaicius_2);
	assert(palygintiDideliusINTarLygus(sandauga, atsakymas));
	
	sunaikintiDideliINT(&sandauga);
	sunaikintiDideliINT(&atsakymas);
	sunaikintiDideliINT(&skaicius_1);
	sunaikintiDideliINT(&skaicius_2);
	
	//Testas 5
	sukurtiDideliINT(&skaicius_1, "0");
	sukurtiDideliINT(&skaicius_2, "-0009495613531321");
	sukurtiDideliINT(&atsakymas, "0");
	
	daugintiDideliusINT(&sandauga, skaicius_1, skaicius_2);
	assert(palygintiDideliusINTarLygus(sandauga, atsakymas));
	
	sunaikintiDideliINT(&sandauga);
	sunaikintiDideliINT(&atsakymas);
	sunaikintiDideliINT(&skaicius_1);
	sunaikintiDideliINT(&skaicius_2);
}


void tikrintiDalyba () {

	DidelisINT skaicius_1, skaicius_2, dalmuo, atsakymas;
	
	inicializuotiDideliINT(&skaicius_1);
	inicializuotiDideliINT(&skaicius_2);
	inicializuotiDideliINT(&dalmuo);
	inicializuotiDideliINT(&atsakymas);

	//Testas 1
	sukurtiDideliINT(&skaicius_1, "498561324986513");
	sukurtiDideliINT(&skaicius_2, "875445451512");
	sukurtiDideliINT(&atsakymas, "965");
	
	daugintiDideliusINT(&dalmuo, skaicius_1, skaicius_2);
	assert(palygintiDideliusINTarLygus(dalmuo, atsakymas));
	
	sunaikintiDideliINT(&dalmuo);
	sunaikintiDideliINT(&atsakymas);
	sunaikintiDideliINT(&skaicius_1);
	sunaikintiDideliINT(&skaicius_2);
	
	//Testas 2
	sukurtiDideliINT(&skaicius_1, "0");
	sukurtiDideliINT(&skaicius_2, "153556113213216511");
	sukurtiDideliINT(&atsakymas, "0");
	
	daugintiDideliusINT(&dalmuo, skaicius_1, skaicius_2);
	assert(palygintiDideliusINTarLygus(dalmuo, atsakymas));
	
	sunaikintiDideliINT(&dalmuo);
	sunaikintiDideliINT(&atsakymas);
	sunaikintiDideliINT(&skaicius_1);
	sunaikintiDideliINT(&skaicius_2);
	
	//Testas 3
	sukurtiDideliINT(&skaicius_1, "-3165498416532");
	sukurtiDideliINT(&skaicius_2, "009494941");
	sukurtiDideliINT(&atsakymas, "-333");
	
	daugintiDideliusINT(&dalmuo, skaicius_1, skaicius_2);
	assert(palygintiDideliusINTarLygus(dalmuo, atsakymas));
	
	sunaikintiDideliINT(&dalmuo);
	sunaikintiDideliINT(&atsakymas);
	sunaikintiDideliINT(&skaicius_1);
	sunaikintiDideliINT(&skaicius_2);
	
	//Testas 4
	sukurtiDideliINT(&skaicius_1, "114013215984698465");
	sukurtiDideliINT(&skaicius_2, "-98765313210");
	sukurtiDideliINT(&atsakymas, "-5834511");
	
	daugintiDideliusINT(&dalmuo, skaicius_1, skaicius_2);
	assert(palygintiDideliusINTarLygus(dalmuo, atsakymas));
	
	sunaikintiDideliINT(&dalmuo);
	sunaikintiDideliINT(&atsakymas);
	sunaikintiDideliINT(&skaicius_1);
	sunaikintiDideliINT(&skaicius_2);
	
	//Testas 5
	sukurtiDideliINT(&skaicius_1, "-231561");
	sukurtiDideliINT(&skaicius_2, "-98765313210");
	sukurtiDideliINT(&atsakymas, "0");
	
	daugintiDideliusINT(&dalmuo, skaicius_1, skaicius_2);
	assert(palygintiDideliusINTarLygus(dalmuo, atsakymas));
	
	sunaikintiDideliINT(&dalmuo);
	sunaikintiDideliINT(&atsakymas);
	sunaikintiDideliINT(&skaicius_1);
	sunaikintiDideliINT(&skaicius_2);
	
}

int main () {
	
	tikrintiValidacija();
	tikrintiSunaikinima();
	tikrintiInicializacija();
	patikrintiPalyginima();
	tikrintiAtimti();
	tikrintiDaugyba();
	
	printf("Visi testai praejo.");
	
	return 0;
}
