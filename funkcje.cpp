#include "klasy.h"
using namespace std;
int ID = 1;

bool sprawdzaniePokoju(int p, int w, int nrPokoju)
{
	string plik = to_string(nrPokoju) + ".txt";
	fstream pokoj(plik);
	string x;
	int licznik{};
	if (pokoj.good())
	{
		for (int i = 1; i < p; i++)
		{
			pokoj >> x;
		}
		for (int i = p; i <= w; i++)
		{
			pokoj >> x;
			int y = stoi(x);
			licznik += y;
		}
		pokoj.close();

	}
	else std::cout << "Blad!" << endl;
	if (licznik == 0)
		return 1;
	else
		return 0;
}
int sprawdzaniePoprawnosciDaty(int dp, int dw, int mp, int mw)
{
	if ((mw - mp < 0) || (mw == mp && dw - dp < 0)|| mp > 12 || mw > 12 || ((mp == 2 || mw == 2) && (dp > 28 || dw > 28))|| ((mp < 8 || mw < 8) && ((mp % 2 != 0 || mw % 2 != 0) && (dp > 31 || dw > 31) || (mp % 2 == 0 || mw % 2 == 0) && (dp > 30 || dw > 30)))|| ((mp >= 8 || mw >= 8) && ((mp % 2 != 0 || mw % 2 != 0) && (dp > 30 || dw > 30) || (mp % 2 == 0 || mw % 2 == 0) && (dp > 31 || dw > 31))))
	{
		throw runtime_error("Niepoprawne dane");
	}
	return 1;
}

int sprawdznieDostepnosci(int przyjazd, int wyjazd, int iloscOsob)
{
	int x{};
	switch (iloscOsob)
	{
	case 1:
	{
		x = 1;
		break;
	}
	case 2:
	{
		x = 1;
		break;
	}
	case 3:
	{
		x = 4;
		break;
	}
	case 4:
	{
		x = 7;
		break;
	}
	}
	while (sprawdzaniePokoju(przyjazd, wyjazd, x) == false && x < 10)
	{
		x++;
	}
	return x;
}

int przechwytywanieID()
{
	string id{};
	fstream plik;
	plik.open("id.txt", ios::in);
	if (plik.good())
	{
		getline(plik,id);
		plik.close();
	}
	else
		std::cout << "Brak dostepu do pliku!" << endl;
	int ID = stoi(id);

	ID++;

	plik.open("id.txt", ios::out);
	if (plik.good())
	{
		plik << ID;
	}
	else
		std::cout << "Brak dostepu do pliku!" << endl;
	
	return ID;
}

void wyswietlanieRezerwacji() {
	string linia;
	int id;
	int pokoj;
	std::cout << "Podaj numer id: ";
	std::cin >> id;
	ifstream plik;
	plik.open("rezerwacje.txt");
	for (int i = 1;i <= id;i++) {
		getline(plik,linia);

	}
	plik.close();
	
	pokoj = static_cast<int>(linia[0]) - 48;
	std::cout << "Numer pokoju " << pokoj << endl;

	if(pokoj <=3){
			Pokoj2 * pokoik = new Pokoj2(pokoj);
			pokoik->wyszukajgoscia(id);
			delete pokoik;
			std::cout << "Lista gosci:\n";
			ifstream plik2;
			plik2.open("rezerwacje.txt");
			for (int i = 1;i < id;i++) {
				getline(plik2, linia);
			}
			plik2 >> linia;
			for (int i = 0;i < 2;i++) {
				plik2 >> linia;
				if (linia[0] != '0') {
					std::cout << linia << " ";
					plik2 >> linia;
					std::cout << linia << endl;
				}
			}
			plik2.close();
	}

	else if (pokoj <= 6) {
		Pokoj3 *pokoik = new Pokoj3(pokoj);
		pokoik->wyszukajgoscia(id);
		delete pokoik;
		std::cout << "Lista gosci:\n";
		ifstream plik2;
		plik2.open("rezerwacje.txt");
		for (int i = 1;i < id;i++) {
			getline(plik2, linia);
		}
		plik2 >> linia;
		for (int i = 0;i < 3;i++) {
			plik2 >> linia;
			if (linia[0] != '0') {
				std::cout << linia << " ";
				plik2 >> linia;
				std::cout << linia << endl;
			}
		}
		plik2.close();
	}
	else if (pokoj <= 9)
	{
		Pokoj4* pokoik = new Pokoj4(pokoj);
		pokoik->wyszukajgoscia(id);
		delete pokoik;
		std::cout << "Lista gosci:\n";
		ifstream plik2;
		plik2.open("rezerwacje.txt");
		for (int i = 1;i < id;i++) {
			getline(plik2, linia);
		}
		plik2 >> linia;
		for (int i = 0;i < 4;i++) {
			plik2 >> linia;
			if (linia[0] != '0') {
				std::cout << linia << " ";
				plik2 >> linia;
				std::cout << linia << endl;
			}
		}
		plik2.close();
	}
}

