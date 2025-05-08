#include <iostream>
#include <string>
#include "moveHandler.h"
#include "properties.h"
#include "movePlayer.h"
#include "board.h"


using namespace std;

void handleCommand(
    const std::string& command,
    int& turn,
    std::vector<Player>& players,
    std::vector<int>& consecutiveDoubles,
    std::vector<int>& jailTurns,
    int& freeParkingPot,
    char p1Spot[],
    char p2Spot[],
    char p3Spot[],
    char p4Spot[],
    std::vector<int>& propertyOwners,
    std::vector<int>& propertyPrices,
    std::vector<int>& rentPrices,
    std::vector<std::string>& properties,
    std::vector<std::string>& propertyColors,
    std::vector<int>& houses,
    std::vector<int>& hotels,
    std::vector<int>& housePrices,
    std::vector<int>& hotelPrices
) {
    if (command == "roll" || command == "ROLL" || command == "r" || command == "R") {
        pair<int, int> diceRoll = rollDice();
        int die1 = diceRoll.first;
        int die2 = diceRoll.second;
        int total = die1 + die2;

        players[turn].addRoll(total); // Use a method to add roll to history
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
            }
        }
        else {
            consecutiveDoubles[turn] = 0;
            movePlayer(turn, players, p1Spot, p2Spot, p3Spot, p4Spot, jailTurns, false, propertyPrices, rentPrices, propertyOwners, properties);
        }
    }
    else if (command == "properties" || command == "p" || command == "P") {
        displayProperties(players, propertyOwners, properties, propertyColors, houses, hotels);
    }
    else if (command == "build" || command == "b" || command == "B" || command == "BUILD") {
        buildHousesAndHotels(turn, players, propertyOwners, houses, hotels, propertyColors, properties, housePrices, hotelPrices);
    }
    else if (command == "pot" || command == "POT") {
        cout << "The Free Parking pot currently has $" << freeParkingPot << ".\n";
    }
    else if (command == "trade" || command == "t" || command == "T" || command == "TRADE") {
        tradeProperties(players, propertyOwners, properties, turn);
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
        exit(0); // Exit the game
    }
    else {
        cout << "Invalid command. Type 'r'/'roll' to roll the dice, 'p' to see properties/ownership, 't' to trade properties, 'b' to build on owned properties, 'pot' to see the contents of the free parking pot or 'e'/'exit' to quit.\n";
    }
}