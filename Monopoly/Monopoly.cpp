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

void choosePlayerIcons(vector<Player>& players) {
    char icon;
    for (int i = 0; i < players.size(); i++) {
        cout << players[i].name << ", please choose an icon for your player:" << endl;
        cout << "Enter a single character (e.g., X, O, #, @): ";
        cin >> icon;

        // Store the icon in the player's icon field
        players[i].icon = icon;

        cout << players[i].name << "'s icon is now: " << players[i].icon << endl << endl;
    }
}

void movePlayer(int playerIndex, vector<Player>& players, char p1Spot[], char p2Spot[], char p3Spot[], char p4Spot[], vector<int>& jailTurns, bool goToJail = false) {
    // Reset player's old spot when they move spaces
    switch (playerIndex) {
    case 0: p1Spot[players[playerIndex].position] = ' '; break;
    case 1: p2Spot[players[playerIndex].position] = ' '; break;
    case 2: p3Spot[players[playerIndex].position] = ' '; break;
    case 3: p4Spot[players[playerIndex].position] = ' '; break;
    }

    // Track the player's previous position
    int previousPosition = players[playerIndex].position;

    // Update player position on board
    if (goToJail) {
        players[playerIndex].position = 10; // Jail position
        players[playerIndex].jail = true;  // Set jail status to true
        cout << players[playerIndex].name << " has been sent to jail!\n";

        // Display the player's character in the "Go to Jail" space
        switch (playerIndex) {
        case 0: p1Spot[10] = players[playerIndex].icon; break;
        case 1: p2Spot[10] = players[playerIndex].icon; break;
        case 2: p3Spot[10] = players[playerIndex].icon; break;
        case 3: p4Spot[10] = players[playerIndex].icon; break;
        }

        // Initialize jailTurns to 1 so options are presented on the next turn
        jailTurns[playerIndex] = 1;
        return; // End the player's turn immediately
    }
    else {
        players[playerIndex].position = (players[playerIndex].position + players[playerIndex].rolls.back()) % 40;

        // Check if the player lands on the "Go to Jail" space
        if (players[playerIndex].position == 30) {
            cout << players[playerIndex].name << " landed on the 'Go to Jail' space!" << endl;
            players[playerIndex].jail = true;  // Set jail status to true
            players[playerIndex].position = 10; // Move player to Jail position

            // Display the player's character in the "Go to Jail" space
            switch (playerIndex) {
            case 0: p1Spot[10] = players[playerIndex].icon; break;
            case 1: p2Spot[10] = players[playerIndex].icon; break;
            case 2: p3Spot[10] = players[playerIndex].icon; break;
            case 3: p4Spot[10] = players[playerIndex].icon; break;
            }

            // Initialize jailTurns to 1 so options are presented on the next turn
            jailTurns[playerIndex] = 1;
            cout << players[playerIndex].name << " is now in jail.\n";
            return; // End the player's turn immediately
        }
        else {
            players[playerIndex].jail = false; // Player is not in jail
        }
    }

    // Check if the player has passed "Go"
    if (previousPosition > players[playerIndex].position) {
        players[playerIndex].balance += 200;
        cout << players[playerIndex].name << " passed 'Go' and collected $200!\n";
        cout << players[playerIndex].name << "'s updated balance: $" << players[playerIndex].balance << endl;
    }
    if (players[playerIndex].position == 0) {
        players[playerIndex].lap++;
    }

	// Check if the player has landed on a Community Chest space
    if (players[playerIndex].position == 2 || players[playerIndex].position == 17 || players[playerIndex].position == 33) {
        cout << players[playerIndex].name << " landed on a Community Chest space!" << endl;
        drawCommunityChestCard(playerIndex, players);
		if (players[playerIndex].jailCard) {
			cout << players[playerIndex].name << " has a 'Get Out of Jail Free' card!" << endl;
			cout << "You can use this card to get out of jail at any time." << endl;
		}
        
    }

	// Check if the player has landed on a Chance space
    if (players[playerIndex].position == 7 || players[playerIndex].position == 22 || players[playerIndex].position == 36) {
        cout << players[playerIndex].name << " landed on a Chance space!" << endl;
        drawChanceCard(playerIndex, players);
		if (players[playerIndex].jailCard) {
			cout << players[playerIndex].name << " has a 'Get Out of Jail Free' card!" << endl;
			cout << "You can use this card to get out of jail at any time." << endl;
		}
    } 

	// Check if the player has landed on an Income Tax space
    if (players[playerIndex].position == 4) { //Income Tax Initiated for position on the board
        cout << players[playerIndex].name << " landed on a Income Tax!" << endl;
		cout << "You must pay $200 in taxes." << endl;
		players[playerIndex].balance -= 200;
		if (players[playerIndex].balance < 0) {
			cout << "You don't have enough money to pay the tax! You go bankrupt." << endl;
		}
        cout << players[playerIndex].name << "'s updated balance: $" << players[playerIndex].balance << endl;
    }

    // New player position
    switch (playerIndex) {
    case 0: p1Spot[players[playerIndex].position] = players[playerIndex].icon; break;
    case 1: p2Spot[players[playerIndex].position] = players[playerIndex].icon; break;
    case 2: p3Spot[players[playerIndex].position] = players[playerIndex].icon; break;
    case 3: p4Spot[players[playerIndex].position] = players[playerIndex].icon; break;
    }
}

