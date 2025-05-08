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
    case 0: p1Spot[players[turn].getPosition()] = ' '; break;
    case 1: p2Spot[players[turn].getPosition()] = ' '; break;
    case 2: p3Spot[players[turn].getPosition()] = ' '; break;
    case 3: p4Spot[players[turn].getPosition()] = ' '; break;
    }

    // Track the player's previous position
    int previousPosition = players[turn].getPosition();

    // Update player position on board
    if (goToJail) {
        players[turn].setPosition(10); // Jail position
        players[turn].setInJail(true);  // Set jail status to true
        cout << players[turn].getName() << " has been sent to jail!\n";

        // Display the player's character in the "Go to Jail" space
        switch (turn) {
        case 0: p1Spot[10] = players[turn].getIcon(); break;
        case 1: p2Spot[10] = players[turn].getIcon(); break;
        case 2: p3Spot[10] = players[turn].getIcon(); break;
        case 3: p4Spot[10] = players[turn].getIcon(); break;
        }

        // Initialize jailTurns to 1 so options are presented on the next turn
        jailTurns[turn] = 1;
        return; // End the player's turn immediately
    }
    else {
        players[turn].setPosition((players[turn].getPosition() + players[turn].getRolls().back()) % 40);

        // Check if the player lands on the "Go to Jail" space
        if (players[turn].getPosition() == 30) {
            cout << players[turn].getName() << " landed on the 'Go to Jail' space!" << endl;
            players[turn].setInJail(true);  // Set jail status to true
            players[turn].setPosition(10); // Move player to Jail position

            // Display the player's character in the "Go to Jail" space
            switch (turn) {
            case 0: p1Spot[10] = players[turn].getIcon(); break;
            case 1: p2Spot[10] = players[turn].getIcon(); break;
            case 2: p3Spot[10] = players[turn].getIcon(); break;
            case 3: p4Spot[10] = players[turn].getIcon(); break;
            }

            // Initialize jailTurns to 1 so options are presented on the next turn
            jailTurns[turn] = 1;
            cout << players[turn].getName() << " is now in jail.\n";
            return; // End the player's turn immediately
        }
        else {
            players[turn].setInJail(false); // Player is not in jail
        }
    }

    // Check if the player has passed "Go"
    if (previousPosition > players[turn].getPosition()) {
        players[turn].setBalance(players[turn].getBalance() + 200);
        cout << players[turn].getName() << " passed 'Go' and collected $200!\n";
        cout << players[turn].getName() << "'s updated balance: $" << players[turn].getBalance() << endl;
    }
    if (players[turn].getPosition() == 0) {
        players[turn].incrementLap();
    }

    // Check if the player has landed on a Community Chest space
    if (players[turn].getPosition() == 2 || players[turn].getPosition() == 17 || players[turn].getPosition() == 33) {
        cout << players[turn].getName() << " landed on a Community Chest space!" << endl;
        drawCommunityChestCard(turn, players);
        if (players[turn].hasJailCard()) {
            cout << players[turn].getName() << " has a 'Get Out of Jail Free' card!" << endl;
            cout << "You can use this card to get out of jail at any time." << endl;
        }
    }

    // Check if the player has landed on a Chance space
    if (players[turn].getPosition() == 7 || players[turn].getPosition() == 22 || players[turn].getPosition() == 36) {
        cout << players[turn].getName() << " landed on a Chance space!" << endl;
        drawChanceCard(turn, players);
        if (players[turn].hasJailCard()) {
            cout << players[turn].getName() << " has a 'Get Out of Jail Free' card!" << endl;
            cout << "You can use this card to get out of jail at any time." << endl;
        }
    }

    // Check if the player has landed on Free Parking space
    if (players[turn].getPosition() == 20) { 
        cout << players[turn].getName() << " landed on Free Parking!\n";
        if (freeParkingPot > 0) {
            cout << players[turn].getName() << " collects $" << freeParkingPot << " from the Free Parking pot!\n";
            players[turn].setBalance(players[turn].getBalance() + freeParkingPot); // Add the pot to the player's balance
            freeParkingPot = 0; // Reset the pot
            cout << players[turn].getName() << "'s updated balance: $" << players[turn].getBalance() << endl;
        } else {
            cout << "The Free Parking pot is empty... for now.\n";
        }
    }

    // Check if the player has landed on an Income Tax space
    if (players[turn].getPosition() == 4) { // Income Tax Initiated for position on the board
        cout << players[turn].getName() << " landed on Income Tax!" << endl;
        cout << "You must pay $200 in taxes." << endl;
        players[turn].setBalance(players[turn].getBalance() - 200);
        freeParkingPot += 200;
        if (players[turn].getBalance() < 0) {
            players[turn].setBankrupt(true);
        }
        cout << players[turn].getName() << "'s updated balance: $" << players[turn].getBalance() << endl;
    }

    // Check if the player has landed on a Super Tax space
    if (players[turn].getPosition() == 38) { // Super Tax Initiated for position on the board
        cout << players[turn].getName() << " landed on Super Tax!" << endl;
        cout << "You must pay $100 in taxes." << endl;
        players[turn].setBalance(players[turn].getBalance() - 100);
        freeParkingPot += 100;
        if (players[turn].getBalance() < 0) {
            players[turn].setBankrupt(true);
        }
        cout << players[turn].getName() << "'s updated balance: $" << players[turn].getBalance() << endl;
    }

    // New player position
    switch (turn) {
    case 0: p1Spot[players[turn].getPosition()] = players[turn].getIcon(); break;
    case 1: p2Spot[players[turn].getPosition()] = players[turn].getIcon(); break;
    case 2: p3Spot[players[turn].getPosition()] = players[turn].getIcon(); break;
    case 3: p4Spot[players[turn].getPosition()] = players[turn].getIcon(); break;
    }

    // Check if the player has completed at least one round
    if (previousPosition > players[turn].getPosition()) {
        players[turn].incrementLap();
    }

    // Check if the player landed on a property
    if (players[turn].getPosition() < propertyPrices.size()) {
        // Exclude special spots
        if (players[turn].getPosition() != 0 && players[turn].getPosition() != 2 && players[turn].getPosition() != 4 &&
            players[turn].getPosition() != 7 && players[turn].getPosition() != 10 && players[turn].getPosition() != 17 &&
            players[turn].getPosition() != 20 && players[turn].getPosition() != 22 && players[turn].getPosition() != 30 &&
            players[turn].getPosition() != 33 && players[turn].getPosition() != 36 && players[turn].getPosition() != 38) {

            if (propertyPrices[players[turn].getPosition()] > 0) {
                int owner = propertyOwners[players[turn].getPosition()];
                if (owner == -1) {
                    // Property is not owned
                    if (players[turn].getLap() > 0) { // Use getter for lap
                        cout << players[turn].getName() << " landed on " << properties[players[turn].getPosition()]
                            << "! Would you like to buy it for $" << propertyPrices[players[turn].getPosition()] << "? (y / n): \n";
                        cout << "Your current balance: $" << players[turn].getBalance() << "\n"; // Use getter for balance
                        string buyProperty;
                        cin >> buyProperty;

                        if (buyProperty == "y" || buyProperty == "Y" || buyProperty == "YES" || buyProperty == "yes") {
                            if (players[turn].getBalance() >= propertyPrices[players[turn].getPosition()]) { // Use getter for balance and position
                                players[turn].setBalance(players[turn].getBalance() - propertyPrices[players[turn].getPosition()]); // Use setter for balance
                                propertyOwners[players[turn].getPosition()] = turn; // Use getter for position
                                cout << players[turn].getName() << " bought the property for $"
                                    << propertyPrices[players[turn].getPosition()] << ".\n";
                                cout << players[turn].getName() << "'s new balance: $" << players[turn].getBalance() << "\n";
                            }
                            else {
                                cout << "You don't have enough money to buy this property! You need $"
                                    << propertyPrices[players[turn].getPosition()] << " to buy it.\n";
                            }
                        }
                        else if (buyProperty == "n" || buyProperty == "N" || buyProperty == "NO" || buyProperty == "no") {
                            cout << players[turn].getName() << " chose not to buy the property.\n";
                        }
                    }
                }
                else if (owner != turn) {
                    // Property is owned by another player
                    int rent = rentPrices[players[turn].getPosition()]; // Use getter for position

                    // Check for houses or hotels
                    if (hotels[players[turn].getPosition()] > 0) { // Use getter for position
                        rent = hotelRentPrices[players[turn].getPosition()]; // Use getter for position
                    }
                    else if (houses[players[turn].getPosition()] > 0) { // Use getter for position
                        rent = houseRentPrices[players[turn].getPosition()][houses[players[turn].getPosition()] - 1]; // Use getter for position
                    }

                    if (propertyColors[players[turn].getPosition()] == "Train Station") {
                        int trainStationsOwned = 0;

                        // Count the number of train stations owned by the property's owner
                        for (size_t i = 0; i < propertyOwners.size(); ++i) {
                            if (propertyColors[i] == "Train Station" && propertyOwners[i] == owner) {
                                trainStationsOwned++;
                            }
                        }

                        // Adjust rent based on the number of train stations owned
                        switch (trainStationsOwned) {
                        case 1: rent = 25; break;  // Rent for 1 train station
                        case 2: rent = 50; break;  // Rent for 2 train stations
                        case 3: rent = 100; break; // Rent for 3 train stations
                        case 4: rent = 200; break; // Rent for 4 train stations
                        default: rent = 0; break;  // No train stations owned
                        }
                    }

                    players[turn].setBalance(players[turn].getBalance() - rent); // Use getter and setter for balance
                    players[owner].setBalance(players[owner].getBalance() + rent); // Use getter and setter for balance

                    if (players[turn].getBalance() < rent) { // Use getter for balance
                        cout << players[turn].getName() << " cannot afford the rent and is bankrupt!\n";
                        players[turn].setBankrupt(true); // Use setter for bankrupt status
                    }
                    else {
                        cout << players[turn].getName() << " paid $" << rent << " in rent to "
                            << players[owner].getName() << ".\n";
                        cout << players[turn].getName() << "'s updated balance: $" << players[turn].getBalance() << "\n";
                        cout << players[owner].getName() << "'s updated balance: $" << players[owner].getBalance() << "\n";
                    }
                }
            }
        }
    }
}

void sendPlayerToJail(Player& player, vector<int>& jailTurns, int playerIndex) {
    cout << player.getName() << " has been sent directly to jail!\n";
    player.setInJail(true); // Use setter for jail status
    jailTurns[playerIndex] = 0; // Reset jail turns
    player.setPosition(10); // Move the player to the jail position on the board
}

pair<int, int> rollDice() {
    return make_pair(rand() % 6 + 1, rand() % 6 + 1);
}



