#include <iostream>
#include <string>
#include <cmath>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>

#include "chance.h"
#include "community_chest.h"
#include "GameStart.h"

using namespace std;

// Function to roll two dice
pair<int, int> rollDice() {
    return make_pair(rand() % 6 + 1, rand() % 6 + 1);
}

//function to move game pieces around the board
void displayBoard(char p1Spot[], char p2Spot[], char p3Spot[], char p4Spot[]) {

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
    std::cout << "       |    " << p1Spot[10]  << "     |     " << p1Spot[9] << "    |    " << p1Spot[8] << "     |    " << p1Spot[7] << "     |    " << p1Spot[6] << "     |    " << p1Spot[5] << "     |    " << p1Spot[4] << "     |    " << p1Spot[3] << "     |    " << p1Spot[2] << "     |   " << p1Spot[1] << "      |    " << p1Spot[0] << "     |  COLLECT    " << '\n';
    std::cout << "       |    " << p2Spot[10]  << "     |     " << p2Spot[9] << "    |    " << p2Spot[8] << "     |    " << p2Spot[7] << "     |    " << p2Spot[6] << "     |    " << p2Spot[5] << "     |    " << p2Spot[4] << "     |    " << p2Spot[3] << "     |    " << p2Spot[2] << "     |   " << p2Spot[1] << "      |    " << p2Spot[0] << "     |  $2000      " << '\n';
    std::cout << "       |    " << p3Spot[10]  << "     |     " << p3Spot[9] << "    |    " << p3Spot[8] << "     |    " << p3Spot[7] << "     |    " << p3Spot[6] << "     |    " << p3Spot[5] << "     |    " << p3Spot[4] << "     |    " << p3Spot[3] << "     |    " << p3Spot[2] << "     |   " << p3Spot[1] << "      |    " << p3Spot[0] << "     |  AS YOU     " << '\n';
    std::cout << "       |    " << p4Spot[10]  << "     |     " << p4Spot[9] << "    |    " << p4Spot[8] << "     |    " << p4Spot[7] << "     |    " << p4Spot[6] << "     |    " << p4Spot[5] << "     |    " << p4Spot[4] << "     |    " << p4Spot[3] << "     |    " << p4Spot[2] << "     |   " << p4Spot[1] << "      |    " << p4Spot[0] << "     |  PASS GO    " << '\n';
    std::cout << "       |__________|__________|__________|__________|__________|__________|__________|__________|__________|__________|__________|             " << '\n';
    std::cout << " JUST               PENTONVI   EUSTON     CHANCE    THE ANGEL  MARLEBONE    INCOME     OLD KENT COMMUNTIY    WHITECHAP                        " << '\n';
    std::cout << " VISITING            ROAD       ROAD         ?      ISLINGTON   STATION       TAX        ROAD      CHEST       ROAD         \n                    " << '\n';

}

void movePlayer(int playerIndex, vector<Player>& players, char p1Spot[], char p2Spot[], char p3Spot[], char p4Spot[]) {
    //reset player's old spot when they move spaces
    switch (playerIndex) {
    case 0:p1Spot[players[playerIndex].position] = ' '; break;
    case 1:p2Spot[players[playerIndex].position] = ' '; break;
    case 2:p3Spot[players[playerIndex].position] = ' '; break;
    case 3:p4Spot[players[playerIndex].position] = ' '; break;
    }

    //update player position on board
    players[playerIndex].position = (players[playerIndex].position + players[playerIndex].rolls.back()) % 40;

    //New player position
    switch (playerIndex) {
    case 0:p1Spot[players[playerIndex].position] = 'X'; break;
    case 1:p2Spot[players[playerIndex].position] = 'O'; break;
    case 2:p3Spot[players[playerIndex].position] = '['; break;
    case 3:p4Spot[players[playerIndex].position] = '<'; break;
    }
}

int main()
{
    // Welcome message and get number of players
    welcomeMessage();
    int numPlayers = getNumberOfPlayers();
    vector<Player> players = getPlayerNames(numPlayers);

    // Option to display game rules
    char showRules;
    cout << "Would you like to see the game rules? (y/n): ";
    cin >> showRules;
    if (showRules == 'y' || showRules == 'Y') {
        displayGameRules();
    }

    // Determine the order of play
    determinePlayerOrder(players);

    //Initialising different spots to put on board for each player to jump between
    char p1Spot[40] = { ' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ' };
    char p2Spot[40] = { ' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ' };
    char p3Spot[40] = { ' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ' };
    char p4Spot[40] = { ' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ' };

    std::cout << '\n';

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

	//Function to draw a random chance card
    srand(time(0)); // Seed random number generator            //implement am if statement when space positions are working to operate this function when chance is landed on
    drawChanceCard(); // Call the function
        
    srand(time(0)); // Seed random number generator
	drawCommunityChestCard(); // Call the function       //again implement if statement to operate this function when community chest is landed on
     
    int turn = 0;
    string command;

    while (true) {

        displayBoard(p1Spot, p2Spot, p3Spot, p4Spot);

        cout << players[turn].name << "'s turn. Type 'r'/'roll' to roll the dice or 'e'/'exit' to quit: \n";
        cin >> command;

        if (command == "roll"|| command == "ROLL" || command == "r" || command == "R") {
            // Properly store the dice roll values
            pair<int, int> diceRoll = rollDice();
            int die1 = diceRoll.first;
            int die2 = diceRoll.second;
            int total = die1 + die2;

            players[turn].rolls.push_back(total);
            cout << "\n" << players[turn].name << " rolled: " << die1 << " + " << die2 << " = " << total << endl;

            movePlayer(turn, players, p1Spot, p2Spot, p3Spot, p4Spot);

            // Switch to next player
            turn = (turn + 1) % numPlayers;
        }
        else if (command == "exit" || command =="EXIT" || command == "e" || command == "E") {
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