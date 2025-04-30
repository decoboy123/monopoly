#include "Chance.h"
#include "GameStart.h"
#include "monopoly.h"
#include <iostream>

using namespace std;

void drawChanceCard(int playerIndex, std::vector<Player>& players) {

    int event = rand() % 7; //chooses random event from 1-7, can change the 7 if we want to
    switch (event) {
    case 0:
        cout << players[playerIndex].name << " draws a Chance card: Advance to Go (Collect $200)" << '\n';
        // Move player to Go (position 0) and collect $200
        players[playerIndex].position = 0;
        players[playerIndex].balance += 200;
        break;
    case 1:
        cout << players[playerIndex].name << " draws a Chance card: Bank pays you a dividend of $50" << '\n';
        // Add $50 to player's balance
        players[playerIndex].balance += 50;
        break;
    case 2:
        cout << players[playerIndex].name << " draws a Chance card: Go back 3 spaces" << '\n';
        // Move player 3 spaces back
        players[playerIndex].position = (players[playerIndex].position - 3);
        break;
    case 3:
        cout << players[playerIndex].name << " draws a Chance card: Go directly to Jail! Do not pass Go, do not collect $200" << '\n';
        // Send player to Jail (position 10)
        players[playerIndex].position = 10;
        players[playerIndex].jail = true;


        break;
    case 4:
        cout << players[playerIndex].name << " draws a Chance card: Pay poor tax of $15" << '\n';
        // Subtract $15 from player's balance
        players[playerIndex].balance -= 15;
        freeParkingPot += 15;
        if (players[playerIndex].balance < 15) {
            players[playerIndex].bankrupt = true;
            break;
    case 5:
        cout << players[playerIndex].name << " draws a Chance card: Take a trip to Marlebone Station" << '\n';
        // Move player to Marlebone Station (position 5)
        players[playerIndex].position = 5;
        break;


    case 6:
        cout << players[playerIndex].name << " draws a Chance card: Your building loan matures! Collect $150" << '\n';
        // Add $150 to the player's balance
        players[playerIndex].balance += 150;
        break;

    default:
        cout << "Unknown Chance card event!" << endl;
        break;
        }
        cout << players[playerIndex].name << "'s updated balance: $" << players[playerIndex].balance << endl;
    }
}