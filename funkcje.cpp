#include "klasy.h"
int ID = 1;

Pokoj2::Pokoj2() { //DO POPRAWIENIA!!!!!!!
	this->id = ID;
	ID++;
	cout << "NUMER IDENTYFIKATORA KONSTRUKTORA : " << this->id;
}		//TWORZENIE IDENTYFIKATORA POKOJU


 void Pokoj2::zarezerwuj() {

	 cout << "Podaj date wyjazdu (dzien, miesiac, rok): " << endl;
	 for (int i = 0; i < 3;i++) {
		 cin >> rezerawcja[i];
	 }					//WPISYWANIE DATY PRYJAZDU

	 //TUTAJ DO DOKONCZENIA WPISYWANIE DATY ODJAZDU




	 std::ofstream fs; //OTWIERANIE PLIKU TEKSTOWEGO
	 string osoby[2]{};
	 
	 string c = to_string(id)+".txt";
	 fs.open(c);
	 fs << "" << endl;

	 for (int i = 0; i < 2;i++) {
		 std::getline(std::cin,osoby[i]);
		 fs << i+1 << " " << osoby[i] << endl;
	 }

	 fs.close();
}