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
#include "board.h"
#include "dice.h"

using namespace std;

// Function to roll two dice
pair<int, int> rollDice() {
    return make_pair(rand() % 6 + 1, rand() % 6 + 1);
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
                               "PENTONVILLE ROAD", "JAIL", "JUST VISITING", "PALL MALL", "ELECTRICAL COMPANY", "WHITEHALL", "NORTH UMBERLAND AVENUE", "FENCHURCH ST STATION",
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
    vector<int> consecutiveDoubles(numPlayers, 0); // Initialize consecutiveDoubles vector

    while (true) {

        displayBoard(p1Spot, p2Spot, p3Spot, p4Spot);

        cout << players[turn].name << "'s turn. Type 'r'/'roll' to roll the dice or 'e'/'exit' to quit: \n";
        cin >> command;

        if (command == "roll" || command == "ROLL" || command == "r" || command == "R") {
            // Properly store the dice roll values
            pair<int, int> diceRoll = rollDice();
            int die1 = diceRoll.first;
            int die2 = diceRoll.second;
            int total = die1 + die2;

            players[turn].rolls.push_back(total);
            cout << "\n" << players[turn].name << " rolled: " << die1 << " + " << die2 << " = " << total << endl;

            if (die1 == die2) {
                consecutiveDoubles[turn]++;
                if (consecutiveDoubles[turn] == 2) {
                    cout << "You rolled a double two times in a row, go to jail" << endl;
                    players[turn].position = 10; // Assuming position 10 is Jail
                    consecutiveDoubles[turn] = 0;
                    turn = (turn + 1) % numPlayers;
                }
                else {
                    cout << "You rolled a double, roll again" << endl;
                    movePlayer(turn, players, p1Spot, p2Spot, p3Spot, p4Spot);
                    continue;
                }
            }
            else {
                consecutiveDoubles[turn] = 0;
                movePlayer(turn, players, p1Spot, p2Spot, p3Spot, p4Spot);
                turn = (turn + 1) % numPlayers;
            }
        }
        else if (command == "exit" || command == "EXIT" || command == "e" || command == "E") {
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
