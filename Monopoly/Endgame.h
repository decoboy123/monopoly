#ifndef ENDGAME_H
#define ENDGAME_H

#include <iostream>
#include <vector>
#include "movePlayer.h"
#include "Monopoly.h"
#include "Gamestart.h"
#include "Properties.h"

// Function declaration for checkEndGame
bool checkEndGame(
    std::vector<Player>& players,
    char p1Spot[],
    char p2Spot[],
    char p3Spot[],
    char p4Spot[],
    std::vector<int>& propertyOwners,
    std::vector<int>& propertyPrices,
    std::vector<std::string>& properties
);

#endif