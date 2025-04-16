#ifndef PROPERTIES_H
#define PROPERTIES_H

#include "Monopoly.h"
#include "Gamestart.h"
#include <vector>
#include <iostream>

using namespace std;

extern vector<int> propertyOwners;
extern vector<int> propertyPrices;
extern vector<int> rentPrices;
extern vector<string> properties;
extern std::vector<int> houses; // Number of houses on each property
extern std::vector<int> hotels; // Number of hotels on each property
extern std::vector<std::vector<int>> houseRentPrices; // Rent prices with 1 to 4 houses
extern std::vector<int> hotelRentPrices; // Rent prices with hotels
extern std::vector<std::string> propertyColors; // Color groups for properties




#endif PROPERTIES_H