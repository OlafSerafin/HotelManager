#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

class Rezerwacja
{
	int ID;
	int numerPokoju;
	int iloscOsob;
	int dataPrzyjazdu;
	int dataWyjazdu;
public:
	Rezerwacja(int id,int nrp, int ilosc, int dp, int dw);
};
class Opinia
{
	int id;
public:
	Opinia(int id);
};

class Pokoj {


public:

	Pokoj() {};
	int id;
	int rezerawcja[6] = {}; // TABLICA W KTOREJ S¥ PO KOLEI : DZIEN PRZYJAZDU, MIESIAC RRZYJAZDU, ROK PRZYJAZDU, DZIEN ODJAZDU, MIESIAC ODJAZDU, ROK ODJAZDU
	
	virtual void zarezerwuj() = 0;
	virtual void wyszukajgoscia(int numer_rezerwacji) = 0;
	virtual ~Pokoj();



};


class Pokoj2 : virtual Pokoj {
public:
	Pokoj2();
	void zarezerwuj();
	void wyszukajgoscia(int numer_rezerwacji);
	string osoby[2];


};
class Pokoj3 : virtual Pokoj
{
public:
	Pokoj3();
	virtual void zarezerwuj();
	virtual void wyszukajgoscia(int numer_rezerwacji);
	string osoby[3];
	~Pokoj3();
};

int konwersja(int dzien, int miesiac);//zamienia date na kolejny dzieñ roku

int dlugosc(int dp, int mp, int dw, int mw);//liczy iloœæ noclegów (dp-dzieñ przyjazdu, mp-miesi¹c przyjazdu, dw-dzieñ wyjazdu, mw-miesi¹c wyjazdu)

int sprawdznieDostepnosci(int przyjazd, int wyjazd, int iloscOsob);//na podstawie dostêpnych danych sprawdza dostêpnoœæ pokoi(zwraca numer wolnego pokoju - jeœli 0 to nie ma wolnego pokoju)

void tworzenieRezerwacji();//pobiera od u¿ytdownika dane na temat pobytu
int przechwytywanieID();//funkcja zwraca nr id, inkrementuje je i zapisuje do pliku now¹ wartoœæ