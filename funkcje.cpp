#include "klasy.h"
using namespace std;
int ID = 1;

bool sprawdzhaslo(string haslo) {
	std::string proba;
	int proby = 10;
	cout << "Podaj haslo: ";
	cin >> proba;
	while (proba != haslo) {
		if (proby < 1) {
			cout << "Przekroczono ilosc prob\n";
			return 0;
		}
		system("cls");
		cout << "ZLE HASLO" << endl;
		cout << "Podaj haslo: ";
		cin.clear();
		cin.ignore();
		cin >> proba;
		proby--;
	}
	return 1;
}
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
	else cout << "Blad!" << endl;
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
		cout << "Brak dostepu do pliku!" << endl;
	int ID = stoi(id);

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

int sprawdzcene(int pokoj) 
{
	int cena = 0;
	string slowo;
	ifstream plik;
	std::ifstream fs; // DO OCZTYTU
	plik.open("ceny.txt");
	if (plik.good()) {
		for (int i = 1; i <= pokoj; i++) {
			plik >> slowo;
			cout << slowo[1] << endl;
		}
	}
	else
		cout << "cos pyklo nie tak :<";

		cena = (slowo[0] - 48) * 1000 + (slowo[1] - 48) * 100 + (slowo[2] - 48) * 10 + (slowo[3] - 48);

	plik.close();
	return cena;
}

void wyswietlanieRezerwacji() {
	string linia;
	int* id = new int;
	std::cin.clear();
	int pokoj = 0;
	while (std::cout << "Podaj numer rezerwacji: " && !(std::cin >> *id)) //SPRAWDZA CZY POPRAWNIE WPISANO NUMER
	{
		system("cls");
		std::cout << "Niepoprawny zapis numeru rezerwacji\n";
		std::cin.clear();
		std::cin.ignore();
	}
	system("cls");
	ifstream plik;
	plik.open("rezerwacje.txt");

	for (int i = 1;i <= *id;i++) {
		getline(plik,linia);

	}
	plik.close();

	if (linia[0] > 0) {
		pokoj = static_cast<int>(linia[0]) - 48;
		int cena = sprawdzcene(pokoj);
		system("cls");
		std::cout << "Numer rezerwacji: " << *id << endl;
		std::cout << "Numer pokoju: " << pokoj << endl;
		if (pokoj <= 3) {
			Pokoj2* pokoik = new Pokoj2(pokoj,cena);
			pokoik->wyszukajgoscia(*id);
			delete pokoik;
			listagosci(2, *id, linia);
		}

		else if (pokoj <= 6) {
			Pokoj3* pokoik = new Pokoj3(pokoj,cena);
			pokoik->wyszukajgoscia(*id);
			delete pokoik;
			listagosci(3, *id, linia);
		}
		else if (pokoj <= 9)
		{
			Pokoj4* pokoik = new Pokoj4(pokoj,cena);
			pokoik->wyszukajgoscia(*id);
			delete pokoik;
			listagosci(4, *id, linia);
		}
	}
	else
		cout << "Nie ma takiego numeru rezerwacji. ";
	delete id;
}


void dane(int przyjazd, int wyjazd, int cena) {
	std::cout << "Dzien przyjazdu (dzien.miesiac): " << konwersja_na_dzien(przyjazd)<<"."<<konwersja_na_miesiac(przyjazd) << std::endl;
	std::cout << "Dzien odjazdu (dzien.miesiac): " << konwersja_na_dzien(wyjazd) << "." << konwersja_na_miesiac(wyjazd) << std::endl;
	std::cout << "Ilosc dni (razem): " << wyjazd - przyjazd << std::endl;
	std::cout << "Cena: " << (wyjazd -przyjazd)*cena << std::endl;
}

