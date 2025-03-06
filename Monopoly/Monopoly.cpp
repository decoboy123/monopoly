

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

    cout << ("\n");
    cout << ("\n                    STRAND                 FLEET    TRAFALGUR  LIVERP ST.  LEICESTER  COVENTRY    WATER    PICCADILLY                         ");
    cout << ("\n                                            ST.   SQUARE        STATION     SQUARE      ST.       WORKS                                       ");
    cout << ("\n        ________________________________________________________________________________________________________________________              ");
    cout << ("\n       |          |          |          |          |          |          |          |          |          |          |          |             ");
    cout << ("\n       |   FREE   |          |  CHANCE  |          |          |          |          |          |          |          |  GO TO   |             ");
    cout << ("\n       |  PARKING |          |    ?     |          |          |          |          |          |          |          |   JAIL   |             ");
    cout << ("\n       |          |          |          |          |          |          |          |          |          |          |          |             ");
    cout << ("\n       |__________|__________|__________|__________|__________|__________|__________|__________|__________|__________|__________|             ");
    cout << ("\n       |          |                                                                                                  |          |             ");
    cout << ("\n VINE  |          |                                                                                                  |          | REGENT      ");
    cout << ("\n ST.   |          |                                                                                                  |          |   ST.       ");
    cout << ("\n       |          |                                                                                                  |          |             ");
    cout << ("\n       |__________|                                                                                                  |__________|             ");
    cout << ("\n       |          |                                                                                                  |          |             ");
    cout << ("\n MARL  |          |                                                                                                  |          | OXFORD      ");
    cout << ("\n ST.   |          |                                                                                                  |          |   ST.       ");
    cout << ("\n       |          |                                                                                                  |          |             ");
    cout << ("\n       |__________|                                                                                                  |__________|             ");
    cout << ("\n       |          |                                                                                                  |          |             ");
    cout << ("\n       |COMMUNITY |                                                                                                  |COMMUNITY |             ");
    cout << ("\n       |  CHEST   |                                                                                                  |  CHEST   |             ");
    cout << ("\n       |          |                                                                                                  |          |             ");
    cout << ("\n       |__________|                                                                                                  |__________|             ");
    cout << ("\n       |          |                                                                                                  |          |             ");
    cout << ("\n BOW   |          |                                                                                                  |          | BOND        ");
    cout << ("\n ST.   |          |                                                                                                  |          |  ST.        ");
    cout << ("\n       |          |                                                                                                  |          |             ");
    cout << ("\n       |__________|                                                                                                  |__________|             ");
    cout << ("\n       |          |                                                                                                  |          |             ");
    cout << ("\n FENCH |          |                                                                                                  |          | KINGS CROSS ");
    cout << ("\n ST.   |          |                                                                                                  |          |   STATION   ");
    cout << ("\n STATI |          |                                                                                                  |          |             ");
    cout << ("\n       |__________|                                                                                                  |__________|             ");
    cout << ("\n       |          |                                                                                                  |          |             ");
    cout << ("\n NORTH |          |                                                                                                  |  CHANCE  |             ");
    cout << ("\n LAND  |          |                                                                                                  |     ?    |             ");
    cout << ("\n AVE   |          |                                                                                                  |          |             ");
    cout << ("\n       |__________|                                                                                                  |__________|             ");
    cout << ("\n       |          |                                                                                                  |          |             ");
    cout << ("\n       |          |                                                                                                  |          | PARK        ");
    cout << ("\n WHITE |          |                                                                                                  |          | LANE        ");
    cout << ("\n CHAP  |          |                                                                                                  |          |             ");
    cout << ("\n       |__________|                                                                                                  |__________|             ");
    cout << ("\n       |          |                                                                                                  |          |             ");
    cout << ("\n ELECT |          |                                                                                                  |          | NATIONAL    ");
    cout << ("\n COMP  |          |                                                                                                  |          | INSURANCE   ");
    cout << ("\n       |          |                                                                                                  |          |             ");
    cout << ("\n       |__________|                                                                                                  |__________|             ");
    cout << ("\n       |          |                                                                                                  |          |             ");
    cout << ("\n PALL  |          |                                                                                                  |          |             ");
    cout << ("\n MALL  |          |                                                                                                  |          | MAYFAIR     ");
    cout << ("\n       |          |                                                                                                  |          |             ");
    cout << ("\n       |__________|__________________________________________________________________________________________________|__________|             ");
    cout << ("\n       |          |          |          |          |          |          |          |          |          |          | COLLECT  |             ");
    cout << ("\n       |   JUST   |          |          |  CHANCE  |          |          |  INCOME  |          |COMMUNITY |          |  $2000   |             ");
    cout << ("\n       | VISITING |          |          |    ?     |          |          |   TAX    |          |  CHEST   |          |  AS YOU  |             ");
    cout << ("\n       |          |          |          |          |          |          |          |          |          |          | PASS GO  |             ");
    cout << ("\n       |__________|__________|__________|__________|__________|__________|__________|__________|__________|__________|__________|             ");
    cout << ("\n                    PENTONVI   EUSTON               THE ANGEL  MARLEBONE               OLD KENT             WHITECHAP                        ");
    cout << ("\n                     ROAD       ROAD                ISLINGTON   STATION                  ROAD                  ROAD         \n                    ");


	


}

