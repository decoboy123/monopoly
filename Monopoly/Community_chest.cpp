#include "community_chest.h"
#include "monopoly.h"
#include <vector>
#include "gamestart.h"
#include <iostream>

using namespace std;

void drawCommunityChestCard(int playerIndex, std::vector<Player>& players) {
    int event = rand() % 11; // Chooses random event from 1-11, can change the 12 if we want to
    switch (event) {
    case 0:
        // Empty case for potential future use
        break;
    case 1:
        cout << players[playerIndex].getName() << " draws a Community card: Bank error in your favor! Collect $200" << '\n';
        players[playerIndex].setBalance(players[playerIndex].getBalance() + 200);
        break;
    case 2:
        cout << players[playerIndex].getName() << " draws a Community card: Doctor's fees! Pay $50" << '\n';
        players[playerIndex].setBalance(players[playerIndex].getBalance() - 50);
        freeParkingPot += 50;
        if (players[playerIndex].getBalance() < 0) {
            players[playerIndex].setBankrupt(true);
        }
        break;
    case 3:
        cout << players[playerIndex].getName() << " draws a Community card: Get out of Jail Free! This card may be kept until needed" << '\n';
        players[playerIndex].setJailCard(true);
        break;
    case 4:
        cout << players[playerIndex].getName() << " draws a Community card: Go to Jail! Go directly to jail, do not pass Go, do not collect $200" << '\n';
        players[playerIndex].setPosition(10);
        players[playerIndex].setInJail(true);
        break;
    case 5:
        cout << players[playerIndex].getName() << " draws a Community card: Life insurance matures! Collect $100" << '\n';
        players[playerIndex].setBalance(players[playerIndex].getBalance() + 100);
        break;
    case 6:
        cout << players[playerIndex].getName() << " draws a Community card: Pay hospital fees of $100" << '\n';
        players[playerIndex].setBalance(players[playerIndex].getBalance() - 100);
        freeParkingPot += 100;
        if (players[playerIndex].getBalance() < 0) {
            players[playerIndex].setBankrupt(true);
        }
        break;
    case 7:
        cout << players[playerIndex].getName() << " draws a Community card: Pay school fees of $150" << '\n';
        players[playerIndex].setBalance(players[playerIndex].getBalance() - 150);
        freeParkingPot += 150;
        if (players[playerIndex].getBalance() < 0) {
            players[playerIndex].setBankrupt(true);
        }
        break;
    case 8:
        cout << players[playerIndex].getName() << " draws a Community card: Receive $25 consultancy fee" << '\n';
        players[playerIndex].setBalance(players[playerIndex].getBalance() + 25);
        break;
    case 9:
        cout << players[playerIndex].getName() << " draws a Community card: You have won second prize in a beauty contest! Collect $10" << '\n';
        players[playerIndex].setBalance(players[playerIndex].getBalance() + 10);
        break;
    case 10:
        cout << players[playerIndex].getName() << " draws a Community card: You inherit $100" << '\n';
        players[playerIndex].setBalance(players[playerIndex].getBalance() + 100);
        break;
    default:
        cout << "Unknown Community card event!" << endl;
        break;
    }
    cout << players[playerIndex].getName() << "'s updated balance: $" << players[playerIndex].getBalance() << endl;
}








