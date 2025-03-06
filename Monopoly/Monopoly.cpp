

#include <iostream>
#include <string>
#include <cmath>


using namespace std;

int main()
{
	//Initialising players and *pPlayers
	char players; 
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

    //Inform users of their starting balances
	std::cout << "You each have: $" << balance << " units in monopoly money to begin!" << '\n';

    //Making every space have it's own personalised property 
    std::string spaces[41] = { "PASS GO!", "WHITECHAPEL ROAD", "COMMUNITY CHEST", "OLD KENT ROAD", "INCOME TAX", "MARLEBONE STATION", "THE ANGEL ISLINGTON", "CHANCE", "EUSTON ROAD",
                               "PENTONVILLE ROAD","JAIL", "JUST VISITING", "PALL MALL", "ELECTRICAL COMPANY", "WHITEHALL", "NORTH UMBERLAND AVENUE", "FENCHURCH ST STATION",
                               " BOW STREET", "COMMUNITY CHEST", "MARLBOROUGH STREET", "VINE STREET", "FREE PARKING", "STRAND", "CHANCE", "FLEET STREET", "TRAFALGAR SQUARE","LIVERPOOL ST STATION",
                               "LEICESTER SQUARE", "COVENTRY STREET", "WATER WORKS", "PICCADILLY", "GO TO JAIL", "REGENT STREET", "OXFORD STREET", "COMMUNITY CHEST", "BOND STREET",
                               "KINGS CROSS STATION", "CHANCE", "PARK LANE", "NATIONAL INSURANCE", "MAYFAIR"};

    cout << ("\n");
    cout << ("                    STRAND                 FLEET    TRAFALGUR  LIVERP ST.  LEICESTER  COVENTRY    WATER    PICCADILLY                         ") << '\n';
    cout << ("                                            ST.   SQUARE        STATION     SQUARE      ST.       WORKS                                       ") << '\n';
    cout << ("        ________________________________________________________________________________________________________________________              ") << '\n';
    cout << ("       |          |          |          |          |          |          |          |          |          |          |          |             ") << '\n';
    cout << ("       |   FREE   |          |  CHANCE  |          |          |          |          |          |          |          |  GO TO   |             ") << '\n';
    cout << ("       |  PARKING |          |    ?     |          |          |          |          |          |          |          |   JAIL   |             ") << '\n';
    cout << ("       |          |          |          |          |          |          |          |          |          |          |          |             ") << '\n';
    cout << ("       |__________|__________|__________|__________|__________|__________|__________|__________|__________|__________|__________|             ") << '\n';
    cout << ("       |          |                                                                                                  |          |             ") << '\n';
    cout << (" VINE  |          |                                                                                                  |          | REGENT      ") << '\n';
    cout << (" ST.   |          |                                                                                                  |          |   ST.       ") << '\n';
    cout << ("       |          |                                                                                                  |          |             ") << '\n';
    cout << ("       |__________|                                                                                                  |__________|             ") << '\n';
    cout << ("       |          |                                                                                                  |          |             ") << '\n';
    cout << (" MARL  |          |                                                                                                  |          | OXFORD      ") << '\n';
    cout << (" ST.   |          |                                                                                                  |          |   ST.       ") << '\n';
    cout << ("       |          |                                                                                                  |          |             ") << '\n';
    cout << ("       |__________|                                                                                                  |__________|             ") << '\n';
    cout << ("       |          |                                                                                                  |          |             ") << '\n';
    cout << ("       |COMMUNITY |                                                                                                  |COMMUNITY |             ") << '\n';
    cout << ("       |  CHEST   |                                                                                                  |  CHEST   |             ") << '\n';
    cout << ("       |          |                                                                                                  |          |             ") << '\n';
    cout << ("       |__________|                                                                                                  |__________|             ") << '\n';
    cout << ("       |          |                                                                                                  |          |             ") << '\n';
    cout << (" BOW   |          |                                                                                                  |          | BOND        ") << '\n';
    cout << (" ST.   |          |       __________   ________   _________   ________   ________   ________                         |          |  ST.        ") << '\n';
    cout << ("       |          |      |    |     | |        | |         | |        | |        | |        | |        |        |    |          |             ") << '\n';
    cout << ("       |__________|      |    |     | |        | |         | |        | |        | |        | |        |        |    |__________|             ") << '\n';
    cout << ("       |          |      |    |     | |        | |         | |        | |        | |        | |        |        |    |          |             ") << '\n';
    cout << (" FENCH |          |      |    |     | |        | |         | |        | |________| |        | |        |________|    |          | KINGS CROSS ") << '\n';
    cout << (" ST.   |          |      |    |     | |        | |         | |        | |          |        | |                 |    |          |   STATION   ") << '\n';
    cout << (" STATI |          |      |          | |        | |         | |        | |          |        | |                 |    |          |             ") << '\n';
    cout << ("       |__________|      |          | |        | |         | |        | |          |        | |                 |    |__________|             ") << '\n';
    cout << ("       |          |      |          | |        | |         | |        | |          |        | |                 |    |          |             ") << '\n';
    cout << (" NORTH |          |      |          | |________| |         | |________| |          |________| |________ ________|    |  CHANCE  |             ") << '\n';
    cout << (" LAND  |          |                                                                                                  |     ?    |             ") << '\n';
    cout << (" AVE   |          |                                                                                                  |          |             ") << '\n';
    cout << ("       |__________|                                                                                                  |__________|             ") << '\n';
    cout << ("       |          |                                                                                                  |          |             ") << '\n';
    cout << ("       |          |                                                                                                  |          | PARK        ") << '\n';
    cout << (" WHITE |          |                                                                                                  |          | LANE        ") << '\n';
    cout << (" HALL  |          |                                                                                                  |          |             ") << '\n';
    cout << ("       |__________|                                                                                                  |__________|             ") << '\n';
    cout << ("       |          |                                                                                                  |          |             ") << '\n';
    cout << (" ELECT |          |                                                                                                  |          | NATIONAL    ") << '\n';
    cout << (" COMP  |          |                                                                                                  |          | INSURANCE   ") << '\n';
    cout << ("       |          |                                                                                                  |          |             ") << '\n';
    cout << ("       |__________|                                                                                                  |__________|             ") << '\n';
    cout << ("       |          |                                                                                                  |          |             ") << '\n';
    cout << (" PALL  |          |                                                                                                  |          |             ") << '\n';
    cout << (" MALL  |          |                                                                                                  |          | MAYFAIR     ") << '\n';
    cout << ("       |          |                                                                                                  |          |             ") << '\n';
    cout << ("       |__________|__________________________________________________________________________________________________|__________|             ") << '\n';
    cout << ("       |          |          |          |          |          |          |          |          |          |          | COLLECT  |             ") << '\n';
    cout << ("       |   JUST   |          |          |  CHANCE  |          |          |  INCOME  |          |COMMUNITY |          |  $2000   |             ") << '\n';
    cout << ("       | VISITING |          |          |    ?     |          |          |   TAX    |          |  CHEST   |          | AS YOU   |             ") << '\n';
    cout << ("       |          |          |          |          |          |          |          |          |          |          | PASS GO  |             ") << '\n';
    cout << ("       |__________|__________|__________|__________|__________|__________|__________|__________|__________|__________|__________|             ") << '\n';
    cout << ("                    PENTONVI   EUSTON               THE ANGEL  MARLEBONE               OLD KENT             WHITECHAP                        ") << '\n';
    cout << ("                     ROAD       ROAD                ISLINGTON   STATION                  ROAD                  ROAD         \n                    ") << '\n';


	


}

