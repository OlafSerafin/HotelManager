#include "klasy.h"
int ID = 1;

int sprawdznieDostepnosci(int przyjazd, int wyjazd, int iloscOsob)
{
	if (iloscOsob == 1 || iloscOsob == 2)
	{

		return 2;//sprawdza pokój 1,2,3
	}
	else if(iloscOsob == 3)
	{
		//sprawdza pokój 4,5,6
	}
	else if (iloscOsob == 4)
	{
		//sprawdza pokój 7,8,9
	}
	return 0;
}

int przechwytywanieID()
{
	char id{};
	fstream plik;
	plik.open("id.txt", ios::in);
	if (plik.good())
	{
		plik.get(id);
		plik.close();
	}
	else
		cout << "Brak dostepu do pliku!" << endl;
	int ID = id - '0';

	ID++;

	plik.open("id.txt", ios::out);
	if (plik.good())
	{
		plik << ID;
	}
	else
		cout << "Brak dostepu do pliku!" << endl;
	
	return ID;
}

void tworzenieRezerwacji()
{
	int mp, dp, mw, dw, ig;

	cout << "Podaj miesiac przyjazdu: ";
	cin >> mp;
	cout << "Podaj dzien przyjazdu: ";
	cin >> dp;
	cout << "Podaj miesiac wyjazdu: ";
	cin >> mw;
	cout << "Podaj dzien wyjazdu: ";
	cin >> dw;
	cout << "Podaj ilosc gosci: ";
	cin >> ig;
	
	int dataPrzyjazdu = konwersja(dp, mp);
	int dataWyjazdu = konwersja(dw, mw);
	int dlugoscPobytu = dataWyjazdu - dataPrzyjazdu;
	int pokoj=sprawdznieDostepnosci(dataPrzyjazdu, dataWyjazdu, ig);
	if (pokoj == 0)
		cout << "Brak dostepnych pokoi";
	else
	{
		int ID = przechwytywanieID();
		Rezerwacja* rezerwacja = new Rezerwacja(ID, pokoj, ig, dataPrzyjazdu, dataWyjazdu);
	}

}

Rezerwacja::Rezerwacja(int id, int nrp, int ilosc, int dp, int dw) :
	ID(id),numerPokoju(nrp), iloscOsob(ilosc), dataPrzyjazdu(dp), dataWyjazdu(dw) 
{
	string filename = to_string(nrp) + ".txt";
	for (int i = dp; i <= dw; i++)
	{
		vector<string> lines;
		string line;
		int lineNumberToEdit = i;// Numer linii, któr¹ chcemy edytowaæ (np. 2 oznacza trzeci¹ liniê, indeksy od 0)
		lineNumberToEdit--;
		string newContent = to_string(id);

		// Otwieranie pliku do odczytu
		ifstream inputFile(filename);
		if (!inputFile.is_open()) {
			cerr << "Unable to open file for reading." << endl;
		}

		// Odczytanie ca³ego pliku do wektora linii
		while (getline(inputFile, line)) {
			lines.push_back(line);
		}
		inputFile.close(); // Zamkniêcie pliku po odczycie

		// Sprawdzanie, czy numer linii do edycji jest poprawny
		if (lineNumberToEdit < 0 || lineNumberToEdit >= lines.size()) {
			cerr << "Invalid line number." << endl;
		}

		// Modyfikacja odpowiedniej linii
		lines[lineNumberToEdit] = newContent;

		// Otwieranie pliku do zapisu (wyczyszczenie zawartoœci pliku)
		ofstream outputFile(filename);
		if (!outputFile.is_open()) {
			cerr << "Unable to open file for writing." << endl;
		}

		// Zapisanie zmienionej zawartoœci z powrotem do pliku
		for (const auto& modifiedLine : lines) {
			outputFile << modifiedLine << "\n";
		}
		outputFile.close(); // Zamkniêcie pliku po zapisie
	}
}
Opinia::Opinia()
{
	this->id = id;

}

Pokoj2::Pokoj2() { //DO POPRAWIENIA!!!!!!!
	this->id = ID;
	ID++;
	cout << "NUMER IDENTYFIKATORA KONSTRUKTORA : " << this->id<<endl;//A TU NIE POWINNO BYC PO PROSTU NUMERU REZERWACJI??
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
Pokoj3::Pokoj3()
{
	this->id = ID;
	ID++;
	cout << "NUMER REZERWACJI: " << ID << endl;
}
virtual void Pokoj3::zarezerwuj()
{
	int dp, mp, rp, dw, mw, rw;
	cout << "Podaj date przyjazdu (dzien, miesiac, rok):";
	cin.getline(dp, mp, rp);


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