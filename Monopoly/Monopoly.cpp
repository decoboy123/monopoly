#include <iostream>
#include <string>
#include <cmath>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include "chance.h"
#include "community_chest.h"
#include "movePlayer.h"
#include "GameStart.h"
#include "board.h"
#include "dice.h"
#include "Properties.h"

using namespace std;

void sendPlayerToJail(Player& player, vector<int>& jailTurns, int playerIndex) {
    cout << player.name << " has been sent directly to jail!\n";
    player.jail = true;
    jailTurns[playerIndex] = 0; // Reset jail turns
    // Move the player to the jail position on the board
    player.position = 10; 
}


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

int freeParkingPot = 0; // Tracks the accumulated money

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

	std::cout << '\n' << "You can type 'exit' or 'e' at any time to end the game." << '\n';

	std::cout << '\n' << "You can type 'roll' or 'r' at any time to roll the dice." << '\n';

	std::cout << '\n'  << "You can type properties or 'p' at any time to see the properties and ownership." << '\n';

	std::cout << '\n' << "You can type 'build' at any time to build houses or hotels." << '\n';

	std::cout << '\n' << "You can type 'trade' at any time to trade properties." << '\n';

	std::cout << '\n' << "You can type 'pot' at any time to see the Free Parking pot." << '\n';

    int turn = 0;
    string command;
    vector<int> consecutiveDoubles(numPlayers, 0); // Initialize consecutiveDoubles vector
    vector<int> jailTurns(numPlayers, 0); // Track how many turns a player has been in jail

    while (true) {
        displayBoard(p1Spot, p2Spot, p3Spot, p4Spot);

        // Check for game-ending conditions
        for (int i = 0; i < players.size(); i++) {
            if (players[i].balance >= 5000) {
                cout << "Congratulations! " << players[i].name << " has won the game of Monopoly!\n";
                return 0; // End the game
            }
            if (players[i].balance <= 0 || players[i].bankrupt == true) {
                cout << players[i].name << " has declared bankruptcy and is out of the game.\n";


                // Replace the bankrupt player's symbol with a blank space on their specific board array
                if (i == 0) { // Player 1
                    for (int j = 0; j < 40; j++) {
                        if (p1Spot[j] == players[i].icon) p1Spot[j] = ' ';
                    }
                }
                else if (i == 1) { // Player 2
                    for (int j = 0; j < 40; j++) {
                        if (p2Spot[j] == players[i].icon) p2Spot[j] = ' ';
                    }
                }
                else if (i == 2) { // Player 3
                    for (int j = 0; j < 40; j++) {
                        if (p3Spot[j] == players[i].icon) p3Spot[j] = ' ';
                    }
                }
                else if (i == 3) { // Player 4
                    for (int j = 0; j < 40; j++) {
                        if (p4Spot[j] == players[i].icon) p4Spot[j] = ' ';
                    }
                }
                players.erase(players.begin() + i); // Remove the bankrupt player
                i--; // Adjust index after removal
            }
        }

        // Check if only one player remains
        if (players.size() == 1) {
            cout << "Congratulations! " << players[0].name << " is the last player remaining and wins the game of Monopoly!\n";
            return 0; // End the game
        }

        if (players[turn].jail) {
            // Jail logic (unchanged)
            if (players[turn].jailCard) {
                cout << players[turn].name << ", you have a 'Get Out of Jail Free' card.\n";
                cout << "Would you like to use it? (y/n): ";
                char useCard;
                cin >> useCard;
                if (useCard == 'y' || useCard == 'Y') {
                    players[turn].jailCard = false; // Use the card
                    players[turn].jail = false;    // Release from jail
                    jailTurns[turn] = 0;          // Reset jail turns
                    cout << players[turn].name << " used their 'Get Out of Jail Free' card and is now out of jail.\n";
                    continue;
                }
            }

            cout << players[turn].name << " is in jail. You have the following options:\n";
            cout << "1. Pay $50 fine to get out of jail (if balance >= $50).\n";
            cout << "2. Attempt to roll doubles.\n";
            cout << "Enter 'pay' to pay the fine or 'roll' to roll the dice: \n";
            cout << "Your current balance is $" << players[turn].balance << endl;
            cin >> command;

            if (command == "pay" || command == "PAY" || command == "p" || command == "P") {
                if (players[turn].balance >= 50) {
                    players[turn].balance -= 50;
					freeParkingPot += 50; // Add the fine to the Free Parking pot
                    players[turn].jail = false;
                    jailTurns[turn] = 0;
                    cout << players[turn].name << " paid the fine and is now out of jail.\n";
                }
                else {
                    cout << "Insufficient balance to pay the fine. You must roll the dice.\n";
                }
            }

            if (players[turn].jail) {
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
                        cout << players[turn].name << " has spent 3 turns in jail and is now free.\n";
                    }
                    else {
                        cout << "You did not roll doubles. You have another attempt to roll doubles.\n";
                    }
                }
            }
        }
        else {
            // Handle regular player's turn
            cout << players[turn].name << "'s turn. Type 'r'/'roll' to roll the dice, 'p' to see properties/ownership, 't' to trade properties, 'b' to build on owned properties, 'pot' to see the contents of the free parking pot or 'e'/'exit' to quit: \n";
            cin >> command;

            if (command == "roll" || command == "ROLL" || command == "r" || command == "R") {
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
                        movePlayer(turn, players, p1Spot, p2Spot, p3Spot, p4Spot, jailTurns, true, propertyPrices, rentPrices, propertyOwners, properties);
                        consecutiveDoubles[turn] = 0;
                    }
                    else {
                        cout << "You rolled a double, roll again" << endl;
                        movePlayer(turn, players, p1Spot, p2Spot, p3Spot, p4Spot, jailTurns, false, propertyPrices, rentPrices, propertyOwners, properties);
                        continue;
                    }
                }
                else {
                    consecutiveDoubles[turn] = 0;
                    movePlayer(turn, players, p1Spot, p2Spot, p3Spot, p4Spot, jailTurns, false, propertyPrices, rentPrices, propertyOwners, properties);
                }
            }
            else if (command == "properties" || command == "p" || command == "P") {
                displayProperties(players, propertyOwners, properties, propertyColors, houses, hotels);
                cout << '\n' << "You can now continue your turn. Type 'roll' to roll the dice or 'exit' to quit.\n";
                continue; // Skip incrementing the turn and return to the player's input
            }
            else if (command == "build" || command == "b" || command == "B" || command == "BUILD") {
                buildHousesAndHotels(turn, players, propertyOwners, houses, hotels, propertyColors, properties, housePrices, hotelPrices);
                cout << '\n' << "You can now continue your turn. Type 'roll' to roll the dice or 'exit' to quit.\n";
                continue; // Skip incrementing the turn and return to the player's input
            }
            else if (command == "pot" || command == "POT") {
                cout << "The Free Parking pot currently has $" << freeParkingPot << ".\n";
				cout << "You can now continue your turn. Type 'roll' to roll the dice or 'exit' to quit.\n";
				continue; // Skip incrementing the turn and return to the player's input
            }
            else if (command == "trade" || command == "t" || command == "T" || command == "TRADE") {
                tradeProperties(players, propertyOwners, properties, turn);
                cout << '\n' << "You can now continue your turn. Type 'roll' to roll the dice or 'exit' to quit.\n";
                continue; // Skip incrementing the turn and return to the player's input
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
                continue; // Skip incrementing the turn and return to the player's input
            }

            // Increment the turn at the end of each player's turn
            turn = (turn + 1) % players.size();
		}
	}

	return 0;
}
