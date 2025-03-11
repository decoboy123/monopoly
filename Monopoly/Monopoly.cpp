#include <iostream>
#include <string>
#include <cmath>
#include <vector>

#include "chance.h"
#include "community_chest.h"

using namespace std;

struct Player {
    string name;
    vector<int> rolls; // Stores dice roll history
};

// Function to roll two dice
pair<int, int> rollDice() {
    return make_pair(rand() % 6 + 1, rand() % 6 + 1);
}

int main()
{
    //Initialising players and *pPlayers
    int numPlayers;

    //Basic Hello Screen and User interface for player number
    cout << "***************************MONOPOLY*******************************" << '\n';
    cout << "             Welcome! This is our game of Monopoly!               " << '\n';
    cout << "        Please enter the number of players playing today! (2-4):  " << '\n';
    cout << "******************************************************************" << '\n';
    
    //User input stored in int players
    std::cin >> numPlayers;

    std::cout << '\n';

    //Incase player enters number not between 2-4
    while (numPlayers <= 1 || numPlayers >= 5) {
        cout << "No! You idiot! Try again! Enter the number of people playing between (2-4)" << '\n';
        cin >> numPlayers;
        cin.clear();
        cin.ignore(1);  
    }

    vector<Player> players(numPlayers);

    //For loop to gather player names
    for (int i = 0; i < numPlayers; i++) {
        cout << "Please enter first name of player #" << i + 1 << ": ";
        cin >> players[i].name;
    }

    //Outout player chosen names and number
    for (int i = 0; i < numPlayers; i++) {
        std::cout << '\n' << "Player " << i + 1 << " is: " << players[i].name << '\n';
    }

    std::cout << '\n';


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
                               "KINGS CROSS STATION", "CHANCE", "PARK LANE", "NATIONAL INSURANCE", "MAYFAIR" };

    //Initialising different spots to put on board for player to jump between
    char pSpot[41] = { ' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' '};

    std::cout << "\n";
    std::cout << "                    STRAND       CHANCE    FLEET    TRAFALGUR  LIVERP ST.  LEICESTER  COVENTRY    WATER    PICCADILLY             GO TO       " << '\n';
    std::cout << "  FREE                             ?        ST.   SQUARE        STATION     SQUARE      ST.       WORKS                           JAIL        " << '\n';
    std::cout << "PARKING ________________________________________________________________________________________________________________________              " << '\n';
    std::cout << "       |          |          |          |          |          |          |          |          |          |          |          |             " << '\n';
    std::cout << "       |          |          |          |          |          |          |          |          |          |          |          |             " << '\n';
    std::cout << "       |          |          |          |          |          |          |          |          |          |          |          |             " << '\n';
    std::cout << "       |          |          |          |          |          |          |          |          |          |          |          |             " << '\n';
    std::cout << "       |__________|__________|__________|__________|__________|__________|__________|__________|__________|__________|__________|             " << '\n';
    std::cout << "       |          |                                                                                                  |          |             " << '\n';
    std::cout << " VINE  |          |                                                                                                  |          | REGENT      " << '\n';
    std::cout << " ST.   |          |                                                                                                  |          |   ST.       " << '\n';
    std::cout << "       |          |                                                                                                  |          |             " << '\n';
    std::cout << "       |__________|                                                                                                  |__________|             " << '\n';
    std::cout << "       |          |                                                                                                  |          |             " << '\n';
    std::cout << " MARL  |          |                                                                                                  |          | OXFORD      " << '\n';
    std::cout << " ST.   |          |                                                                                                  |          |   ST.       " << '\n';
    std::cout << "       |          |                                                                                                  |          |             " << '\n';
    std::cout << "       |__________|                                                                                                  |__________|             " << '\n';
    std::cout << "       |          |                                                                                                  |          |             " << '\n';
    std::cout << " COMNTY|          |                                                                                                  |          | COMMUNITY   " << '\n';
    std::cout << " CHEST |          |                                                                                                  |          |   CHEST     " << '\n';
    std::cout << "       |          |                                                                                                  |          |             " << '\n';
    std::cout << "       |__________|                                                                                                  |__________|             " << '\n';
    std::cout << "       |          |                                                                                                  |          |             " << '\n';
    std::cout << " BOW   |          |                                                                                                  |          | BOND        " << '\n';
    std::cout << " ST.   |          |       __________   ________   _________   ________   ________   ________                         |          |  ST.        " << '\n';
    std::cout << "       |          |      |    |     | |        | |         | |        | |        | |        | |        |        |    |          |             " << '\n';
    std::cout << "       |__________|      |    |     | |        | |         | |        | |        | |        | |        |        |    |__________|             " << '\n';
    std::cout << "       |          |      |    |     | |        | |         | |        | |        | |        | |        |        |    |          |             " << '\n';
    std::cout << " FENCH |          |      |    |     | |        | |         | |        | |________| |        | |        |________|    |          | KINGS CROSS " << '\n';
    std::cout << " ST.   |          |      |    |     | |        | |         | |        | |          |        | |                 |    |          |   STATION   " << '\n';
    std::cout << " STATI |          |      |          | |        | |         | |        | |          |        | |                 |    |          |             " << '\n';
    std::cout << "       |__________|      |          | |        | |         | |        | |          |        | |                 |    |__________|             " << '\n';
    std::cout << "       |          |      |          | |        | |         | |        | |          |        | |                 |    |          |             " << '\n';
    std::cout << " NORTH |          |      |          | |________| |         | |________| |          |________| |________ ________|    |          |    CHANCE   " << '\n';
    std::cout << " LAND  |          |                                                                                                  |          |      ?      " << '\n';
    std::cout << " AVE   |          |                                                                                                  |          |             " << '\n';
    std::cout << "       |__________|                                                                                                  |__________|             " << '\n';
    std::cout << "       |          |                                                                                                  |          |             " << '\n';
    std::cout << "       |          |                                                                                                  |          | PARK        " << '\n';
    std::cout << " WHITE |          |                                                                                                  |          | LANE        " << '\n';
    std::cout << " HALL  |          |                                                                                                  |          |             " << '\n';
    std::cout << "       |__________|                                                                                                  |__________|             " << '\n';
    std::cout << "       |          |                                                                                                  |          |             " << '\n';
    std::cout << " ELECT |          |                                                                                                  |          | NATIONAL    " << '\n';
    std::cout << " COMP  |          |                                                                                                  |          | INSURANCE   " << '\n';
    std::cout << "       |          |                                                                                                  |          |             " << '\n';
    std::cout << "       |__________|                                                                                                  |__________|             " << '\n';
    std::cout << "       |          |                                                                                                  |          |             " << '\n';
    std::cout << " PALL  |          |                                                                                                  |          |             " << '\n';
    std::cout << " MALL  |          |                                                                                                  |          | MAYFAIR     " << '\n';
    std::cout << "       |          |                                                                                                  |          |             " << '\n';
    std::cout << "       |__________|__________________________________________________________________________________________________|__________|             " << '\n';
    std::cout << "       |          |          |          |          |          |          |          |          |          |          |          |  COLLECT    " << '\n';
    std::cout << "       |          |          |          |          |          |          |          |          |          |          |          |  $2000      " << '\n';
    std::cout << "       |          |          |          |          |          |          |          |          |          |          |  "<<pSpot[0] << "       |  AS YOU     " << '\n';
    std::cout << "       |          |          |          |          |          |          |          |          |          |          |          |  PASS GO    " << '\n';
    std::cout << "       |__________|__________|__________|__________|__________|__________|__________|__________|__________|__________|__________|             " << '\n';
    std::cout << " JUST               PENTONVI   EUSTON     CHANCE    THE ANGEL  MARLEBONE    INCOME     OLD KENT COMMUNTIY    WHITECHAP                        " << '\n';
    std::cout << " VISITING            ROAD       ROAD         ?      ISLINGTON   STATION       TAX        ROAD      CHEST       ROAD         \n                    " << '\n';





	//Function to draw a random chance card
    srand(time(0)); // Seed random number generator            //implement am if statement when space positions are working to operate this function when chance is landed on
    drawChanceCard(); // Call the function
        
    srand(time(0)); // Seed random number generator
	drawCommunityChestCard(); // Call the function       //again implement if statement to operate this function when community chest is landed on
     
    int turn = 0;
    string command;

    while (true) {
        cout << players[turn].name << "'s turn. Type 'roll' to roll the dice or 'exit' to quit: \n";
        cin >> command;

        if (command == "roll") {
            // Properly store the dice roll values
            pair<int, int> diceRoll = rollDice();
            int die1 = diceRoll.first;
            int die2 = diceRoll.second;
            int total = die1 + die2;

            players[turn].rolls.push_back(total);
            cout << "\n" << players[turn].name << " rolled: " << die1 << " + " << die2 << " = " << total << endl;

            // Switch to next player
            turn = (turn + 1) % numPlayers;
        }
        else if (command == "exit") {
            cout << "Game Over! Here are the roll histories:\n";
            for (const auto& player : players) {
                cout << player.name << "'s rolls: ";
                for (int roll : player.rolls) {
                    cout << roll << " ";
                }
                cout << endl;
            }
            break;
        }
        else {
            cout << "Invalid command. Type 'roll' to roll the dice or 'exit' to quit.\n";
        }
    }

    return 0;

}