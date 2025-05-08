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
#include "EndGame.h"
#include "jailSystem.h"


using namespace std;

int freeParkingPot = 0; // Global variable to track free parking spot money

int main() {
    srand(static_cast<unsigned int>(time(0)));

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
        if (checkEndGame(players, p1Spot, p2Spot, p3Spot, p4Spot, propertyOwners, propertyPrices, properties)) {
            return 0; // End the game
        }

        // Handle jail logic
        if (players[turn].isInJail()) {
            handleJail(turn, players, jailTurns, freeParkingPot); // Call the jail handling function
            turn = (turn + 1) % players.size(); // Move to the next player's turn
            continue; // Skip the rest of the turn logic for the jailed player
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
