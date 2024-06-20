#include <iostream>
#include "dane.h"
#include<Windows.h>
#include "klasy.h"

using namespace std;

int main()

{
	if (!sprawdzhaslo(sekretnehaslo)) {
		return 0;
	}
	//SPRAWDZANIE HASLA UKRYTEGO W dane.h

	system("cls");
	while (true)//MENU GLOWNE DZIALA NA ZASADZIE PETLI KTORA BEDZIE MIALA ROZNE ROZGALEZIENIA
	{
		cout << "Witamy Cie w naszym hotelu!!!" << endl;
		cout << endl;
		cout << "1 - " << "Zarezerwuj pokoj" << endl;
		cout << "2 - " << "Zmien rezerwacje" << endl;
		cout << "3 - " << "Wyswietl rezerwacje" << endl;
		cout << "4 - " << "Wyjscie" << endl;
		while (true)
		{
			if (GetAsyncKeyState('1') & 0x8000)
			{
				system("cls");//WYGASZA MENU I PRZECHODZI DO WYBRANEJ OPCJI
				FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
				tworzenieRezerwacji();
				cout << "Nacisnij ESC, aby powrocic" << endl;
				while (true) //POWROT DO MENU GLOWNEGO
				{
					if (GetAsyncKeyState(VK_ESCAPE))
					{
						system("cls");
						break;
					}
				}
				break;
			}
			if (GetAsyncKeyState('2') & 0x8000)
			{
				system("cls");//WYGASZA MENU I PRZECHODZI DO WYBRANEJ OPCJI
				FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
				zmianaRezerwacji();
				cout << "Nacisnij ESC, aby powrocic" << endl;
				while (true) //POWROT DO MENU GLOWNEGO
				{
					if (GetAsyncKeyState(VK_ESCAPE))
					{
						system("cls");
						break;
					}
				}
				break;
			}
			else if (GetAsyncKeyState('3') & 0x8000)
			{
				system("cls");
				FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
				wyswietlanieRezerwacji();
				cout << "Nacisnij ESC, aby powrocic" << endl;
				while (true) //POWROT DO MENU GLOWNEGO
				{
					if (GetAsyncKeyState(VK_ESCAPE))
					{
						system("cls");
						break;
					}
				}
				system("cls");
				break;
			}
			else if (GetAsyncKeyState('4') & 0x8000)
			{
				system("cls");
				FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
				cout << "Czy na pewno chcesz wyjsc?" << endl;
				cout << endl;
				cout << "Tak - T" << endl;
				cout << "Nie - N" << endl;
				while (true)
				{
					if (GetAsyncKeyState('t') || GetAsyncKeyState('T'))
					{
						exit(0);
					}
					else if (GetAsyncKeyState('n') || GetAsyncKeyState('N'))
					{
						system("cls");
						break;
					}
				}
				break;
			}
			
		}



	}
}