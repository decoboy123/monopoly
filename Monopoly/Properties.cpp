#include "Properties.h"
#include <vector>
#include <iostream>

using namespace std;
vector<int> propertyOwners(40, -1); // -1 indicates the property is not owned
vector<int> propertyPrices = { 0, 60, 0, 60, 0, 200, 100, 0, 100, 120, 0, 140, 150, 140, 160, 200, 180, 0, 180, 200, 0, 220, 0, 220, 240, 200, 260, 260, 150, 280, 0, 300, 300, 0, 320, 200, 0, 350, 0, 400 }; // property prices
vector<int> rentPrices = { 0, 2, 0, 4, 0, 25, 6, 0, 6, 8, 0, 10, 25, 10, 12, 25, 14, 0, 14, 16, 0, 18, 0, 18, 20, 25, 22, 22, 25, 22, 0, 26, 26, 0, 28, 25, 0, 35, 0, 50 }; // rent prices

vector<string> properties= { "PASS GO!", "WHITECHAPEL ROAD", "COMMUNITY CHEST", "OLD KENT ROAD", "INCOME TAX", "MARLEBONE STATION", "THE ANGEL ISLINGTON", "CHANCE", "EUSTON ROAD",
                               "PENTONVILLE ROAD", "JUST VISITING", "PALL MALL", "ELECTRICAL COMPANY", "WHITEHALL", "NORTH UMBERLAND AVENUE", "FENCHURCH ST STATION",
                               " BOW STREET", "COMMUNITY CHEST", "MARLBOROUGH STREET", "VINE STREET", "FREE PARKING", "STRAND", "CHANCE", "FLEET STREET", "TRAFALGAR SQUARE","LIVERPOOL ST STATION",
                               "LEICESTER SQUARE", "COVENTRY STREET", "WATER WORKS", "PICCADILLY", "GO TO JAIL", "REGENT STREET", "OXFORD STREET", "COMMUNITY CHEST", "BOND STREET",
                               "KINGS CROSS STATION", "CHANCE", "PARK LANE", "NATIONAL INSURANCE", "MAYFAIR" };

vector<int> houses(40, 0); // Initialize with 0 houses on each property
vector<int> hotels(40, 0); // Initialize with 0 hotels on each property

vector<vector<int>> houseRentPrices = {
    {0}, {10, 30, 90, 160}, {0}, {20, 60, 180, 320}, {0}, {30, 90, 270, 400}, {0}, {30, 90, 270, 400}, {40, 100, 300, 450}, {0},
    {50, 150, 450, 625}, {0}, {50, 150, 450, 625}, {60, 180, 500, 700}, {0}, {70, 200, 550, 750}, {0}, {70, 200, 550, 750}, {80, 220, 600, 800}, {0},
    {90, 250, 700, 875}, {0}, {90, 250, 700, 875}, {100, 300, 750, 925}, {0}, {110, 330, 800, 975}, {110, 330, 800, 975}, {0}, {120, 360, 850, 1025}, {0},
    {130, 390, 900, 1100}, {130, 390, 900, 1100}, {0}, {150, 450, 1000, 1200}, {0}, {175, 500, 1100, 1300}, {0}, {200, 600, 1400, 1700}
}; // Rent prices with 1 to 4 houses

vector<int> hotelRentPrices = { 0, 250, 0, 450, 0, 550, 0, 550, 600, 0, 750, 0, 750, 900, 0, 950, 0, 950, 1000, 0, 1050, 0, 1050, 1100, 0, 1150, 1150, 0, 1200, 0, 1275, 1275, 0, 1400, 0, 1500, 0, 2000 };

vector<string> propertyColors = { "", "Brown", "", "Brown", "", "", "Light Blue", "", "Light Blue", "Light Blue", "", "Pink", "", "Pink", "Pink", "", "Orange", "", "Orange", "Orange", "", "Red", "", "Red", "Red", "", "Yellow", "Yellow", "", "Yellow", "", "Green", "Green", "", "Green", "", "", "Dark Blue",  "", "Dark Blue" }; // Color groups for properties

