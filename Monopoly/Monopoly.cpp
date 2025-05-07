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
#include "Properties.h"
#include "rules.h"

using namespace std;

void sendPlayerToJail(Player& player, vector<int>& jailTurns, int playerIndex) {
    cout << player.getName() << " has been sent directly to jail!\n";
    player.setInJail(true); // Use setter for jail status
    jailTurns[playerIndex] = 0; // Reset jail turns
    player.setPosition(10); // Move the player to the jail position on the board
}

// Function to roll two dice
pair<int, int> rollDice() {
    return make_pair(rand() % 6 + 1, rand() % 6 + 1);
}

void choosePlayerIcons(vector<Player>& players) {
    char icon;
    for (int i = 0; i < players.size(); i++) {
        cout << players[i].getName() << ", please choose an icon for your player:" << endl;
        cout << "Enter a single character (e.g., X, O, #, @): ";
        cin >> icon;

        // Store the icon in the player's icon field
        players[i].setIcon(icon); // Use setter for icon

        cout << players[i].getName() << "'s icon is now: " << players[i].getIcon() << endl << endl;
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
    initialMessage();

   int turn = 0;
    string command;
    vector<int> consecutiveDoubles(numPlayers, 0); // Initialize consecutiveDoubles vector
    vector<int> jailTurns(numPlayers, 0); // Track how many turns a player has been in jail

    while (true) {
        displayBoard(p1Spot, p2Spot, p3Spot, p4Spot);

        // Check for game-ending conditions
        for (int i = 0; i < players.size(); i++) {
            if (players[i].getBalance() >= 5000) { // Use getter for balance
                cout << "Congratulations! " << players[i].getName() << " has won the game of Monopoly!\n";
                return 0; // End the game
            }
            if (players[i].getBalance() <= 0 || players[i].isBankrupt()) { // Use getter for balance and bankrupt status
                cout << players[i].getName() << " is at risk of bankruptcy!\n";

                // Allow the player to sell properties to recover funds
                while (players[i].getBalance() < 0) {
                    cout << players[i].getName() << ", your balance is $" << players[i].getBalance() << ".\n";
                    cout << "You can sell properties to recover funds.\n";
                    cout << "Type 'sell' to sell a property or 'bankrupt' to declare bankruptcy: ";
                    string action;
                    cin >> action;

                    if (action == "sell") {
                        sellPropertyToBoard(players[i], i, propertyOwners, propertyPrices, properties);
                    }
                    else if (action == "bankrupt") {
                        break;
                    }
                    else {
                        cout << "Invalid action. Please try again.\n";
                    }

                    // Check if the player has recovered
                    if (players[i].getBalance() >= 0) {
                        cout << players[i].getName() << " has recovered and is no longer at risk of bankruptcy.\n";
                        break;
                    }
                }

                // Replace the bankrupt player's symbol with a blank space on their specific board array
                if (i == 0) { // Player 1
                    for (int j = 0; j < 40; j++) {
                        if (p1Spot[j] == players[i].getIcon()) p1Spot[j] = ' ';
                    }
                }
                else if (i == 1) { // Player 2
                    for (int j = 0; j < 40; j++) {
                        if (p2Spot[j] == players[i].getIcon()) p2Spot[j] = ' ';
                    }
                }
                else if (i == 2) { // Player 3
                    for (int j = 0; j < 40; j++) {
                        if (p3Spot[j] == players[i].getIcon()) p3Spot[j] = ' ';
                    }
                }
                else if (i == 3) { // Player 4
                    for (int j = 0; j < 40; j++) {
                        if (p4Spot[j] == players[i].getIcon()) p4Spot[j] = ' ';
                    }
                }
                players.erase(players.begin() + i); // Remove the bankrupt player
                i--; // Adjust index after removal
            }
        }

        // Check if only one player remains
        if (players.size() == 1) {
            cout << "Congratulations! " << players[0].getName() << " is the last player remaining and wins the game of Monopoly!\n";
            return 0; // End the game
        }

        if (players[turn].isInJail()) { // Use getter for jail status
            // Jail logic (unchanged)
            if (players[turn].hasJailCard()) { // Use getter for jail card
                cout << players[turn].getName() << ", you have a 'Get Out of Jail Free' card.\n";
                cout << "Would you like to use it? (y/n): ";
                char useCard;
                cin >> useCard;
                if (useCard == 'y' || useCard == 'Y') {
                    players[turn].setJailCard(false); // Use setter for jail card
                    players[turn].setInJail(false);    // Release from jail
                    jailTurns[turn] = 0;          // Reset jail turns
                    cout << players[turn].getName() << " used their 'Get Out of Jail Free' card and is now out of jail.\n";
                    continue;
                }
            }

            cout << players[turn].getName() << " is in jail. You have the following options:\n";
            cout << "1. Pay $50 fine to get out of jail (if balance >= $50).\n";
            cout << "2. Attempt to roll doubles.\n";
            cout << "Enter 'pay' to pay the fine or 'roll' to roll the dice: \n";
            cout << "Your current balance is $" << players[turn].getBalance() << endl;
            cin >> command;

            if (command == "pay" || command == "PAY" || command == "p" || command == "P") {
                if (players[turn].getBalance() >= 50) {
                    players[turn].setBalance(players[turn].getBalance() - 50); // Use setter for balance
                    freeParkingPot += 50; // Add the fine to the Free Parking pot
                    players[turn].setInJail(false); // Use setter for jail status
                    jailTurns[turn] = 0;
                    cout << players[turn].getName() << " paid the fine and is now out of jail.\n";
                }
                else {
                    cout << "Insufficient balance to pay the fine. You must roll the dice.\n";
                }
            }

            if (players[turn].isInJail()) { // Use getter for jail status
                pair<int, int> diceRoll = rollDice();
                int die1 = diceRoll.first;
                int die2 = diceRoll.second;
                cout << players[turn].getName() << " rolled: " << die1 << " + " << die2 << endl;

                if (die1 == die2) {
                    players[turn].setInJail(false); // Use setter for jail status
                    jailTurns[turn] = 0;
                    cout << "You rolled doubles and are now out of jail!\n";
                }
                else {
                    jailTurns[turn]++;
                    if (jailTurns[turn] == 4) {
                        players[turn].setInJail(false); // Use setter for jail status
                        jailTurns[turn] = 0;
                        cout << players[turn].getName() << " has spent 3 turns in jail and is now free.\n";
                    }
                    else {
                        cout << "You did not roll doubles. You have another attempt to roll doubles.\n";
                    }
                }
            }
        }
        else {
            // Handle regular player's turn
            cout << players[turn].getName() << "'s turn. Type 'r'/'roll' to roll the dice, 'p' to see properties/ownership, 't' to trade properties, 'b' to build on owned properties, 'pot' to see the contents of the free parking pot or 'e'/'exit' to quit: \n";
            cin >> command;

            if (command == "roll" || command == "ROLL" || command == "r" || command == "R") {
                pair<int, int> diceRoll = rollDice();
                int die1 = diceRoll.first;
                int die2 = diceRoll.second;
                int total = die1 + die2;

                players[turn].addRoll(total); // Use a method to add roll to history
                cout << "\n" << players[turn].getName() << " rolled: " << die1 << " + " << die2 << " = " << total << endl;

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
                    cout << player.getName() << "'s rolls: ";
                    for (int roll : player.getRolls()) {
                        cout << roll << " ";
                    }
                    cout << endl;
                }
                break;
            }
            else {
                cout << "Invalid command. Type 'r'/'roll' to roll the dice, 'p' to see properties/ownership, 't' to trade properties, 'b' to build on owned properties, 'pot' to see the contents of the free parking pot or 'e'/'exit' to quit.\n";
				continue; // Skip incrementing the turn and return to the player's input
            }
        }

            // Increment the turn at the end of each player's turn
            turn = (turn + 1) % players.size();
		}
	

	return 0;
}
