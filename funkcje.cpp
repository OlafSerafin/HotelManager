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

 void Pokoj2::wyszukajgoscia(int numer_rezerwacji) {
	 string slowo;
	 std::ifstream fs; // DO OCZTYTU
	 string* c = new string;
	 *c = to_string(this->id) + ".txt";
	 fs.open(*c);
	 delete c;
	 bool znaleziono = 0;
	 char* str = nullptr;
	 cout << "\n\n\n";
	 if (fs.is_open()) {

		 int i = 5;
		 while (!fs.eof()) {
										//WYSZUKUJE KOLEJNE SLOWA
			 fs >> slowo;
			 cout <<slowo << " " << static_cast<int>(slowo[0]) << endl;
			 if (i == 6) {


				 cout << "NUMER REZERWACJI: " << slowo << endl;

				 if (numer_rezerwacji == static_cast<int>(slowo[0]) -48 ){
				 
					 cout << "ZNALEZIONO REZERWACJE!!!";
				 }
				 i = 0;
			 }
			 i++;
		 }
		 //TUTAJ TJESZCE DO ZROBIENIA
	 }
	 else cout << "Cos poszlo ni tak :<";
 }
 int konwersja(int dzien, int miesiac)
 {
	 int x{};

	 switch (miesiac)

	 {
	 case 1:
	 {
		 x = 0;
		 break;
	 }
	 case 2:
	 {
		 x = 31;
		 break;
	 }
	 case 3:
	 {
		 x = 59;
		 break;
	 }
	 case 4:
	 {
		 x = 90;
		 break;
	 }
	 case 5:
	 {
		 x = 120;
		 break;
	 }
	 case 6:
	 {
		 x = 151;
		 break;
	 }
	 case 7:
	 {
		 x = 181;
		 break;
	 }
	 case 8:
	 {
		 x = 212;
		 break;
	 }
	 case 9:
	 {
		 x = 243;
		 break;
	 }
	 case 10:
	 {
		 x = 273;
		 break;
	 }
	 case 11:
	 {
		 x = 304;
		 break;
	 }
	 case 12:
	 {
		 x = 334;
		 break;
	 }
	 }
	 return x + dzien;
 }
 int dlugosc(int dp, int mp, int dw, int mw)
 {
	 int przyjazd = konwersja(dp, mp);
	 int wyjazd = konwersja(dw, mw);
	 return wyjazd - przyjazd;
 }