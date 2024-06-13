#include "klasy.h"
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
	else cout << "Blad!" << endl;
	if (licznik == 0)
		return 1;
	else
		return 0;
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

void wyswietlanieRezerwacji() {
	string linia;
	int id;
	int pokoj;
	cout << "Podaj numer id: ";
	cin >> id;
	ifstream plik;
	plik.open("rezerwacje.txt");
	for (int i = 1;i <= id;i++) {
		getline(plik,linia);

	}
	plik.close();
	pokoj = static_cast<int>(linia[0]) - 48;

	if(pokoj <=3){
			Pokoj2 * pokoik = new Pokoj2(pokoj);
			pokoik->wyszukajgoscia(id);
			delete pokoik;
			cout << "Lista gosci:\n";
			ifstream plik2;
			plik2.open("rezerwacje.txt");
			for (int i = 1;i < id;i++) {
				getline(plik2, linia);
			}
			plik2 >> linia;
			for (int i = 0;i < 2;i++) {
				plik2 >> linia;
				cout << linia << " ";
				plik2 >> linia;
				cout << linia << endl;
			}
			plik2.close();
	}

	else if (pokoj <= 6) {
		Pokoj3 *pokoik = new Pokoj3(pokoj);
		pokoik->wyszukajgoscia(id);
		delete pokoik;
		cout << "Lista gosci:\n";
		ifstream plik2;
		plik2.open("rezerwacje.txt");
		for (int i = 1;i < id;i++) {
			getline(plik2, linia);
		}
		plik2 >> linia;
		for (int i = 0;i < 3;i++) {
			plik2 >> linia;
			cout << linia << " ";
			plik2 >> linia;
			cout << linia << endl;
		}
		plik2.close();
	}
}

void dane(int dlugosc_pobytu, int cena) {
	cout << "Ilosc dni: " << dlugosc_pobytu << std::endl;
	cout << "Cena: " << dlugosc_pobytu * cena << std::endl;
}
void Pokoj2::wyszukajgoscia(int numer_rezerwacji) {
	int cenazadzien = this->cena;
	int przyjazd = 1;
	int wyjazd =1;
	string slowo;
	std::ifstream fs; // DO OCZTYTU
	string* c = new string;
	*c = to_string(numer_rezerwacji) + ".txt";
	fs.open(*c);
	delete c;
	bool znaleziono = 0;
	char* str = nullptr;
	cout << "\n\n\n";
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
		przyjazd /= 5;
		while (!fs.eof()) {
			if ((slowo[2] - 48) + 10 * (slowo[1] - 48) + 100 * (slowo[0] - 48) != numer_rezerwacji) {
				break;
			}
			fs >> slowo;
			wyjazd++;
		}
	}
	else cout << "Cos poszlo ni tak :<";

	fs.close();
	dane(wyjazd - przyjazd - 1, cenazadzien);
}

void Pokoj3::wyszukajgoscia(int numer_rezerwacji) {
	int cenazadzien = this->cena;
	int przyjazd = 1;
	int wyjazd = 1;
	string slowo;
	std::ifstream fs; // DO OCZTYTU
	string* c = new string;
	*c = to_string(numer_rezerwacji) + ".txt";
	fs.open(*c);
	delete c;
	bool znaleziono = 0;
	char* str = nullptr;
	cout << "\n\n\n";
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
		przyjazd /= 5;
		while (!fs.eof()) {
			if ((slowo[2] - 48) + 10 * (slowo[1] - 48) + 100 * (slowo[0] - 48) != numer_rezerwacji) {
				break;
			}
			fs >> slowo;
			wyjazd++;
		}
	}
	else cout << "Cos poszlo ni tak :<";

	fs.close();
	dane(wyjazd - przyjazd - 1, cenazadzien);
}
void Pokoj4::wyszukajgoscia(int numer_rezerwacji)
{
	int cenazadzien = this->cena;
	int przyjazd = 1;
	int wyjazd = 1;
	string slowo;
	std::ifstream fs; // DO OCZTYTU
	string* c = new string;
	*c = to_string(numer_rezerwacji) + ".txt";
	fs.open(*c);
	delete c;
	bool znaleziono = 0;
	char* str = nullptr;
	cout << "\n\n\n";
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
		przyjazd /= 5;
		while (!fs.eof()) {
			if ((slowo[2] - 48) + 10 * (slowo[1] - 48) + 100 * (slowo[0] - 48) != numer_rezerwacji) {
				break;
			}
			fs >> slowo;
			wyjazd++;
		}
	}
	else cout << "Cos poszlo ni tak :<";

	fs.close();
	dane(wyjazd - przyjazd - 1, cenazadzien);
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
		cout << "Twój numer rezerwacji: " << ID << endl;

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

Opinia::Opinia(int id, int caloksztalt, int czystosc, int obsluga, int lokalizacja, int cena)
{
	this->id = id;
	this->caloksztalt = caloksztalt;
	this->czystosc = czystosc;
	this->obsluga = obsluga;
	this->lokalizacja = lokalizacja;
	this->cena = cena;
}
Opinia::~Opinia()
{

}
void tworzenieOpinii()
{	
	int numer_rezerwacji{}, caloksztalt{}, czystosc{}, obsluga{}, lokalizacja{}, cena{};
	cout << "Podaj numer rezerwacji: ";
	cin >> numer_rezerwacji;
	cout << "Ocen swoj pobyt w skali 1-5: ";
	cin >> caloksztalt;
	cout << "Ocen czystosc w skali 1-5: ";
	cin >> czystosc;
	cout << "Ocen obsluge w skali 1-5: ";
	cin >> obsluga;
	cout << "Ocen lokalizacje w skali 1-5: ";
	cin >> lokalizacja;
	cout << "Ocen cene w skali 1-5: ";
	cin >> cena;
	Opinia opinia = Opinia(numer_rezerwacji, caloksztalt, czystosc, obsluga, lokalizacja, cena);
	fstream file;
	file.open("opinie.txt", ios::out | ios::app);
	if (file.good())
	{	
		file<<opinia.id<<" " <<opinia.caloksztalt<<" " << opinia.czystosc <<" " << opinia.obsluga <<" "<< opinia.lokalizacja << " " << opinia.cena << endl;
		cout << "Dodano opinie" << endl;
	}
	else
	{
		cout << "Nie mozna aktualnie dodac opinii. Sprobuj ponownie pozniej." << endl;
	}
	
	file.close();
}

Pokoj2::Pokoj2(int nr_pokoju)
{ 
	this->nr_pokoju = nr_pokoju;
}
Pokoj3::Pokoj3(int nr_pokoju) 
{
	this->nr_pokoju = nr_pokoju;
}
Pokoj4::Pokoj4(int nr_pokoju)
{
	this->nr_pokoju = nr_pokoju;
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