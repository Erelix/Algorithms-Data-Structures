	sunaikintiDideliINT(&apverstasPirmasINT);
	
	//Sukuriamas didelis vienetinis intas
	DidelisINT vienetinisDidelisINT;
	inicializuotiDideliINT(&vienetinisDidelisINT);
	sukurtriDideliINT(&vienetinisDidelisINT, "1");
	
	//Inicializuojami Dideli INT reikalingi ciklui
	DidelisINT dalmensSkaiciuokle, laikinaDalmensSakiciuokle, laikinasSkirtumas;
	inicializuotiDideliINT(&dalmensSkaiciuokle);
	inicializuotiDideliINT(&laikinaDalmensSakiciuokle);
	inicializuotiDideliINT(&laikinasSkirtumas);
	
	//Ciklas atiminėjantis iš dalinio dalmenį iki kol skirtumas yra neigimas, tada iš ciklų įvykdyto skaičiaus atemamas 1 ir tai tampa dalmeniu
	while (laikinasPirmasINT.zenklas == 0) {
		atimtiDideliusINT(&laikinasSkirtumas, laikinasPirmasINT, antrasINT);
		sunaikintiDideliINT(&laikinasPirmasINT);
		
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
	}
	//Galutinai išsaugomas atsakymas
	praleistiZenkluNustatyma = 1;
	praleistiDidieliuINTpalyginima = 1;
	atimtiDideliusINT(rezultatasINT, dalmensSkaiciuokle, vienetinisDidelisINT);
	
	//Atlaisvinama atmintis
	sunaikintiDideliINT(&nulinisINT);
	sunaikintiDideliINT(&dalmensSkaiciuokle);
	sunaikintiDideliINT(&laikinasPirmasINT);
	sunaikintiDideliINT(&vienetinisDidelisINT);
}
