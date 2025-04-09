#include "Chance.h"
#include "GameStart.h"
#include <iostream>

using namespace std;

void drawChanceCard(int playerIndex, std::vector<Player>& players) {

    int event = rand() % 8; //chooses random event from 1-12, can change the 12 if more or less switches made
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
        // Send player to Jail (position 30)
        players[playerIndex].position = 30;
        break;
    case 4:
        cout << players[playerIndex].name << " draws a Chance card: Pay poor tax of $15" << '\n';
        // Subtract $15 from player's balance
        players[playerIndex].balance -= 15;
        break;
    case 5:
        cout << players[playerIndex].name << " draws a Chance card: Take a trip to Marlebone Station" << '\n';
        // Move player to Marlebone Station (position 5)
        players[playerIndex].position = 5;
        break;
    case 6:
        cout << players[playerIndex].name << " draws a Chance card: You have been elected Chairman of the Board! Pay each player $50" << '\n';
        // Deduct $50 from the player's balance and give it to each other player
        players[playerIndex].balance -= 50 * (players.size() - 1);
        for (int i = 0; i < players.size(); i++) {
            if (i != playerIndex) {
                players[i].balance += 50;
            }
        }
    case 7:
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