#pragma once

#include <vector>
#include <string>
#include <map>
#include "GameStart.h"

// extern tells the compiler that these variables are defined in another file

// Global variables
extern std::vector<int> propertyOwners;
extern std::vector<int> propertyPrices;
extern std::vector<int> rentPrices;
extern std::vector<std::string> properties;
extern std::vector<int> houses;
extern std::vector<int> hotels;
extern std::vector<std::vector<int>> houseRentPrices;
extern std::vector<int> hotelRentPrices;
extern std::vector<std::string> propertyColors;
extern std::vector<int> housePrices;
extern std::vector<int> hotelPrices;

// Function declarations
void sellPropertyToBoard(Player& player, int playerID, std::vector<int>& propertyOwners, std::vector<int>& propertyPrices, const std::vector<std::string>& properties);
void buildHousesAndHotels(int turn, std::vector<Player>& players, std::vector<int>& propertyOwners, std::vector<int>& houses, std::vector<int>& hotels, const std::vector<std::string>& propertyColors, const std::vector<std::string>& properties, const std::vector<int>& housePrices, const std::vector<int>& hotelPrices);
void tradeProperties(std::vector<Player>& players, std::vector<int>& propertyOwners, const std::vector<std::string>& properties, int turn);

