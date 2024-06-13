#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <conio.h>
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
public:
	int id, caloksztalt, czystosc, obsluga, lokalizacja, cena;
	Opinia(int id, int caloksztalt, int czystosc, int obsluga, int lokalizacja, int cena);
	~Opinia();
};

class Pokoj {


public:
	int id;
	int rezerawcja[6] = {}; // TABLICA W KTOREJ S¥ PO KOLEI : DZIEN PRZYJAZDU, MIESIAC RRZYJAZDU, ROK PRZYJAZDU, DZIEN ODJAZDU, MIESIAC ODJAZDU, ROK ODJAZDU
	virtual void wyszukajgoscia(int numer_rezerwacji) = 0;
	


};

class Pokoje
{
	virtual void zapis(int ig, int nrp) = 0;
};
class Gosc
{
public:
	string imie;
	string nazwisko;
	Gosc(string i, string n);
};

class Pokoj13 : virtual Pokoje
{
public:
	void zapis(int ig, int nrp);
};

class Pokoj46 : virtual Pokoje
{
public:
	void zapis(int ig, int nrp);
};

class Pokoj79 : virtual Pokoje
{
public:
	void zapis(int ig, int nrp);
};



class Pokoj2 : virtual Pokoj {
public:
	int nr_pokoju;
	int cena = 250;
	Pokoj2(int nr_pokoju);
	void wyszukajgoscia(int numer_rezerwacji);
};
class Pokoj3 :virtual Pokoj {
public:
	int nr_pokoju;
	int cena = 375;
	Pokoj3(int nr_pokoju);
	void wyszukajgoscia(int numer_rezerwacji);
};
class Pokoj4 : virtual Pokoj {
public:
	int nr_pokoju;
	int cena = 500;
	Pokoj4(int nr_pokoju);
	void wyszukajgoscia(int numer_rezerwacji);
};

int konwersja(int dzien, int miesiac);//zamienia date na kolejny dzieñ roku

int dlugosc(int dp, int mp, int dw, int mw);//liczy iloœæ noclegów (dp-dzieñ przyjazdu, mp-miesi¹c przyjazdu, dw-dzieñ wyjazdu, mw-miesi¹c wyjazdu)

int sprawdznieDostepnosci(int przyjazd, int wyjazd, int iloscOsob);//na podstawie dostêpnych danych sprawdza dostêpnoœæ pokoi(zwraca numer wolnego pokoju - jeœli 0 to nie ma wolnego pokoju)
void wyswietlanieRezerwacji();
void tworzenieRezerwacji();//pobiera od u¿ytdownika dane na temat pobytu
int przechwytywanieID();//funkcja zwraca nr id, inkrementuje je i zapisuje do pliku now¹ wartoœæ
void tworzenieOpinii();
int przechwytywanieID();//funkcja zwraca nr id, inkrementuje je i zapisuje do pliku now¹ wartoœæ

bool sprawdzaniePokoju(int p, int w, int nrPokoju);