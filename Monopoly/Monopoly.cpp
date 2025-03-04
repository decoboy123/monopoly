

#include <iostream>
#include <string>
using namespace std;

int main()
{
	int players; 
	std::string *pPlayers = NULL;

	cout << "************************MONOPOLY**********************************" << '\n';
	cout << "             Welcome! This is our game of Monopoly!               " << '\n';
	cout << "        Please enter the number of players playing today! (2-4):  " << '\n';
	cin >> players;

	pPlayers = new std::string[players];

	for (int i = 0; i < players; i++) {
		std::cout << "Please enter player #" << i + 1 << ": " << '\n';
		std::cin >> pPlayers[i];
	}
	for (int i = 0; i < players; i++) {
		cout << "Player " << i + 1 << " is: " << pPlayers[i] << '\n';

		}
	
	double balance = 1500;


}

