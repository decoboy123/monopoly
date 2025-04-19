#include "community_chest.h"
#include "monopoly.h"
#include <vector>
#include "gamestart.h"
#include <iostream>

using namespace std;

void drawCommunityChestCard(int playerIndex, std::vector<Player>& players){
    int event = rand() % 11; //chooses random event from 1-11, can change the 12 if we want to 
    switch (event) {
    case 0:
        
    case 1:
        cout << players[playerIndex].name << " draws a Community card : Bank error in your favor! Collect $200" << '\n';
        players[playerIndex].balance += 200;
        break;
    case 2:
        cout << players[playerIndex].name << " draws a Community card : Doctor's fees! Pay $50" << '\n';
        players[playerIndex].balance -= 50;
        freeParkingPot += 50;
        if (players[playerIndex].balance < 0) {
            cout << "You don't have enough money to pay the fee! You go bankrupt." << endl;
        }
        break;
    case 3:
        cout << players[playerIndex].name << " draws a Community card : Get out of Jail Free! This card may be kept until needed" << '\n';
        players[playerIndex].jailCard = true;
        break;
    case 4:
        cout << players[playerIndex].name << " draws a Community card : Go to Jail! Go directly to jail, do not pass Go, do not collect $200" << '\n';
        players[playerIndex].position = 10;
		// Send player to Jail (position 10)
		players[playerIndex].jail = true;

        break;
    case 5:
        cout << players[playerIndex].name << " draws a Community card : Life insurance matures! Collect $100" << '\n';
        players[playerIndex].balance += 100;
        break;
    case 6:
        cout << players[playerIndex].name << " draws a Community card : Pay hospital fees of $100" << '\n';
        players[playerIndex].balance -= 100;
		freeParkingPot += 100;
        if (players[playerIndex].balance < 0) {
            cout << "You don't have enough money to pay the hospital fee! You go bankrupt." << endl;
        }
        break;
    case 7:
        cout << players[playerIndex].name << " draws a Community card : Pay school fees of $150" << '\n';
        players[playerIndex].balance -= 150;
		freeParkingPot += 150;
        if (players[playerIndex].balance < 0) {
            cout << "You don't have enough money to pay the school fees! You go bankrupt." << endl;
        }
        break;
    case 8:
        cout << players[playerIndex].name << " draws a Community card : Receive $25 consultancy fee" << '\n';
        players[playerIndex].balance += 25;
        break;
    case 9:
        cout << players[playerIndex].name << " draws a Community card : You have won second prize in a beauty contest! Collect $10" << '\n';
        players[playerIndex].balance += 10;
        break;
    case 10:
        cout << players[playerIndex].name << " draws a Community card : You inherit $100" << '\n';
        players[playerIndex].balance += 100;
        break;
    
    default:
        cout << "Unknown Community card event!" << endl;
        break;
    }
    cout << players[playerIndex].name << "'s updated balance: $" << players[playerIndex].balance << endl;
}