void listagosci(int rozmiar_pokoju, int id, string linia) {

	std::cout << "Lista gosci:\n";
	ifstream plik2;
	plik2.open("rezerwacje.txt");
	for (int i = 1;i < id;i++) {
		std::getline(plik2, linia);
	}
	plik2 >> linia;
	for (int i = 0;i < rozmiar_pokoju;i++) {
		plik2 >> linia;
		if (linia[0] != '0') {
			std::cout << linia << " ";
			plik2 >> linia;
			std::cout << linia << endl;
		}
	}
	plik2.close();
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
	string dataPrzyjazd, dataWyjazd;
	size_t dotP;
	int dp, mp, dw, mw, ig;
	int miesiace[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
	do
	{
		do
		{
			do
			{
				cout << "Podaj date przyjazdu(dd.mm): ";
				cin >> dataPrzyjazd;

				dotP = dataPrzyjazd.find(".");
				if (dotP != 1 && dotP != 2)
				{
					cout << "Niewlasciwy foramat danych! Sproboj jeszcze raz." << endl;
				}
			} while (dotP != 1 && dotP != 2);
			dp = stoi(dataPrzyjazd.substr(0, dotP));
			mp = stoi(dataPrzyjazd.substr(dotP + 1));
			if (mp < 1 || mp>12 || dp<1 || dp>miesiace[mp - 1])
				cout << "Wprowadzona data nie istnieje! Sproboj jeszcze raz." << endl;
		} while (mp < 1 || mp>12 || dp<1 || dp>miesiace[mp - 1]);

		do
		{
			do
			{
				cout << "Podaj date wyjazdu(dd.mm): ";
				cin >> dataWyjazd;

				dotP = dataWyjazd.find(".");
				if (dotP != 1 && dotP != 2)
				{
					cout << "Niewlasciwy foramat danych! Sproboj jeszcze raz." << endl;
				}
			} while (dotP != 1 && dotP != 2);
			dw = stoi(dataWyjazd.substr(0, dotP));
			mw = stoi(dataWyjazd.substr(dotP + 1));
			if (mw < 1 || mw>12 || dw<1 || dw>miesiace[mw - 1])
				cout << "Wprowadzona data nie istnieje! Sproboj jeszcze raz." << endl;
		} while (mw < 1 || mw>12 || dw<1 || dw>miesiace[mw - 1]);

		if (konwersja(dp, mp) >= konwersja(dw, mw))
			cout << "Data wyjazdu nie moze byc przed data przyjazdu! Sproboj jeszcze raz." << endl;
	} while (konwersja(dp, mp) >= konwersja(dw, mw));

	do
	{
		cout << "Podaj ilosc gosci: ";
		cin >> ig;
		if (ig < 1 || ig>4)
		{
			cout << "Brak pokoi na podana ilosc gosci." << endl;
			cout << "Dostepne opcje to pokoj 2-osobowy, 3-osobowy i 4-osobowy." << endl;
			cout << "Sproboj jeszcze raz." << endl;
		}
	} while (ig < 1 || ig>4);

	
	int dataPrzyjazdu = konwersja(dp, mp);
	int dataWyjazdu = konwersja(dw, mw);
	int dlugoscPobytu = dataWyjazdu - dataPrzyjazdu;
	int pokoj=sprawdznieDostepnosci(dataPrzyjazdu, dataWyjazdu, ig);
	if (pokoj == 10)
		cout << "Brak dostepnych pokoi :("<<endl;
	else
	{
		cout << "Pokoj nr " << pokoj << " jest wolny" << endl;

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
			cout << "Blad!" << endl;
		int ID = przechwytywanieID();
		Rezerwacja* r = new Rezerwacja(ID, pokoj, ig, dataPrzyjazdu, dataWyjazdu);
		delete r;
		cout << "Rezerwacja zostala dokonana pomyslnie!" << endl;
		cout << "Aby zobaczyc szczegoly swojej rezerwacji wyszukaj jej przy pomocy twojego numeru rezerwacji!" << endl;
		cout << "Twoj numer rezerwacji: " << ID << endl;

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

Pokoj2::Pokoj2(int nr_pokoju, int cena)
{ 
	this->nr_pokoju = nr_pokoju;
	this->cena = cena;
}
Pokoj3::Pokoj3(int nr_pokoju, int cena) 
{
	this->nr_pokoju = nr_pokoju;
	this ->cena =cena;
}
Pokoj4::Pokoj4(int nr_pokoju, int cena)
{
	this->nr_pokoju = nr_pokoju;
		this->cena = cena;
}

int konwersja_na_miesiac(int dzien_roku) {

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
		default:
		{
			cout << "Bledne dane!!";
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
 
 void Pokoj13::zapis(int ig, int nrp)
 {
	 Gosc g1;
	 Gosc g2;
	 string imie, nazwisko;
	 cout << "Podaj imie pierwszego goscia: ";
	 cin >> imie;
	 cout << "Podaj nazwisko pierwszego goscia: ";
	 cin >> nazwisko;
	 g1.imie = imie;
	 g1.nazwisko = nazwisko;
	 if (ig > 1)
	 {
		 cout << "Podaj imie drugiego goscia: ";
		 cin >> imie;
		 cout << "Podaj nazwisko drugiego goscia: ";
		 cin >> nazwisko;
		 g2.imie = imie;
		 g2.nazwisko = nazwisko;
	 }
	 ofstream rezerwacje("rezerwacje.txt", ios_base::app);
	 if (rezerwacje.good())
	 {
		 rezerwacje << nrp << " " << g1.imie << " " << g1.nazwisko << " " << g2.imie << " " << g2.nazwisko << endl;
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
	 if (ig == 3)
	 {
		cout << "Podaj imie trzeciego goscia: ";
		cin >> imie;
		cout << "Podaj nazwisko trzeciego goscia: ";
		cin >> nazwisko;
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
 void zmianaRezerwacji()
 {
	 Gosc g1;
	 Gosc g2;
	 Gosc g3;
	 Gosc g4;
	 int numerRezerwacji{}, iloscGosci{};
	 wyswietlanieRezerwacji();
	 cout << endl;
	 cout << "Wprowadz dane jeszcze raz"<<endl;
	 cout << "Podaj numer rezerwacji: ";
	 cin >> numerRezerwacji;
	 string imie, nazwisko, numerPokoju;
	 ifstream plik("rezerwacje.txt"); // Otwieramy plik do odczytu
	 if (!plik) {
		 cerr << "Nie mozna zmienic rezerwacji" << endl;
		 return;
	 }

	 vector<string> linie;
	 string linia;
	 while (getline(plik, linia)) {
		 linie.push_back(linia);
	 }
	 plik.close();

	 // Sprawdzenie, czy podana linia istnieje
	 if (numerRezerwacji < 1 || numerRezerwacji > linie.size()) {
		 cerr << "Blad" << endl;
		 return;
	 }
	 cout << "Podaj ilosc gosci: ";
	 cin >> iloscGosci;
	 cout << "Podaj numer pokoju: ";
	 cin >> numerPokoju;
	 if (iloscGosci == 2)
	 {

		 cout << "Podaj imie pierwszego goscia: ";
		 cin >> imie;
		 cout << "Podaj nazwisko pierwszego goscia: ";
		 cin >> nazwisko;
		 g1.imie = imie;
		 g1.nazwisko = nazwisko;
		 cout << "Podaj imie drugiego goscia: ";
		 cin >> imie;
		 cout << "Podaj nazwisko drugiego goscia: ";
		 cin >> nazwisko;
		 g2.imie = imie;
		 g2.nazwisko = nazwisko;
		 linie[numerRezerwacji - 1] = numerPokoju + " " + g1.imie + " " + g1.nazwisko + " " + g2.imie + " " + g2.nazwisko;
	 }
	 else if (iloscGosci == 3)
	 {

		 cout << "Podaj imie pierwszego goscia: ";
		 cin >> imie;
		 cout << "Podaj nazwisko pierwszego goscia: ";
		 cin >> nazwisko;
		 g1.imie = imie;
		 g1.nazwisko = nazwisko;
		 cout << "Podaj imie drugiego goscia: ";
		 cin >> imie;
		 cout << "Podaj nazwisko drugiego goscia: ";
		 cin >> nazwisko;
		 g2.imie = imie;
		 g2.nazwisko = nazwisko;
		 cout << "Podaj imie trzeciego goscia: ";
		 cin >> imie;
		 cout << "Podaj nazwisko trzeciego goscia: ";
		 cin >> nazwisko;
		 g3.imie = imie;
		 g3.nazwisko = nazwisko;

		 linie[numerRezerwacji - 1] = numerPokoju + " " + g1.imie + " " + g1.nazwisko + " " + g2.imie + " " + g2.nazwisko + " " + g3.imie + " " + g3.nazwisko;
	 }
	 else if (iloscGosci == 4)
	 {
		cout << "Podaj imie pierwszego goscia: ";
		 cin >> imie;
		 cout << "Podaj nazwisko pierwszego goscia: ";
		 cin >> nazwisko;
		 g1.imie = imie;
		 g1.nazwisko = nazwisko;
		 cout << "Podaj imie drugiego goscia: ";
		 cin >> imie;
		 cout << "Podaj nazwisko drugiego goscia: ";
		 cin >> nazwisko;
		 g2.imie = imie;
		 g2.nazwisko = nazwisko;
		 cout << "Podaj imie trzeciego goscia: ";
		 cin >> imie;
		 cout << "Podaj nazwisko trzeciego goscia: ";
		 cin >> nazwisko;
		 g3.imie = imie;
		 g3.nazwisko = nazwisko;
		 cout << "Podaj imie czwartego goscia: ";
		 cin >> imie;
		 cout << "Podaj nazwisko czwartego goscia: ";
		 cin >> nazwisko;
		 g4.imie = imie;
		 g4.nazwisko = nazwisko;
		 linie[numerRezerwacji - 1] = numerPokoju + " " + g1.imie + " " + g1.nazwisko + " " + g2.imie + " " + g2.nazwisko + " " + g3.imie + " " + g3.nazwisko + " " + g4.imie + " " + g4.nazwisko;
	 }
	 else
		 cout << "Blad";
				
	 ofstream plik1("rezerwacje.txt"); // Otwieramy plik do zapisu
	 if (!plik1) {
		 cerr << "Nie mozna aktualnie zmienic rezerwacji" << endl;
		 return;
	 }
	 for (const auto& ln : linie)
	 {
		 plik1 << ln << endl;
	 }
	 plik1.close();
 }