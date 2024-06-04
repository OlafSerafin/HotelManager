#pragma once
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Pokoj {


public:

	Pokoj() {};
	int id;
	int rezerawcja[6] = {}; // TABLICA W KTOREJ S¥ PO KOLEI : DZIEN PRZYJAZDU, MIESIAC RRZYJAZDU, ROK PRZYJAZDU, DZIEN ODJZAZDU, MIESIAC ODJAZDU, ROK ODJAZDU
	
	virtual void zarezerwuj() = 0;
	



};

class Pokoj2 : virtual Pokoj {
public:
	Pokoj2();
	void zarezerwuj();
	string osoby[2];


};