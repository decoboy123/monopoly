#ifndef GAMESTART_H
#define GAMESTART_H

#include <iostream>
#include <vector>
#include <string>

struct Player {
    std::string name;
    std::vector<int> rolls; // Stores dice roll history
    int initialRoll; // Stores the initial roll to determine order
    int position;
};

void welcomeMessage();
int getNumberOfPlayers();
std::vector<Player> getPlayerNames(int numPlayers);
void determinePlayerOrder(std::vector<Player>& players);
void displayGameRules();

#endif // GAMESTART_H
