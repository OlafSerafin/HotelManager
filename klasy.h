#pragma once
#include <iostream>
#include <fstream>
using namespace std;

class Pokoj {


public:

	Pokoj();
	int id;
	int rezerawcja[6]; // TABLICA W KTOREJ S¥ PO KOLEI : DZIEN PRZYJAZDU, MIESIAC RRZYJAZDU, ROK PRZYJAZDU, DZIEN ODJZAZDU, MIESIAC ODJAZDU, ROK ODJAZDU
	
	virtual void zarezerwuj() = 0;
	
	virtual void Wyswietldane();



};

class Pokoj2 : virtual Pokoj {
public:
	void zarezerwuj();
	string osoby[2];


};