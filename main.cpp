#include <iostream>
#include<Windows.h>
#include "klasy.h"

using namespace std;

int main()
{
	while (true)//MENU GLOWNE DZIALA NA ZASADZIE PETLI KTORA BEDZIE MIALA ROZNE ROZGALEZIENIA
	{
		cout << "Witamy Cie w naszym hotelu!!!" << endl;
		cout << endl;
		cout << "Zarezerwuj pokoj - 1" << endl;
		cout << "Zmien rezerwacje - 2" << endl;
		cout << "Wyswietl rezerwacje - 3" << endl;
		cout << "Ocen swoj pobyt - 4" << endl;
		cout << "Zobacz opinie - 5" << endl;
		cout << "Wyjscie - 6" << endl;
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
			else if (GetAsyncKeyState('2') & 0x8000)
			{
				system("cls");
				FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
				cout << "Nacisnij ESC, aby powrocic." << endl;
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
				tworzenieOpinii();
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
			else if (GetAsyncKeyState('5') & 0x8000)
			{
				system("cls");
				FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
				tworzenieOpinii();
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
			else if (GetAsyncKeyState('6') & 0x8000)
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
			else
			{
				cout << "Niepoprawny klawisz. Sprobuj jeszcze raz" << endl;
			}
		}



	}
}