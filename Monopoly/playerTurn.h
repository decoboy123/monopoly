#ifndef PLAYER_TURN_H
#define PLAYER_TURN_H

#include <vector>
#include <string>
#include "movePlayer.h"

void handlePlayerTurn(
    int& turn,
    std::vector<Player>& players,
    std::vector<int>& consecutiveDoubles,
    std::vector<int>& jailTurns,
    int& freeParkingPot,
    char p1Spot[],
    char p2Spot[],
    char p3Spot[],
    char p4Spot[],
    const std::vector<int>& propertyPrices,
    const std::vector<int>& rentPrices,
    std::vector<int>& propertyOwners,
    const std::vector<std::string>& properties,
    const std::vector<std::string>& propertyColors,
    std::vector<int>& houses,
    std::vector<int>& hotels,
    const std::vector<int>& housePrices,
    const std::vector<int>& hotelPrices
);

#endif