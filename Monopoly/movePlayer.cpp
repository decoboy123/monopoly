#include "movePlayer.h"
#include "community_chest.h"
#include "monopoly.h"
#include "Chance.h"
#include "gamestart.h"
#include "properties.h"

#include <iostream>
#include <vector>

using namespace std;

void movePlayer(int playerIndex, std::vector<Player>& players, char p1Spot[], char p2Spot[], char p3Spot[], char p4Spot[], std::vector<int>& jailTurns, bool goToJail) {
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
        cout << players[playerIndex].name << " landed on Income Tax!" << endl;
        cout << "You must pay $200 in taxes." << endl;
        players[playerIndex].balance -= 200;
        if (players[playerIndex].balance < 0) {
            cout << "You don't have enough money to pay the tax! You go bankrupt." << endl;
        }
        cout << players[playerIndex].name << "'s updated balance: $" << players[playerIndex].balance << endl;
    }

    // Check if the player has landed on a Super Tax space
    if (players[playerIndex].position == 38) { //Super Tax Initiated for position on the board
        cout << players[playerIndex].name << " landed on Super Tax!" << endl;
        cout << "You must pay $100 in taxes." << endl;
        players[playerIndex].balance -= 100;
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

    // Check if the player has completed at least one round
    if (previousPosition > players[playerIndex].position) {
        players[playerIndex].lap++;
    }

    // Check if the player landed on a property
    if (players[playerIndex].position < propertyPrices.size()) {
        // Exclude special spots
        if (players[playerIndex].position != 0 && players[playerIndex].position != 2 && players[playerIndex].position != 4 &&
            players[playerIndex].position != 7 && players[playerIndex].position != 10 && players[playerIndex].position != 17 &&
            players[playerIndex].position != 20 && players[playerIndex].position != 22 && players[playerIndex].position != 30 &&
            players[playerIndex].position != 33 && players[playerIndex].position != 36 && players[playerIndex].position != 38) {

            if (propertyPrices[players[playerIndex].position] > 0) {
                int owner = propertyOwners[players[playerIndex].position];
                if (owner == -1) {
                    // Property is not owned
                    if (players[playerIndex].lap > 0) {
                        cout << players[playerIndex].name << " landed on " << properties[players[playerIndex].position] << "!. Would you like to buy it for $" << propertyPrices[players[playerIndex].position] << " ? (y / n) : \n ";
						cout << "Your current balance: $" << players[playerIndex].balance << "\n";
                        string buyProperty;
                        cin >> buyProperty;
						
                        if (buyProperty == "y" || buyProperty == "Y" || buyProperty == "YES" || buyProperty == "yes") {
                            if (players[playerIndex].balance >= propertyPrices[players[playerIndex].position]) {
                                players[playerIndex].balance -= propertyPrices[players[playerIndex].position];
                                propertyOwners[players[playerIndex].position] = playerIndex;
                                cout << players[playerIndex].name << " bought the property for $" << propertyPrices[players[playerIndex].position] << ".\n";
								cout << players[playerIndex].name << "'s new balance: $" << players[playerIndex].balance << "\n";
                            }
							else if (players[playerIndex].balance < propertyPrices[players[playerIndex].position]) {
								cout << "You don't have enough money to buy this property! You need $" << propertyPrices[players[playerIndex].position] << " to buy it.\n";
							}
                        }
						if (buyProperty == "n" || buyProperty == "N" || buyProperty == "NO" || buyProperty == "no") {
							cout << players[playerIndex].name << " chose not to buy the property.\n";
						}
                    }
                }
                else if (owner != playerIndex) {
                    // Property is owned by another player

                    int rent = rentPrices[players[playerIndex].position];
                    players[playerIndex].balance -= rent;
                    players[owner].balance += rent;
                    cout << players[playerIndex].name << " landed on " << players[owner].name << "'s property and paid $" << rent << " in rent.\n";
                    cout << players[playerIndex].name << "'s new balance: $" << players[playerIndex].balance << "\n";
                    cout << players[owner].name << "'s new balance: $" << players[owner].balance << "\n";
                }
            }
        }
    }
}



