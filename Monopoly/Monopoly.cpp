

#include <iostream>
#include <string>
#include <cmath>
using namespace std;

int main()
{
	//Initialising players and *pPlayers
	int players; 
	std::string *pPlayers = NULL;
	 
	//Basic Hello Screen and User interface for player number
	std::cout << "***************************MONOPOLY*******************************" << '\n';
	std::cout << "             Welcome! This is our game of Monopoly!               " << '\n';
	std::cout << "        Please enter the number of players playing today! (2-4):  " << '\n';
	std::cout << "******************************************************************" << '\n';
	//User input stored in int players
	std::cin >> players;

	pPlayers = new std::string[players];

	//Incase player enters number not between 2-4
	while (players <= 1 || players >= 5) {
		std::cout << "No! You idiot! Try again! Enter the number of people playing between (2-4)" << '\n';
		std::cin >> players;
	}

	//For loop to make 
	for (int i = 0; i < players; i++) {

 //If player enters correct number program proceeds
		
			std::cout << "Please enter first name of player #" << i + 1 << ": ";
			std::cin >> pPlayers[i];
			
	} //Outout player chosen names and number
	for (int i = 0; i < players; i++) {
		std::cout << '\n' << "Player " << i + 1 << " is: " << pPlayers[i] << '\n';

		}
	
	//Initialise balance for each player
	double balance = 1500;

	char playerSymbol;

	std::cout << "You each have: $" << balance << " units in monopoly money to begin!" << '\n';

	

	


}

