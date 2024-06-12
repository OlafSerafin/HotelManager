#include <iostream>
#include<Windows.h>
#include "klasy.h"

using namespace std;

int main()
{
	unsigned char znak;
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
			znak = _getch();
			
				switch (znak) {
				case '1': //PO NACISNIECIU KLAWISZA 1 PRZECHODZI DO OPCJI PRZYPISANEJ KLAWISZOWI, ANALOGICZNIE DLA RESZTY
					
						system("cls");//WYGASZA MENU I PRZECHODZI DO WYBRANEJ OPCJI
						FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
						tworzenieRezerwacji();
						cout << "Nacisnij ESC, aby powrocic do MENU GLOWNEGO" << endl;
						while (true) //POWROT DO MENU GLOWNEGO
						{
							if (GetAsyncKeyState(VK_ESCAPE))
							{
								system("cls");
								break;
							}
						}
						break;
					
				case '2':
					
						system("cls");
						FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
						cout << "Nacisnij ESC, aby powrocic do MENU GLOWNEGO" << endl;
						while (true) //POWROT DO MENU GLOWNEGO
						{
							if (GetAsyncKeyState(VK_ESCAPE))
							{
								system("cls");
								break;
							}
						}
						break;
					
				case '3':
					


						system("cls");
						FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
						wyswietlanieRezerwacji();
						cout << "Nacisnij ESC, aby powrocic do MENU GLOWNEGO" << endl;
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
					
				case '4':
					
						system("cls");
						FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
						tworzenieOpinii();
						cout << "Nacisnij ESC, aby powrocic do MENU GLOWNEGO" << endl;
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
				case '5':
					system("cls");
					FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
					cout << "Nacisnij ESC, aby powrocic do MENU GLOWNEGO" << endl;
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
					
				case '6':
					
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
				default:
					cout << "Niepoprawny klawisz. Sprobuj jeszcze raz.";
					Sleep(3000);
					continue;
				}
					
			
		}
	}