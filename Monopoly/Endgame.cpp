#include "EndGame.h"
#include <iostream>
#include <vector>
#include "movePlayer.h"
#include "Monopoly.h"
#include "Gamestart.h"
#include "Properties.h"

using namespace std;

bool checkEndGame(
    vector<Player>& players,
    char p1Spot[],
    char p2Spot[],
    char p3Spot[],
    char p4Spot[],
    vector<int>& propertyOwners, // No change
    vector<int>& propertyPrices, // Changed from float to int
    vector<string>& properties   // No change
) {
    for (int i = 0; i < players.size(); i++) {
        if (players[i].getBalance() >= 5000) { // Check if a player has won by reaching the balance goal
            cout << "Congratulations! " << players[i].getName() << " has won the game of Monopoly!\n";
            return true; // End the game
        }

        if (players[i].getBalance() < 0) { // Check if the player is at risk of bankruptcy
            cout << players[i].getName() << " is at risk of bankruptcy with a balance of $" << players[i].getBalance() << ".\n";

            bool recovered = false; // Track if the player recovers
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
                    players[i].setBankrupt(false); // Reset bankruptcy status
                    recovered = true;
                    break;
                }
            }

            // If the player did not recover, remove them from the game
            if (!recovered) {
                cout << players[i].getName() << " has declared bankruptcy and is out of the game.\n";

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
    }

    // Check if only one player remains
    if (players.size() == 1) {
        cout << "Congratulations! " << players[0].getName() << " is the last player remaining and wins the game of Monopoly!\n";
        return true; // End the game
    }

    return false; // Game is still running
}