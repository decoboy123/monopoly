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
#include "playerTurn.h"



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
    do {
        cout << "Would you like to see the game rules? (y/n): ";
        cin >> showRules;

        // Convert to lowercase for easier comparison
        showRules = tolower(showRules);

        if (showRules != 'y' && showRules != 'n') {
            cout << "Invalid input. Please enter 'y' for yes or 'n' for no." << endl;
        }
    } while (showRules != 'y' && showRules != 'n');

    if (showRules == 'y') {
        displayGameRules();
    }

    choosePlayerIcons(players);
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

    while (running) {
        displayBoard(p1Spot, p2Spot, p3Spot, p4Spot);

        // Check for game-ending conditions
        if (checkEndGame(players, p1Spot, p2Spot, p3Spot, p4Spot, propertyOwners, propertyPrices, properties)) {
            break; // End the game
        }

        handlePlayerTurn(turn, players, consecutiveDoubles, jailTurns, freeParkingPot, p1Spot, p2Spot, p3Spot, p4Spot, propertyPrices, rentPrices, propertyOwners, properties, propertyColors, houses, hotels, housePrices, hotelPrices);
    }

    return 0;
}
