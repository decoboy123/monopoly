
#ifndef MOVEPLAYER_H
#define MOVEPLAYER_H

#include "Monopoly.h"
#include "Gamestart.h"
#include <vector>
#include <string>


void movePlayer(
    int turn,
    std::vector<Player>& players,
    char p1Spot[],
    char p2Spot[],
    char p3Spot[],
    char p4Spot[],
    std::vector<int>& jailTurns,
    bool goToJail,
    const std::vector<int>& propertyPrices,
    const std::vector<int>& rentPrices,
    std::vector<int>& propertyOwners,
    const std::vector<std::string>& properties // Corrected type
);

void sendPlayerToJail(Player& player, std::vector<int>& jailTurns, int playerIndex);

std::pair<int, int> rollDice();

#endif MOVEPLAYER_H