#include "PlayerTurn.h"
#include "movePlayer.h"
#include "board.h"
#include "jailSystem.h"
#include <iostream>
#include "Properties.h"

using namespace std;

void handlePlayerTurn(
    int& turn,
    vector<Player>& players,
    vector<int>& consecutiveDoubles,
    vector<int>& jailTurns,
    int& freeParkingPot,
    char p1Spot[],
    char p2Spot[],
    char p3Spot[],
    char p4Spot[],
    const vector<int>& propertyPrices,
    const vector<int>& rentPrices,
    vector<int>& propertyOwners,
    const vector<string>& properties,
    const vector<string>& propertyColors,
    vector<int>& houses,
    vector<int>& hotels,
    const vector<int>& housePrices,
    const vector<int>& hotelPrices
) {
    string command;

    if (players[turn].isInJail()) {
        handleJail(turn, players, jailTurns, freeParkingPot);
        turn = (turn + 1) % players.size();
        return;
    }

    cout << players[turn].getName() << "'s turn. Type 'r'/'roll' to roll the dice, 'p' to see properties/ownership, 't' to trade properties, 'b' to build on owned properties, 'pot' to see the contents of the free parking pot or 'e'/'exit' to quit: \n";
    cin >> command;

    if (command == "roll" || command == "ROLL" || command == "r" || command == "R") {
        pair<int, int> diceRoll = rollDice();
        int die1 = diceRoll.first;
        int die2 = diceRoll.second;
        int total = die1 + die2;

        players[turn].addRoll(total);
        cout << "\n" << players[turn].getName() << " rolled: " << die1 << " + " << die2 << " = " << total << endl;

        if (die1 == die2) {
            consecutiveDoubles[turn]++;
            if (consecutiveDoubles[turn] == 2) {
                cout << "You rolled a double two times in a row, go to jail" << endl;
                movePlayer(turn, players, p1Spot, p2Spot, p3Spot, p4Spot, jailTurns, true, propertyPrices, rentPrices, propertyOwners, properties);
                consecutiveDoubles[turn] = 0;
            }
            else {
                cout << "You rolled a double, roll again" << endl;
                movePlayer(turn, players, p1Spot, p2Spot, p3Spot, p4Spot, jailTurns, false, propertyPrices, rentPrices, propertyOwners, properties);
                return;
            }
        }
        else {
            consecutiveDoubles[turn] = 0;
            movePlayer(turn, players, p1Spot, p2Spot, p3Spot, p4Spot, jailTurns, false, propertyPrices, rentPrices, propertyOwners, properties);
        }
    }
    else if (command == "properties" || command == "p" || command == "P") {
        displayProperties(players, propertyOwners, properties, propertyColors, houses, hotels);
        cout << '\n' << "You can now continue your turn. Type 'roll' to roll the dice or 'exit' to quit.\n";
        return;
    }
    else if (command == "build" || command == "b" || command == "B" || command == "BUILD") {
        buildHousesAndHotels(turn, players, propertyOwners, houses, hotels, propertyColors, properties, housePrices, hotelPrices);
        cout << '\n' << "You can now continue your turn. Type 'roll' to roll the dice or 'exit' to quit.\n";
        return;
    }
    else if (command == "pot" || command == "POT") {
        cout << "The Free Parking pot currently has $" << freeParkingPot << ".\n";
        cout << "You can now continue your turn. Type 'roll' to roll the dice or 'exit' to quit.\n";
        return;
    }
    else if (command == "trade" || command == "t" || command == "T" || command == "TRADE") {
        tradeProperties(players, propertyOwners, properties, turn);
        cout << '\n' << "You can now continue your turn. Type 'roll' to roll the dice or 'exit' to quit.\n";
        return;
    }
    else if (command == "exit" || command == "EXIT" || command == "e" || command == "E") {
        cout << "Game Over! Here are the roll histories:\n";
        for (const auto& player : players) {
            cout << player.getName() << "'s rolls: ";
            for (int roll : player.getRolls()) {
                cout << roll << " ";
            }
            cout << endl;
        }
        exit(0);
    }
    else {
        cout << "Invalid command. Type 'r'/'roll' to roll the dice, 'p' to see properties/ownership, 't' to trade properties, 'b' to build on owned properties, 'pot' to see the contents of the free parking pot or 'e'/'exit' to quit.\n";
        return;
    }

    turn = (turn + 1) % players.size();
}