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
	virtual void wyszukajgoscia(int numer_rezerwacji) = 0;



};


class Pokoj2 : virtual Pokoj {
public:
	Pokoj2();
	void zarezerwuj();
	void wyszukajgoscia(int numer_rezerwacji);
	string osoby[2];


};

int konwersja(int dzien, int miesiac);//zamienia date na kolejny dzieñ roku
int dlugosc(int dp, int mp, int dw, int mw);//liczy iloœæ noclegów (dp-dzieñ przyjazdu, mp-miesi¹c przyjazdu, dw-dzieñ wyjazdu, mw-miesi¹c wyjazdu)