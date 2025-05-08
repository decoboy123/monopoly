#pragma once

#include <vector>
#include <string>
#include "movePlayer.h"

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
);
