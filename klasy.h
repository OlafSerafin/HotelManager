#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <conio.h>
#include <windows.h>
#include <typeinfo>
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

class Pokoj {


public:
	int cena;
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
	Pokoj2(int nr_pokoju, int cena);
	void wyszukajgoscia(int numer_rezerwacji);
};
class Pokoj3 :virtual Pokoj {
public:
	int nr_pokoju;
	Pokoj3(int nr_pokoju, int cena);
	void wyszukajgoscia(int numer_rezerwacji);
};
class Pokoj4 : virtual Pokoj {
public:
	int nr_pokoju;
	Pokoj4(int nr_pokoju, int cena);
	void wyszukajgoscia(int numer_rezerwacji);
};

int konwersja(int dzien, int miesiac);//zamienia date na kolejny dzieñ roku
int konwersja_na_dzien(int dzien_roku);//zamienia dzien roku na dzien miesiaca
int konwersja_na_miesiac(int dzien_roku);//na podstawie podanego dnia roku wyswietla miesiac roku
int dlugosc(int dp, int mp, int dw, int mw);//liczy iloœæ noclegów (dp-dzieñ przyjazdu, mp-miesi¹c przyjazdu, dw-dzieñ wyjazdu, mw-miesi¹c wyjazdu)
bool sprawdzhaslo(string haslo);
int sprawdznieDostepnosci(int przyjazd, int wyjazd, int iloscOsob); // na podstawie dostêpnych danych sprawdza dostêpnoœæ pokoi(zwraca numer wolnego pokoju - jeœli 0 to nie ma wolnego pokoju)
void zmianaRezerwacji();//pozwala na zmiane danych gosci
int sprawdznieDostepnosci(int przyjazd, int wyjazd, int iloscOsob);//na podstawie dostêpnych danych sprawdza dostêpnoœæ pokoi(zwraca numer wolnego pokoju - jeœli 0 to nie ma wolnego pokoju)
void wyswietlanieRezerwacji();
void tworzenieRezerwacji();//pobiera od u¿ytdownika dane na temat pobytu
int przechwytywanieID();//funkcja zwraca nr id, inkrementuje je i zapisuje do pliku now¹ wartoœæ
int przechwytywanieID();//funkcja zwraca nr id, inkrementuje je i zapisuje do pliku now¹ wartoœæ
void listagosci(int rozmiar_pokoju,int id, string linia);
void zmiencene(int pokoj);
bool sprawdzaniePokoju(int p, int w, int nrPokoju);
int sprawdzaniePoprawnosciDaty(int dp, int dw, int mp, int mw);
int odczytajcene(int pokoj);