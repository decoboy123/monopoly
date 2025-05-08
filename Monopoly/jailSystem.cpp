#include "jailSystem.h"
#include <iostream>
#include <string>
#include "movePlayer.h"

using namespace std;

void handleJail(
    int turn,
    std::vector<Player>& players,
    std::vector<int>& jailTurns,
    int& freeParkingPot
) {
    if (players[turn].hasJailCard()) {
        cout << players[turn].getName() << ", you have a 'Get Out of Jail Free' card.\n";
        cout << "Would you like to use it? (y/n): ";
        char useCard;
        cin >> useCard;
        if (useCard == 'y' || useCard == 'Y') {
            players[turn].setJailCard(false);
            players[turn].setInJail(false);
            jailTurns[turn] = 0;
            cout << players[turn].getName() << " used their 'Get Out of Jail Free' card and is now out of jail.\n";
            return; // End the turn
        }
    }

    cout << players[turn].getName() << " is in jail. You have the following options:\n";
    cout << "1. Pay $50 fine to get out of jail (if balance >= $50).\n";
    cout << "2. Attempt to roll doubles.\n";
    cout << "Enter 'pay' to pay the fine or 'roll' to roll the dice: \n";
    cout << "Your current balance is $" << players[turn].getBalance() << endl;
    string command;
    cin >> command;

    if (command == "pay" || command == "PAY" || command == "p" || command == "P") {
        if (players[turn].getBalance() >= 50) {
            players[turn].setBalance(players[turn].getBalance() - 50);
            freeParkingPot += 50;
            players[turn].setInJail(false);
            jailTurns[turn] = 0;
            cout << players[turn].getName() << " paid the fine and is now out of jail.\n";
        }
        else {
            cout << "Insufficient balance to pay the fine. You must roll the dice on your next turn.\n";
        }
        return; // End the turn
    }

    if (command == "roll" || command == "ROLL" || command == "r" || command == "R") {
        pair<int, int> diceRoll = rollDice();
        int die1 = diceRoll.first;
        int die2 = diceRoll.second;
        cout << players[turn].getName() << " rolled: " << die1 << " + " << die2 << endl;

        if (die1 == die2) {
            players[turn].setInJail(false);
            jailTurns[turn] = 0;
            cout << "You rolled doubles and are now out of jail!\n";
        }
        else {
            jailTurns[turn]++;
            if (jailTurns[turn] == 3) { // Player has spent 3 turns in jail
                players[turn].setInJail(false);
                jailTurns[turn] = 0;
                cout << players[turn].getName() << " has spent 3 turns in jail and is now free.\n";
            }
            else {
                cout << "You did not roll doubles. You remain in jail for "
                    << (3 - jailTurns[turn]) << " more turn(s).\n";
            }
        }
        return; // End the turn
    }

    cout << "Invalid command. Your turn is over.\n";
    return; // End the turn
}