int main() {
    srand(time(0));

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

    choosePlayerIcons(players);

    // Determine the order of play
    determinePlayerOrder(players);

    // Initializing different spots to put on board for each player to jump between
    char p1Spot[40] = { ' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ' };
    char p2Spot[40] = { ' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ' };
    char p3Spot[40] = { ' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ' };
    char p4Spot[40] = { ' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ' };

    std::cout << '\n';

    // Initialize a way to end the game
    bool running = true;

    // Inform users of their starting balances
    std::cout << '\n' << "You each have: $1500 units in monopoly money to begin!" << '\n';

    // Making every space have its own personalized property 
    std::string spaces[41] = { "PASS GO!", "WHITECHAPEL ROAD", "COMMUNITY CHEST", "OLD KENT ROAD", "INCOME TAX", "MARLEBONE STATION", "THE ANGEL ISLINGTON", "CHANCE", "EUSTON ROAD",
                               "PENTONVILLE ROAD", "JAIL", "JUST VISITING", "PALL MALL", "ELECTRICAL COMPANY", "WHITEHALL", "NORTH UMBERLAND AVENUE", "FENCHURCH ST STATION",
                               " BOW STREET", "COMMUNITY CHEST", "MARLBOROUGH STREET", "VINE STREET", "FREE PARKING", "STRAND", "CHANCE", "FLEET STREET", "TRAFALGAR SQUARE","LIVERPOOL ST STATION",
                               "LEICESTER SQUARE", "COVENTRY STREET", "WATER WORKS", "PICCADILLY", "GO TO JAIL", "REGENT STREET", "OXFORD STREET", "COMMUNITY CHEST", "BOND STREET",
                               "KINGS CROSS STATION", "CHANCE", "PARK LANE", "NATIONAL INSURANCE", "MAYFAIR" };

    int turn = 0;
    string command;
    vector<int> consecutiveDoubles(numPlayers, 0); // Initialize consecutiveDoubles vector
    vector<int> jailTurns(numPlayers, 0); // Track how many turns a player has been in jail

    while (true) {
        displayBoard(p1Spot, p2Spot, p3Spot, p4Spot);

        // Handle jailed player's turn
        if (players[turn].jail) {
            if (jailTurns[turn] == 0) {
                // First turn in jail: Announce and skip options
                cout << players[turn].name << " is in jail. They must wait for their next turn to attempt to leave.\n";
                jailTurns[turn]++;
            }
            else if (jailTurns[turn] == 1 || jailTurns[turn] == 2) {
                // Second or third turn in jail: Present options
                cout << players[turn].name << " is in jail. You have two options:\n";
                cout << "1. Pay $50 fine to get out of jail (if balance >= $50).\n";
                cout << "2. Attempt to roll doubles.\n";
                cout << "Enter 'pay' to pay the fine or 'roll' to roll the dice: \n ";
				cout << "Your current balance is $" << players[turn].balance << endl; // Display current balance so player can decided whether to pay or not
                cin >> command;

				if (command == "pay" || command == "PAY" || command == "p" || command == "P") { //Added new commands to pay fine
                    if (players[turn].balance >= 50) {
                        players[turn].balance -= 50; // Deduct $50 from the player's balance
                        players[turn].jail = false; 
                        jailTurns[turn] = 0;
                        cout << players[turn].name << " paid the fine and is now out of jail.\n";
                        cout << players[turn].name << "'s updated balance: $" << players[turn].balance << endl; // Display updated balance
                    }
                    else {
                        cout << "Insufficient balance to pay the fine. You must roll the dice.\n";
                    }
                }



                if (players[turn].jail) { // Still in jail, attempt to roll doubles
                    pair<int, int> diceRoll = rollDice();
                    int die1 = diceRoll.first;
                    int die2 = diceRoll.second;
                    cout << players[turn].name << " rolled: " << die1 << " + " << die2 << endl;

                    if (die1 == die2) {
                        players[turn].jail = false;
                        jailTurns[turn] = 0;
                        cout << "You rolled doubles and are now out of jail!\n";
                    }
                    else {
                        jailTurns[turn]++;
                        if (jailTurns[turn] == 3) {
                            players[turn].jail = false;
                            jailTurns[turn] = 0;
                            cout << players[turn].name << " has spent 2 turns in jail and is now free.\n";
                        }
                        else {
                            cout << "You did not roll doubles. You remain in jail.\n";
                        }
                    }
                }
            }
        }
        else {
            // Handle regular player's turn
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
                        movePlayer(turn, players, p1Spot, p2Spot, p3Spot, p4Spot, jailTurns, true);
                        consecutiveDoubles[turn] = 0;
                    }
                    else {
                        cout << "You rolled a double, roll again" << endl;
                        movePlayer(turn, players, p1Spot, p2Spot, p3Spot, p4Spot, jailTurns);
                        continue; // Allow the player to roll again
                    }
                }
                else {
                    consecutiveDoubles[turn] = 0;
                    movePlayer(turn, players, p1Spot, p2Spot, p3Spot, p4Spot, jailTurns);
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

        // Increment the turn at the end of each player's turn
        turn = (turn + 1) % numPlayers;
    }
    return 0;
}
