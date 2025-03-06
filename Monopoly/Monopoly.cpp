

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

    std::cout << '\n';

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
			
	} 
    std::cout << '\n'; 

    //Outout player chosen names and number
	for (int i = 0; i < players; i++) {
        std::cout << "Player " << i + 1 << " is: " << pPlayers[i] << '\n';;
		}
	
	//Initialise balance for each player
	double balance = 1500;

	char playerSymbol;

    //Inform users of their starting balances
	std::cout << '\n' << "You each have: $" << balance << " units in monopoly money to begin!" << '\n';

    //Making every space have it's own personalised property 
    std::string spaces[41] = { "PASS GO!", "WHITECHAPEL ROAD", "COMMUNITY CHEST", "OLD KENT ROAD", "INCOME TAX", "MARLEBONE STATION", "THE ANGEL ISLINGTON", "CHANCE", "EUSTON ROAD",
                               "PENTONVILLE ROAD","JAIL", "JUST VISITING", "PALL MALL", "ELECTRICAL COMPANY", "WHITEHALL", "NORTH UMBERLAND AVENUE", "FENCHURCH ST STATION",
                               " BOW STREET", "COMMUNITY CHEST", "MARLBOROUGH STREET", "VINE STREET", "FREE PARKING", "STRAND", "CHANCE", "FLEET STREET", "TRAFALGAR SQUARE","LIVERPOOL ST STATION",
                               "LEICESTER SQUARE", "COVENTRY STREET", "WATER WORKS", "PICCADILLY", "GO TO JAIL", "REGENT STREET", "OXFORD STREET", "COMMUNITY CHEST", "BOND STREET",
                               "KINGS CROSS STATION", "CHANCE", "PARK LANE", "NATIONAL INSURANCE", "MAYFAIR"};

    std::cout << ("\n");
    std::cout << ("                    STRAND                 FLEET    TRAFALGUR  LIVERP ST.  LEICESTER  COVENTRY    WATER    PICCADILLY                         ") << '\n';
    std::cout << ("                                            ST.   SQUARE        STATION     SQUARE      ST.       WORKS                                       ") << '\n';
    std::cout << ("        ________________________________________________________________________________________________________________________              ") << '\n';
    std::cout << ("       |          |          |          |          |          |          |          |          |          |          |          |             ") << '\n';
    std::cout << ("       |   FREE   |          |  CHANCE  |          |          |          |          |          |          |          |  GO TO   |             ") << '\n';
    std::cout << ("       |  PARKING |          |    ?     |          |          |          |          |          |          |          |   JAIL   |             ") << '\n';
    std::cout << ("       |          |          |          |          |          |          |          |          |          |          |          |             ") << '\n';
    std::cout << ("       |__________|__________|__________|__________|__________|__________|__________|__________|__________|__________|__________|             ") << '\n';
    std::cout << ("       |          |                                                                                                  |          |             ") << '\n';
    std::cout << (" VINE  |          |                                                                                                  |          | REGENT      ") << '\n';
    std::cout << (" ST.   |          |                                                                                                  |          |   ST.       ") << '\n';
    std::cout << ("       |          |                                                                                                  |          |             ") << '\n';
    std::cout << ("       |__________|                                                                                                  |__________|             ") << '\n';
    std::cout << ("       |          |                                                                                                  |          |             ") << '\n';
    std::cout << (" MARL  |          |                                                                                                  |          | OXFORD      ") << '\n';
    std::cout << (" ST.   |          |                                                                                                  |          |   ST.       ") << '\n';
    std::cout << ("       |          |                                                                                                  |          |             ") << '\n';
    std::cout << ("       |__________|                                                                                                  |__________|             ") << '\n';
    std::cout << ("       |          |                                                                                                  |          |             ") << '\n';
    std::cout << ("       |COMMUNITY |                                                                                                  |COMMUNITY |             ") << '\n';
    std::cout << ("       |  CHEST   |                                                                                                  |  CHEST   |             ") << '\n';
    std::cout << ("       |          |                                                                                                  |          |             ") << '\n';
    std::cout << ("       |__________|                                                                                                  |__________|             ") << '\n';
    std::cout << ("       |          |                                                                                                  |          |             ") << '\n';
    std::cout << (" BOW   |          |                                                                                                  |          | BOND        ") << '\n';
    std::cout << (" ST.   |          |       __________   ________   _________   ________   ________   ________                         |          |  ST.        ") << '\n';
    std::cout << ("       |          |      |    |     | |        | |         | |        | |        | |        | |        |        |    |          |             ") << '\n';
    std::cout << ("       |__________|      |    |     | |        | |         | |        | |        | |        | |        |        |    |__________|             ") << '\n';
    std::cout << ("       |          |      |    |     | |        | |         | |        | |        | |        | |        |        |    |          |             ") << '\n';
    std::cout << (" FENCH |          |      |    |     | |        | |         | |        | |________| |        | |        |________|    |          | KINGS CROSS ") << '\n';
    std::cout << (" ST.   |          |      |    |     | |        | |         | |        | |          |        | |                 |    |          |   STATION   ") << '\n';
    std::cout << (" STATI |          |      |          | |        | |         | |        | |          |        | |                 |    |          |             ") << '\n';
    std::cout << ("       |__________|      |          | |        | |         | |        | |          |        | |                 |    |__________|             ") << '\n';
    std::cout << ("       |          |      |          | |        | |         | |        | |          |        | |                 |    |          |             ") << '\n';
    std::cout << (" NORTH |          |      |          | |________| |         | |________| |          |________| |________ ________|    |  CHANCE  |             ") << '\n';
    std::cout << (" LAND  |          |                                                                                                  |     ?    |             ") << '\n';
    std::cout << (" AVE   |          |                                                                                                  |          |             ") << '\n';
    std::cout << ("       |__________|                                                                                                  |__________|             ") << '\n';
    std::cout << ("       |          |                                                                                                  |          |             ") << '\n';
    std::cout << ("       |          |                                                                                                  |          | PARK        ") << '\n';
    std::cout << (" WHITE |          |                                                                                                  |          | LANE        ") << '\n';
    std::cout << (" HALL  |          |                                                                                                  |          |             ") << '\n';
    std::cout << ("       |__________|                                                                                                  |__________|             ") << '\n';
    std::cout << ("       |          |                                                                                                  |          |             ") << '\n';
    std::cout << (" ELECT |          |                                                                                                  |          | NATIONAL    ") << '\n';
    std::cout << (" COMP  |          |                                                                                                  |          | INSURANCE   ") << '\n';
    std::cout << ("       |          |                                                                                                  |          |             ") << '\n';
    std::cout << ("       |__________|                                                                                                  |__________|             ") << '\n';
    std::cout << ("       |          |                                                                                                  |          |             ") << '\n';
    std::cout << (" PALL  |          |                                                                                                  |          |             ") << '\n';
    std::cout << (" MALL  |          |                                                                                                  |          | MAYFAIR     ") << '\n';
    std::cout << ("       |          |                                                                                                  |          |             ") << '\n';
    std::cout << ("       |__________|__________________________________________________________________________________________________|__________|             ") << '\n';
    std::cout << ("       |          |          |          |          |          |          |          |          |          |          | COLLECT  |             ") << '\n';
    std::cout << ("       |   JUST   |          |          |  CHANCE  |          |          |  INCOME  |          |COMMUNITY |          |  $2000   |             ") << '\n';
    std::cout << ("       | VISITING |          |          |    ?     |          |          |   TAX    |          |  CHEST   |          | AS YOU   |             ") << '\n';
    std::cout << ("       |          |          |          |          |          |          |          |          |          |          | PASS GO  |             ") << '\n';
    std::cout << ("       |__________|__________|__________|__________|__________|__________|__________|__________|__________|__________|__________|             ") << '\n';
    std::cout << ("                    PENTONVI   EUSTON               THE ANGEL  MARLEBONE               OLD KENT             WHITECHAP                        ") << '\n';
    std::cout << ("                     ROAD       ROAD                ISLINGTON   STATION                  ROAD                  ROAD         \n                    ") << '\n';


	


}