void dane(int przyjazd, int wyjazd, int cena) {
	std::cout << "Dzien przyjazdu: " << przyjazd << std::endl;
	std::cout << "Dzien odjazdu: " << wyjazd << std::endl;
	std::cout << "Razem: " << wyjazd - przyjazd << std::endl;
	std::cout << "Cena: " << (wyjazd -przyjazd)*cena << std::endl;
}

void Pokoj2::wyszukajgoscia(int numer_rezerwacji) {
	int cenazadzien = this->cena;
	int przyjazd = 1;
	int wyjazd =1;
	string slowo;
	std::ifstream fs; // DO OCZTYTU
	string* c = new string;
	*c = to_string(this->nr_pokoju) + ".txt";

	fs.open(*c);
	delete c;
	bool znaleziono = 0;
	char* str = nullptr;
	if (fs.is_open()) {

		while (!fs.eof()) {
			//WYSZUKUJE KOLEJNE SLOWA
			fs >> slowo;
			if ((slowo[2] - 48)+10*(slowo[1]-48) + 100* (slowo[0] - 48) == numer_rezerwacji)
			{
				break;
			}
			przyjazd++;
		}
		wyjazd = przyjazd -1;
			while (!fs.eof()) {
			if ((slowo[2] - 48) + 10 * (slowo[1] - 48) + 100 * (slowo[0] - 48) != numer_rezerwacji) {
				break;
			}
			fs >> slowo;
			wyjazd++;
		}
			dane(przyjazd, wyjazd, cenazadzien);
	}
	else std::cout << "Niepoprawny numer rezerwacji.\n";

	fs.close();
}

void Pokoj3::wyszukajgoscia(int numer_rezerwacji) {
	int cenazadzien = this->cena;
	int przyjazd = 1;
	int wyjazd = 1;
	string slowo;
	std::ifstream fs; // DO OCZTYTU
	string* c = new string;
	*c = to_string(this->nr_pokoju) + ".txt";
	fs.open(*c);
	delete c;
	bool znaleziono = 0;
	char* str = nullptr;
	if (fs.is_open()) {

		while (!fs.eof()) {
			//WYSZUKUJE KOLEJNE SLOWA
			fs >> slowo;
			if ((slowo[2] - 48) + 10 * (slowo[1] - 48) + 100 * (slowo[0] - 48) == numer_rezerwacji)
			{
				break;
			}

			przyjazd++;
		}
		wyjazd = przyjazd - 1;
		while (!fs.eof()) {
			if ((slowo[2] - 48) + 10 * (slowo[1] - 48) + 100 * (slowo[0] - 48) != numer_rezerwacji) {
				break;
			}
			fs >> slowo;
			wyjazd++;
		}
		dane(przyjazd, wyjazd, cenazadzien);
	}
	else std::cout << "Niepoprawny numer rezerwacji.\n";
	fs.close();
	
}
void Pokoj4::wyszukajgoscia(int numer_rezerwacji)
{
	int cenazadzien = this->cena;
	int przyjazd = 1;
	int wyjazd = 1;
	string slowo;
	std::ifstream fs; // DO OCZTYTU
	string* c = new string;
	*c = to_string(this->nr_pokoju) + ".txt";
	fs.open(*c);
	delete c;
	bool znaleziono = 0;
	char* str = nullptr;
	if (fs.is_open()) {

		while (!fs.eof()) {
			//WYSZUKUJE KOLEJNE SLOWA
			fs >> slowo;
			if ((slowo[2] - 48) + 10 * (slowo[1] - 48) + 100 * (slowo[0] - 48) == numer_rezerwacji)
			{
				break;
			}

			przyjazd++;
		}
		wyjazd = przyjazd - 1;
		while (!fs.eof()) {
			if ((slowo[2] - 48) + 10 * (slowo[1] - 48) + 100 * (slowo[0] - 48) != numer_rezerwacji) {
				break;
			}
			fs >> slowo;
			wyjazd++;
		}
		dane(przyjazd, wyjazd, cenazadzien);
	}
	else std::cout << "Niepoprawny numer rezerwacji.\n";

	fs.close();
}
void tworzenieRezerwacji()
{
	int mp{}, dp{}, mw{}, dw{}, ig{};
	while (true) {
		
		std::cout << "Podaj miesiac przyjazdu: ";
		std::cin >> mp;
		std::cout << "Podaj dzien przyjazdu: ";
		std::cin >> dp;
		try
		{
			std::cout << "Podaj miesiac wyjazdu: ";
			std::cin >> mw;
			std::cout << "Podaj miesiac wyjazdu: ";
			std::cin >> dw;

			sprawdzaniePoprawnosciDaty(dp, dw, mp, mw);
		}
		catch (exception& e)
		{
			std::cout << e.what() << endl;
			Sleep(2000);
			system("cls");
			continue;
		}
		break;
	}
//To jest do poprawy
	std::cout << "Podaj ilosc gosci: ";
	std::cin >> ig;
	
	int dataPrzyjazdu = konwersja(dp, mp);
	int dataWyjazdu = konwersja(dw, mw);
	int dlugoscPobytu = dataWyjazdu - dataPrzyjazdu;
	int pokoj=sprawdznieDostepnosci(dataPrzyjazdu, dataWyjazdu, ig);
	if (pokoj == 10)
		std::cout << "Brak dostepnych pokoi :("<<endl;
	else
	{
		std::cout << "Pokoj nr " << pokoj << " jest wolny" << endl;

		if (pokoj <= 3)
		{
			Pokoj13 p;
			p.zapis(ig, pokoj);
		}
		else if (pokoj <= 6)
		{
			Pokoj46 p;
			p.zapis(ig, pokoj);
		}
		else if (pokoj <= 9)
		{
			Pokoj79 p;
			p.zapis(ig, pokoj);
		}
		else 
			std::cout << "Blad!" << endl;
		int ID = przechwytywanieID();
		Rezerwacja* r = new Rezerwacja(ID, pokoj, ig, dataPrzyjazdu, dataWyjazdu);
		delete r;
		std::cout << "Rezerwacja zostala dokonana pomyslnie!" << endl;
		std::cout << "Aby zobaczyc szczegoly swojej rezerwacji wyszukaj jej przy pomocy twojego numeru rezerwacji!" << endl;
		std::cout << "Twój numer rezerwacji: " << ID << endl;

	}

}


