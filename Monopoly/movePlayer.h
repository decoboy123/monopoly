
#ifndef MOVEPLAYER_H
#define MOVEPLAYER_H

#include "Monopoly.h"
#include "Gamestart.h"
#include <vector>

void movePlayer(int playerIndex, std::vector<Player>& players, char p1Spot[], char p2Spot[], char p3Spot[], char p4Spot[], std::vector<int>& jailTurns, bool goToJail = false);

#endif MOVEPLAYER_H