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
        cout << "No you didn't enter an appropriate input! Try again! Enter the number of people playing between (2-4)" << '\n';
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

    //adding icons for each player
    char player1Icon = 'X';
    char player2Icon = 'O';
    char player3Icon = '[';
    char player4Icon = '<';

    //Initalise a way to end the game
    bool running = true;


    //Initialise balance for each player
    double balance[] = { '1500', '1500', '1500', '1500' };

   

    //Inform users of their starting balances
    std::cout << '\n' << "You each have: $1500 units in monopoly money to begin!" << '\n';


    //Making every space have it's own personalised property 
    std::string spaces[41] = { "PASS GO!", "WHITECHAPEL ROAD", "COMMUNITY CHEST", "OLD KENT ROAD", "INCOME TAX", "MARLEBONE STATION", "THE ANGEL ISLINGTON", "CHANCE", "EUSTON ROAD",
                               "PENTONVILLE ROAD","JAIL", "JUST VISITING", "PALL MALL", "ELECTRICAL COMPANY", "WHITEHALL", "NORTH UMBERLAND AVENUE", "FENCHURCH ST STATION",
                               " BOW STREET", "COMMUNITY CHEST", "MARLBOROUGH STREET", "VINE STREET", "FREE PARKING", "STRAND", "CHANCE", "FLEET STREET", "TRAFALGAR SQUARE","LIVERPOOL ST STATION",
                               "LEICESTER SQUARE", "COVENTRY STREET", "WATER WORKS", "PICCADILLY", "GO TO JAIL", "REGENT STREET", "OXFORD STREET", "COMMUNITY CHEST", "BOND STREET",
                               "KINGS CROSS STATION", "CHANCE", "PARK LANE", "NATIONAL INSURANCE", "MAYFAIR" };

    //Initialising different spots to put on board for each player to jump between
    char p1Spot[41] = { ' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' '};
    char p2Spot[41] = { ' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ' };
    char p3Spot[41] = { ' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ' };
    char p4Spot[41] = { ' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ' };

    //Board created and each spot given its own identidying array spot for each player

    std::cout << "\n";
    std::cout << "                    STRAND       CHANCE    FLEET    TRAFALGUR  LIVERP ST.  LEICESTER  COVENTRY    WATER    PICCADILLY             GO TO       " << '\n';
    std::cout << "  FREE                             ?        ST.   SQUARE        STATION     SQUARE      ST.       WORKS                           JAIL        " << '\n';
    std::cout << "PARKING ________________________________________________________________________________________________________________________              " << '\n';
    std::cout << "       |    " << p1Spot[20] << "     |     " << p1Spot[21] << "    |    " << p1Spot[22] << "     |    " << p1Spot[23] << "     |    " << p1Spot[24] << "     |    " << p1Spot[25] << "     |    " << p1Spot[26] << "     |    " << p1Spot[27] << "     |    " << p1Spot[28] << "     |   " << p1Spot[29] << "      |    " << p1Spot[30] << "     |             " << '\n';
    std::cout << "       |    " << p2Spot[20] << "     |     " << p2Spot[21] << "    |    " << p2Spot[22] << "     |    " << p2Spot[23] << "     |    " << p2Spot[24] << "     |    " << p2Spot[25] << "     |    " << p2Spot[26] << "     |    " << p2Spot[27] << "     |    " << p2Spot[28] << "     |   " << p2Spot[29] << "      |    " << p2Spot[30] << "     |             " << '\n';
    std::cout << "       |    " << p3Spot[20] << "     |     " << p3Spot[21] << "    |    " << p3Spot[22] << "     |    " << p3Spot[23] << "     |    " << p3Spot[24] << "     |    " << p3Spot[25] << "     |    " << p3Spot[26] << "     |    " << p3Spot[27] << "     |    " << p3Spot[28] << "     |   " << p3Spot[29] << "      |    " << p3Spot[30] << "     |             " << '\n';
    std::cout << "       |    " << p4Spot[20] << "     |     " << p4Spot[21] << "    |    " << p4Spot[22] << "     |    " << p4Spot[23] << "     |    " << p4Spot[24] << "     |    " << p4Spot[25] << "     |    " << p4Spot[26] << "     |    " << p4Spot[27] << "     |    " << p4Spot[28] << "     |   " << p4Spot[29] << "      |    " << p4Spot[30] << "     |             " << '\n';
    std::cout << "       |__________|__________|__________|__________|__________|__________|__________|__________|__________|__________|__________|             " << '\n';
    std::cout << "       |    " << p1Spot[19] << "     |                                                                                                  |    " << p1Spot[31] << "     |             " << '\n';
    std::cout << " VINE  |    " << p2Spot[19] << "     |                                                                                                  |    " << p2Spot[31] << "     | REGENT      " << '\n';
    std::cout << " ST.   |    " << p3Spot[19] << "     |                                                                                                  |    " << p3Spot[31] << "     |   ST.       " << '\n';
    std::cout << "       |    " << p4Spot[19] << "     |                                                                                                  |    " << p4Spot[31] << "     |             " << '\n';
    std::cout << "       |__________|                                                                                                  |__________|             " << '\n';
    std::cout << "       |    " << p1Spot[18] << "     |                                                                                                  |    " << p1Spot[32] << "     |             " << '\n';
    std::cout << " MARL  |    " << p2Spot[18] << "     |                                                                                                  |    " << p2Spot[32] << "     | OXFORD      " << '\n';
    std::cout << " ST.   |    " << p3Spot[18] << "     |                                                                                                  |    " << p3Spot[32] << "     |   ST.       " << '\n';
    std::cout << "       |    " << p4Spot[18] << "     |                                                                                                  |    " << p4Spot[32] << "     |             " << '\n';
    std::cout << "       |__________|                                                                                                  |__________|             " << '\n';
    std::cout << "       |    " << p1Spot[17] << "     |                                                                                                  |    " << p1Spot[33] << "     |             " << '\n';
    std::cout << " COMNTY|    " << p2Spot[17] << "     |                                                                                                  |    " << p2Spot[33] << "     | COMMUNITY   " << '\n';
    std::cout << " CHEST |    " << p3Spot[17] << "     |                                                                                                  |    " << p3Spot[33] << "     |   CHEST     " << '\n';
    std::cout << "       |    " << p4Spot[17] << "     |                                                                                                  |    " << p4Spot[33] << "     |             " << '\n';
    std::cout << "       |__________|                                                                                                  |__________|             " << '\n';
    std::cout << "       |    " << p1Spot[16] << "     |                                                                                                  |    " << p1Spot[34] << "     |             " << '\n';
    std::cout << " BOW   |    " << p2Spot[16] << "     |                                                                                                  |    " << p2Spot[34] << "     | BOND        " << '\n';
    std::cout << " ST.   |    " << p3Spot[16] << "     |       __________   ________   _________   ________   ________   ________                         |    " << p3Spot[34] << "     |  ST.        " << '\n';
    std::cout << "       |    " << p4Spot[16] << "     |      |    |     | |        | |         | |        | |        | |        | |        |        |    |    " << p4Spot[34] << "     |             " << '\n';
    std::cout << "       |__________|      |    |     | |        | |         | |        | |        | |        | |        |        |    |__________|             " << '\n';
    std::cout << "       |    " << p1Spot[15] << "     |      |    |     | |        | |         | |        | |        | |        | |        |        |    |    " << p1Spot[35] << "     |             " << '\n';
    std::cout << " FENCH |    " << p2Spot[15] << "     |      |    |     | |        | |         | |        | |________| |        | |        |________|    |    " << p2Spot[35] << "     | KINGS CROSS " << '\n';
    std::cout << " ST.   |    " << p3Spot[15] << "     |      |    |     | |        | |         | |        | |          |        | |                 |    |    " << p3Spot[35] << "     |   STATION   " << '\n';
    std::cout << " STATI |    " << p4Spot[15] << "     |      |          | |        | |         | |        | |          |        | |                 |    |    " << p4Spot[35] << "     |             " << '\n';
    std::cout << "       |__________|      |          | |        | |         | |        | |          |        | |                 |    |__________|             " << '\n';
    std::cout << "       |    " << p1Spot[14] << "     |      |          | |        | |         | |        | |          |        | |                 |    |    " << p1Spot[36] << "     |             " << '\n';
    std::cout << " NORTH |    " << p2Spot[14] << "     |      |          | |________| |         | |________| |          |________| |________ ________|    |    " << p2Spot[36] << "     |  CHANCE     " << '\n';
    std::cout << " LAND  |    " << p3Spot[14] << "     |                                                                                                  |    " << p3Spot[36] << "     |    ?        " << '\n';
    std::cout << " AVE   |    " << p4Spot[14] << "     |                                                                                                  |    " << p4Spot[36] << "     |             " << '\n';
    std::cout << "       |__________|                                                                                                  |__________|             " << '\n';
    std::cout << "       |    " << p1Spot[13] << "     |                                                                                                  |    " << p1Spot[37] << "     |             " << '\n';
    std::cout << "       |    " << p2Spot[13] << "     |                                                                                                  |    " << p2Spot[37] << "     | PARK        " << '\n';
    std::cout << " WHITE |    " << p3Spot[13] << "     |                                                                                                  |    " << p3Spot[37] << "     | LANE        " << '\n';
    std::cout << " HALL  |    " << p4Spot[13] << "     |                                                                                                  |    " << p4Spot[37] << "     |             " << '\n';
    std::cout << "       |__________|                                                                                                  |__________|             " << '\n';
    std::cout << "       |    " << p1Spot[12] << "     |                                                                                                  |    " << p1Spot[38] << "     |             " << '\n';
    std::cout << " ELECT |    " << p2Spot[12] << "     |                                                                                                  |    " << p2Spot[38] << "     | NATIONAL    " << '\n';
    std::cout << " COMP  |    " << p3Spot[12] << "     |                                                                                                  |    " << p3Spot[38] << "     | INSURANCE   " << '\n';
    std::cout << "       |    " << p4Spot[12] << "     |                                                                                                  |    " << p4Spot[38] << "     |             " << '\n';
    std::cout << "       |__________|                                                                                                  |__________|             " << '\n';
    std::cout << "       |    " << p1Spot[11] << "     |                                                                                                  |    " << p1Spot[39] << "     |             " << '\n';
    std::cout << " PALL  |    " << p2Spot[11] << "     |                                                                                                  |    " << p2Spot[39] << "     |             " << '\n';
    std::cout << " MALL  |    " << p3Spot[11] << "     |                                                                                                  |    " << p3Spot[39] << "     | MAYFAIR     " << '\n';
    std::cout << "       |    " << p4Spot[11] << "     |                                                                                                  |    " << p4Spot[39] << "     |             " << '\n';
    std::cout << "       |__________|__________________________________________________________________________________________________|__________|             " << '\n';
    std::cout << "       |    " << p1Spot[10] << p1Spot[40] << "    |     " << p1Spot[9] << "    |    " << p1Spot[8] << "     |    " << p1Spot[7] << "     |    " << p1Spot[6] << "     |    " << p1Spot[5] << "     |    " << p1Spot[4] << "     |    " << p1Spot[3] << "     |    " << p1Spot[2] << "     |   " << p1Spot[1] << "      |    " << p1Spot[0] << "     |  COLLECT    " << '\n';
    std::cout << "       |    " << p2Spot[10] << p2Spot[40] << "    |     " << p2Spot[9] << "    |    " << p2Spot[8] << "     |    " << p2Spot[7] << "     |    " << p2Spot[6] << "     |    " << p2Spot[5] << "     |    " << p2Spot[4] << "     |    " << p2Spot[3] << "     |    " << p2Spot[2] << "     |   " << p2Spot[1] << "      |    " << p2Spot[0] << "     |  $2000      " << '\n';
    std::cout << "       |    " << p3Spot[10] << p3Spot[40] << "    |     " << p3Spot[9] << "    |    " << p3Spot[8] << "     |    " << p3Spot[7] << "     |    " << p3Spot[6] << "     |    " << p3Spot[5] << "     |    " << p3Spot[4] << "     |    " << p3Spot[3] << "     |    " << p3Spot[2] << "     |   " << p3Spot[1] << "      |    " << p3Spot[0] << "     |  AS YOU     " << '\n';
    std::cout << "       |    " << p4Spot[10] << p4Spot[40] << "    |     " << p4Spot[9] << "    |    " << p4Spot[8] << "     |    " << p4Spot[7] << "     |    " << p4Spot[6] << "     |    " << p4Spot[5] << "     |    " << p4Spot[4] << "     |    " << p4Spot[3] << "     |    " << p4Spot[2] << "     |   " << p4Spot[1] << "      |    " << p4Spot[0] << "     |  PASS GO    " << '\n';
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

        if (command == "roll"|| command == "ROLL") {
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
        else if (command == "exit" || command =="EXIT") {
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