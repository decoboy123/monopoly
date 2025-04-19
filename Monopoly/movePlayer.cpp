#include "movePlayer.h"
#include "community_chest.h"
#include "monopoly.h"
#include "Chance.h"
#include "gamestart.h"
#include "properties.h"

#include <iostream>
#include <vector>

using namespace std;

void movePlayer(int turn, std::vector<Player>& players, char p1Spot[], char p2Spot[], char p3Spot[], char p4Spot[], std::vector<int>& jailTurns, bool goToJail, const std::vector<int>& propertyPrices, const std::vector<int>& rentPrices, std::vector<int>& propertyOwners, const std::vector<std::string>& properties) {
    // Reset player's old spot when they move spaces
    switch (turn) {
    case 0: p1Spot[players[turn].position] = ' '; break;
    case 1: p2Spot[players[turn].position] = ' '; break;
    case 2: p3Spot[players[turn].position] = ' '; break;
    case 3: p4Spot[players[turn].position] = ' '; break;
    }

    // Track the player's previous position
    int previousPosition = players[turn].position;

    // Update player position on board
    if (goToJail) {
        players[turn].position = 10; // Jail position
        players[turn].jail = true;  // Set jail status to true
        cout << players[turn].name << " has been sent to jail!\n";

        // Display the player's character in the "Go to Jail" space
        switch (turn) {
        case 0: p1Spot[10] = players[turn].icon; break;
        case 1: p2Spot[10] = players[turn].icon; break;
        case 2: p3Spot[10] = players[turn].icon; break;
        case 3: p4Spot[10] = players[turn].icon; break;
        }

        // Initialize jailTurns to 1 so options are presented on the next turn
        jailTurns[turn] = 1;
        return; // End the player's turn immediately
    }
    else {
        players[turn].position = (players[turn].position + players[turn].rolls.back()) % 40;

        // Check if the player lands on the "Go to Jail" space
        if (players[turn].position == 30) {
            cout << players[turn].name << " landed on the 'Go to Jail' space!" << endl;
            players[turn].jail = true;  // Set jail status to true
            players[turn].position = 10; // Move player to Jail position

            // Display the player's character in the "Go to Jail" space
            switch (turn) {
            case 0: p1Spot[10] = players[turn].icon; break;
            case 1: p2Spot[10] = players[turn].icon; break;
            case 2: p3Spot[10] = players[turn].icon; break;
            case 3: p4Spot[10] = players[turn].icon; break;
            }

            // Initialize jailTurns to 1 so options are presented on the next turn
            jailTurns[turn] = 1;
            cout << players[turn].name << " is now in jail.\n";
            return; // End the player's turn immediately
        }
        else {
            players[turn].jail = false; // Player is not in jail
        }
    }

    // Check if the player has passed "Go"
    if (previousPosition > players[turn].position) {
        players[turn].balance += 200;
        cout << players[turn].name << " passed 'Go' and collected $200!\n";
        cout << players[turn].name << "'s updated balance: $" << players[turn].balance << endl;
    }
    if (players[turn].position == 0) {
        players[turn].lap++;
    }

    // Check if the player has landed on a Community Chest space
    if (players[turn].position == 2 || players[turn].position == 17 || players[turn].position == 33) {
        cout << players[turn].name << " landed on a Community Chest space!" << endl;
        drawCommunityChestCard(turn, players);
        if (players[turn].jailCard) {
            cout << players[turn].name << " has a 'Get Out of Jail Free' card!" << endl;
            cout << "You can use this card to get out of jail at any time." << endl;
        }

    }

    // Check if the player has landed on a Chance space
    if (players[turn].position == 7 || players[turn].position == 22 || players[turn].position == 36) {
        cout << players[turn].name << " landed on a Chance space!" << endl;
        drawChanceCard(turn, players);
        if (players[turn].jailCard) {
            cout << players[turn].name << " has a 'Get Out of Jail Free' card!" << endl;
            cout << "You can use this card to get out of jail at any time." << endl;
        }
    }

	//Check if the player has landed on Free Parking space
    if (players[turn].position == 20) { 
    cout << players[turn].name << " landed on Free Parking!\n";
    if (freeParkingPot > 0) {
        cout << players[turn].name << " collects $" << freeParkingPot << " from the Free Parking pot!\n";
        players[turn].balance += freeParkingPot; // Add the pot to the player's balance
        freeParkingPot = 0; // Reset the pot
		cout << players[turn].name << "'s updated balance: $" << players[turn].balance << endl;
    } else {
        cout << "The Free Parking pot is empty... for now.\n";
    }
}

    // Check if the player has landed on an Income Tax space
    if (players[turn].position == 4) { //Income Tax Initiated for position on the board
        cout << players[turn].name << " landed on Income Tax!" << endl;
        cout << "You must pay $200 in taxes." << endl;
        players[turn].balance -= 200;
        freeParkingPot += 200;
        if (players[turn].balance < 0) {
            cout << "You don't have enough money to pay the tax! You go bankrupt." << endl;
        }
        cout << players[turn].name << "'s updated balance: $" << players[turn].balance << endl;
    }

    // Check if the player has landed on a Super Tax space
    if (players[turn].position == 38) { //Super Tax Initiated for position on the board
        cout << players[turn].name << " landed on Super Tax!" << endl;
        cout << "You must pay $100 in taxes." << endl;
        players[turn].balance -= 100;
        freeParkingPot += 100;
        if (players[turn].balance < 0) {
            cout << "You don't have enough money to pay the tax! You go bankrupt." << endl;
        }
        cout << players[turn].name << "'s updated balance: $" << players[turn].balance << endl;
    }

    // New player position
    switch (turn) {
    case 0: p1Spot[players[turn].position] = players[turn].icon; break;
    case 1: p2Spot[players[turn].position] = players[turn].icon; break;
    case 2: p3Spot[players[turn].position] = players[turn].icon; break;
    case 3: p4Spot[players[turn].position] = players[turn].icon; break;
    }

    // Check if the player has completed at least one round
    if (previousPosition > players[turn].position) {
        players[turn].lap++;
    }

    // Check if the player landed on a property
    if (players[turn].position < propertyPrices.size()) {
        // Exclude special spots
        if (players[turn].position != 0 && players[turn].position != 2 && players[turn].position != 4 &&
            players[turn].position != 7 && players[turn].position != 10 && players[turn].position != 17 &&
            players[turn].position != 20 && players[turn].position != 22 && players[turn].position != 30 &&
            players[turn].position != 33 && players[turn].position != 36 && players[turn].position != 38) {

            if (propertyPrices[players[turn].position] > 0) {
                int owner = propertyOwners[players[turn].position];
                if (owner == -1) {
                    // Property is not owned
                    if (players[turn].lap > 0) {
                        cout << players[turn].name << " landed on " << properties[players[turn].position] << "!. Would you like to buy it for $" << propertyPrices[players[turn].position] << " ? (y / n) : \n ";
						cout << "Your current balance: $" << players[turn].balance << "\n";
                        string buyProperty;
                        cin >> buyProperty;
						
                        if (buyProperty == "y" || buyProperty == "Y" || buyProperty == "YES" || buyProperty == "yes") {
                            if (players[turn].balance >= propertyPrices[players[turn].position]) {
                                players[turn].balance -= propertyPrices[players[turn].position];
                                propertyOwners[players[turn].position] = turn;
                                cout << players[turn].name << " bought the property for $" << propertyPrices[players[turn].position] << ".\n";
								cout << players[turn].name << "'s new balance: $" << players[turn].balance << "\n";
                            }
							else if (players[turn].balance < propertyPrices[players[turn].position]) {
								cout << "You don't have enough money to buy this property! You need $" << propertyPrices[players[turn].position] << " to buy it.\n";
							}
                        }
						if (buyProperty == "n" || buyProperty == "N" || buyProperty == "NO" || buyProperty == "no") {
							cout << players[turn].name << " chose not to buy the property.\n";
						}
                    }
                }
                else if (owner != turn) {
                    // Property is owned by another player
                    int rent = rentPrices[players[turn].position];

                    // Check for houses or hotels
                    if (hotels[players[turn].position] > 0) {
                        rent = hotelRentPrices[players[turn].position];
                    }
                    else if (houses[players[turn].position] > 0) {
                        rent = houseRentPrices[players[turn].position][houses[players[turn].position] - 1];
                    }

                    // Check if the property is a train station
                    if (propertyColors[players[turn].position] == "Train Station") {
                        int trainStationCount = 0;
                        for (size_t i = 0; i < propertyColors.size(); ++i) {
                            if (propertyColors[i] == "Train Station" && propertyOwners[i] == owner) {
                                trainStationCount++;
                            }
                        }
                        rent *= trainStationCount; // Rent increases based on the number of train stations owned
                    }

                    players[turn].balance -= rent;
                    players[owner].balance += rent;
                    cout << players[turn].name << " landed on " << players[owner].name << "'s property and paid $" << rent << " in rent.\n";
                    cout << players[turn].name << "'s new balance: $" << players[turn].balance << "\n";
                    cout << players[owner].name << "'s new balance: $" << players[owner].balance << "\n";
                }
            }
        }
    }
}



