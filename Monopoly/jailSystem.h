#pragma once

#include <vector>
#include <string>
#include "movePlayer.h"

void handleJail(
    int turn,
    std::vector<Player>& players,
    std::vector<int>& jailTurns,
    int& freeParkingPot
);

