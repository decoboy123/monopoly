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
#include "Properties.cpp"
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

	std::cout << '\n' << "You can type 'exit' at any time to end the game." << '\n';



    int turn = 0;
    string command;
    vector<int> consecutiveDoubles(numPlayers, 0); // Initialize consecutiveDoubles vector
    vector<int> jailTurns(numPlayers, 0); // Track how many turns a player has been in jail

    while (true) {
        displayBoard(p1Spot, p2Spot, p3Spot, p4Spot);

        if (players[turn].jail) {
            if (jailTurns[turn] == 0) {
                // First turn in jail: Announce but do not present options
                cout << players[turn].name << " has been sent to jail. They must wait until their next turn to attempt to leave.\n";
                jailTurns[turn]++; // Increment jail turn counter
            }
            else if (jailTurns[turn] >= 1) {
                // Check if the player has a "Get Out of Jail Free" card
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

                        // Allow the player to roll the dice for their turn
                        cout << players[turn].name << ", you may now roll the dice for your turn.\n";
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
                                    sendPlayerToJail(players[turn], jailTurns, turn);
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
                        // Move to the next player after rolling
                        turn = (turn + 1) % numPlayers;
                        continue;
                    }
                }

                // Present the original options if the player chooses not to use the card
                cout << players[turn].name << " is in jail. You have the following options:\n";
                cout << "1. Pay $50 fine to get out of jail (if balance >= $50).\n";
                cout << "2. Attempt to roll doubles.\n";
                cout << "Enter 'pay' to pay the fine or 'roll' to roll the dice: \n";
                cout << "Your current balance is $" << players[turn].balance << endl; // Display current balance
                cin >> command;

                if (command == "pay" || command == "PAY" || command == "p" || command == "P") {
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
            bool turnComplete = false;
            while (!turnComplete) {
                cout << players[turn].name << "'s turn. Type 'r'/'roll' to roll the dice, 'p' to see property ownership, or 'e'/'exit' to quit: \n";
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

					turnComplete = true; // End the player's turn
                }
                else if (command == "p" || command == "P") {
                    displayProperties(players, propertyOwners, properties);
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
                    cout << "Invalid command. Type 'roll' to roll the dice, 'p' to see property ownership or 'exit' to quit.\n";
                }
            }
        }

        // Increment the turn at the end of each player's turn
        turn = (turn + 1) % numPlayers;
    }
    return 0;
}