Rezerwacja::Rezerwacja(int id, int nrp, int ilosc, int dp, int dw) :
	ID(id),numerPokoju(nrp), iloscOsob(ilosc), dataPrzyjazdu(dp), dataWyjazdu(dw) 
{
	string filename = to_string(nrp) + ".txt";
	string newContent{};
	if (id < 10)
	{
		newContent = "00"+to_string(id);
	}
	else if (id < 100)
	{
		newContent = "0" + to_string(id);
	}
	else
	{
		newContent = to_string(id);
	}
	for (int i = dp; i <= dw; i++)
	{
		vector<string> lines;
		string line;
		int lineNumberToEdit = i;// Numer linii, któr¹ chcemy edytowaæ (np. 2 oznacza trzeci¹ liniê, indeksy od 0)
		lineNumberToEdit--;
		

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
Gosc::Gosc(string i="0", string n="0") :imie(i), nazwisko(n) {}

Pokoj2::Pokoj2(int nr_pokoju)
{ 
	this->nr_pokoju = nr_pokoju;
	this->cena = 250;
}
Pokoj3::Pokoj3(int nr_pokoju) 
{
	this->nr_pokoju = nr_pokoju;
	this ->cena =375;
}
Pokoj4::Pokoj4(int nr_pokoju)
{
	this->nr_pokoju = nr_pokoju;
		this->cena = 500;
}

int konwersja_na_miesiac(int dzien_roku) {

	//SMIERC
	if (dzien_roku<=31)
		return 1;
	else if (dzien_roku <= 59)
		return 2;
	else if (dzien_roku <= 90)
		return 3;
	else if (dzien_roku <= 120)
		return 4;
	else if (dzien_roku <= 151)
		return 5;
	else if (dzien_roku <= 181)
		return 6;
	else if (dzien_roku <= 212)
		return 7;
	else if (dzien_roku <= 243)
		return 8;
	else if (dzien_roku <= 273)
		return 9;
	else if (dzien_roku <= 304)
		return 10;
	else if (dzien_roku <= 334)
		return 11;
	else if (dzien_roku <= 365)
		return 12;

}

int konwersja_na_dzien(int dzien_roku) {
	if (dzien_roku <= 31)
		return dzien_roku;
	else if (dzien_roku <= 59)
		return dzien_roku - 31;
	else if (dzien_roku <= 90)
		return dzien_roku - 59;
	else if (dzien_roku <= 120)
		return dzien_roku - 90;
	else if (dzien_roku <= 151)
		return dzien_roku - 120;
	else if (dzien_roku <= 181)
		return dzien_roku - 151;
	else if (dzien_roku <= 212)
		return dzien_roku - 181;
	else if (dzien_roku <= 243)
		return dzien_roku - 212;
	else if (dzien_roku <= 273)
		return dzien_roku - 243;
	else if (dzien_roku <= 304)
		return dzien_roku - 273;
	else if (dzien_roku <= 334)
		return dzien_roku - 304;
	else if (dzien_roku <= 365)
		return dzien_roku - 334;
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
		return x + dzien;
		}
	}
 int dlugosc(int dp, int mp, int dw, int mw)
 {
	 int przyjazd = konwersja(dp, mp);
	 int wyjazd = konwersja(dw, mw);
	 return wyjazd - przyjazd;
 }
 
 void Pokoj13::zapis(int ig, int nrp)
 {
	 Gosc g1;
	 Gosc g2;
	 string imie, nazwisko;
	 std::cout << "Podaj imie pierwszego goscia: ";
	 std::cin >> imie;
	 std::cout << "Podaj nazwisko pierwszego goscia: ";
	 std::cin >> nazwisko;
	 g1.imie = imie;
	 g1.nazwisko = nazwisko;
	 if (ig > 1)
	 {
		 std::cout << "Podaj imie drugiego goscia: ";
		 std::cin >> imie;
		 std::cout << "Podaj nazwisko drugiego goscia: ";
		 std::cin >> nazwisko;
		 g2.imie = imie;
		 g2.nazwisko = nazwisko;
	 }
	 ofstream rezerwacje("rezerwacje.txt", ios_base::app);
	 if (rezerwacje.good())
	 {
		 rezerwacje << nrp << " " << g1.imie << " " << g1.nazwisko << " " << g2.imie << " " << g2.nazwisko << std::endl;
	 }
	 else 
		 cout << "Blad!" << endl;
 }

 void Pokoj46::zapis(int ig, int nrp)
 {
	 Gosc g1;
	 Gosc g2;
	 Gosc g3;
	 string imie, nazwisko;
	 std::cout << "Podaj imie pierwszego goscia: ";
	 std::cin >> imie;
	 std::cout << "Podaj nazwisko pierwszego goscia: ";
	 std::cin >> nazwisko;
	 g1.imie = imie;
	 g1.nazwisko = nazwisko;
	 if (ig >= 2)
	 {
		 std::cout << "Podaj imie drugiego goscia: ";
		 std::cin >> imie;
		 std::cout << "Podaj nazwisko drugiego goscia: ";
		 std::cin >> nazwisko;
		 g2.imie = imie;
		 g2.nazwisko = nazwisko;
	 }
	 if (ig == 3)
	 {
		std::cout << "Podaj imie trzeciego goscia: ";
		std::cin >> imie;
		 std::cout << "Podaj nazwisko trzeciego goscia: ";
		 std::cin >> nazwisko;
		 g3.imie = imie;
		 g3.nazwisko = nazwisko;
	 }
	 ofstream rezerwacje("rezerwacje.txt", ios_base::app);
	 if (rezerwacje.good())
	 {
		 rezerwacje << nrp << " " << g1.imie << " " << g1.nazwisko << " " << g2.imie << " " << g2.nazwisko << " " << g3.imie << " " << g3.nazwisko << endl;
	 }
	 else 
		 cout << "Blad!" << endl;
 }

 void Pokoj79::zapis(int ig, int nrp)
 {
	 Gosc g1;
	 Gosc g2;
	 Gosc g3;
	 Gosc g4;
	 string imie, nazwisko;
	 cout << "Podaj imie pierwszego goscia: ";
	 cin >> imie;
	 cout << "Podaj nazwisko pierwszego goscia: ";
	 cin >> nazwisko;
	 g1.imie = imie;
	 g1.nazwisko = nazwisko;
	 if (ig >= 2)
	 {
		 cout << "Podaj imie drugiego goscia: ";
		 cin >> imie;
		 cout << "Podaj nazwisko drugiego goscia: ";
		 cin >> nazwisko;
		 g2.imie = imie;
		 g2.nazwisko = nazwisko;
	 }
	 if (ig >= 3)
	 {
		 cout << "Podaj imie trzeciego goscia: ";
		 cin >> imie;
		 cout << "Podaj nazwisko trzeciego goscia: ";
		 cin >> nazwisko;
		 g3.imie = imie;
		 g3.nazwisko = nazwisko;
	 }
	 if (ig == 4)
	 {
		 cout << "Podaj imie czwartego goscia: ";
		 cin >> imie;
		 cout << "Podaj nazwisko czwartego goscia: ";
		 cin >> nazwisko;
		 g4.imie = imie;
		 g4.nazwisko = nazwisko;
	 }
	 ofstream rezerwacje("rezerwacje.txt", ios_base::app);
	 if (rezerwacje.good())
	 {
		 rezerwacje << nrp << " " << g1.imie << " " << g1.nazwisko << " " << g2.imie << " " << g2.nazwisko << " " << g3.imie << " " << g3.nazwisko << " " << g4.imie << " " << g4.nazwisko << endl;
	 }
	 else cout << "Blad!" << endl;
 }