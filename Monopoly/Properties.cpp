// Properties.cpp
#include "Properties.h"
#include "GameStart.h"
#include <vector>
#include <string>
#include <map>
#include <iostream>


using namespace std;

vector<int> propertyOwners(40, -1); // -1 indicates the property is not owned
vector<int> propertyPrices = { 0, 60, 0, 60, 0, 200, 100, 0, 100, 120, 0, 140, 150, 140, 160, 200, 180, 0, 180, 200, 0, 220, 0, 220, 240, 200, 260, 260, 150, 280, 0, 300, 300, 0, 320, 200, 0, 350, 0, 400 };
vector<int> rentPrices = { 0, 2, 0, 4, 0, 25, 6, 0, 6, 8, 0, 10, 25, 10, 12, 25, 14, 0, 14, 16, 0, 18, 0, 18, 20, 25, 22, 22, 25, 22, 0, 26, 26, 0, 28, 25, 0, 35, 0, 50 };
vector<string> properties = { "PASS GO!", "WHITECHAPEL ROAD", "COMMUNITY CHEST", "OLD KENT ROAD", "INCOME TAX", "MARLEBONE STATION", "THE ANGEL ISLINGTON", "CHANCE", "EUSTON ROAD",
                               "PENTONVILLE ROAD", "JUST VISITING", "PALL MALL", "ELECTRICAL COMPANY", "WHITEHALL", "NORTH UMBERLAND AVENUE", "FENCHURCH ST STATION",
                               "BOW STREET", "COMMUNITY CHEST", "MARLBOROUGH STREET", "VINE STREET", "FREE PARKING", "STRAND", "CHANCE", "FLEET STREET", "TRAFALGAR SQUARE","LIVERPOOL ST STATION",
                               "LEICESTER SQUARE", "COVENTRY STREET", "WATER WORKS", "PICCADILLY", "GO TO JAIL", "REGENT STREET", "OXFORD STREET", "COMMUNITY CHEST", "BOND STREET",
                               "KINGS CROSS STATION", "CHANCE", "PARK LANE", "NATIONAL INSURANCE", "MAYFAIR" };
vector<int> houses(40, 0);
vector<int> hotels(40, 0);
vector<vector<int>> houseRentPrices = {
    {0}, {10, 30, 90, 160}, {0}, {20, 60, 180, 320}, {0}, {0} ,{30, 90, 270, 400}, {0}, {30, 90, 270, 400}, {40, 100, 300, 450}, {0},
    {50, 150, 450, 625}, {0}, {50, 150, 450, 625}, {60, 180, 500, 700}, {0}, {70, 200, 550, 750}, {0}, {70, 200, 550, 750}, {80, 220, 600, 800}, {0},
    {90, 250, 700, 875}, {0}, {90, 250, 700, 875}, {100, 300, 750, 925}, {0}, {110, 330, 800, 975}, {110, 330, 800, 975}, {0}, {120, 360, 850, 1025}, {0},
    {130, 390, 900, 1100}, {130, 390, 900, 1100}, {0}, {150, 450, 1000, 1200}, {0}, {0}, {175, 500, 1100, 1300}, {0}, {200, 600, 1400, 1700}
};
vector<int> hotelRentPrices = { 0, 250, 0, 450, 0, 550, 0, 550, 600, 0, 750, 0, 750, 900, 0, 950, 0, 950, 1000, 0, 1050, 0, 1050, 1100, 0, 1150, 1150, 0, 1200, 0, 1275, 1275, 0, 1400, 0, 1500, 0, 2000 };
vector<string> propertyColors = { "", "Brown", "", "Brown", "", "Train Station", "Light Blue", "", "Light Blue", "Light Blue", "", "Pink", "Utility", "Pink", "Pink", "Train Station", "Orange", "", "Orange", "Orange", "", "Red", "", "Red", "Red", "Train Station", "Yellow", "Yellow", "Utility", "Yellow", "", "Green", "Green", "", "Green", "Train Station", "" ,"Dark Blue", "", "Dark Blue"};


vector<int> housePrices = { 0, 50, 0, 50, 0, 0, 50, 0, 50, 50, 0, 100, 0, 100, 100, 0, 100, 0, 100, 100, 0, 150, 0, 150, 150, 0, 150, 150, 0, 150, 0, 200, 200, 0, 200, 0, 0, 200, 0, 200 };

vector<int> hotelPrices = { 0, 250, 0, 450, 0, 200, 550, 0, 550, 600, 0, 750, 0, 750, 900, 0, 950, 0, 950, 1000, 0, 1050, 0, 1050, 1100, 0, 1150, 1150, 0, 1200, 0, 1275, 1275, 0, 1400, 0, 1500, 0, 2000 };


void buildHousesAndHotels(int turn, std::vector<Player>& players, std::vector<int>& propertyOwners, std::vector<int>& houses, std::vector<int>& hotels, const std::vector<std::string>& propertyColors, const std::vector<std::string>& properties, const std::vector<int>& housePrices, const std::vector<int>& hotelPrices) {
    std::map<std::string, int> colorCount;
    std::map<std::string, int> ownedCount;

    // Count the number of properties for each color and how many the player owns
    for (size_t i = 0; i < properties.size(); ++i) {
        if (propertyOwners[i] == turn) {
            ownedCount[propertyColors[i]]++;
        }
        colorCount[propertyColors[i]]++;
    }

    // Check if the player owns all properties of a color
    bool canBuild = false;
    for (const auto& color : colorCount) {
        if (ownedCount[color.first] == color.second) {
            canBuild = true;
            break;
        }
    }

    // If the player cannot build, display a message and return
    if (!canBuild) {
        std::cout << "You cannot build houses or hotels because you do not own all properties of any color group.\n";
        return;
    }

    // Check if the player owns all properties of a color
    for (const auto& color : colorCount) {
        if (ownedCount[color.first] == color.second) {
            std::cout << "You own all properties of the " << color.first << " color group!\n";

            // Allow the player to build houses or hotels
            for (size_t i = 0; i < properties.size(); ++i) {
                if (propertyColors[i] == color.first) {
                    std::cout << "Property: " << properties[i] << "\n";
                    std::cout << "Houses: " << houses[i] << ", Hotels: " << hotels[i] << "\n";
                    std::cout << "Would you like to build a house or hotel here? (house/hotel/none): ";
					std::cout << "Your current balance: $" << players[turn].getBalance() << "\n";
					std::cout << "House price for this spot: $" << housePrices[i] << ", Hotel price for this spot: $" << hotelPrices[i] << "\n";
                    std::string choice;
                    std::cin >> choice;

                    if (choice == "house" && houses[i] < 4) {
                        if (players[turn].getBalance() >= housePrices[i]) {
                            players[turn].setBalance(players[turn].getBalance() - housePrices[i]); // Deduct the house price
                            houses[i]++;
                            std::cout << "You built a house on " << properties[i] << ".\n";
                            std::cout << "Your new balance: $" << players[turn].getBalance() << "\n";
                        }
                        else {
                            std::cout << "You don't have enough money to build a house here.\n";
                        }
                    }
                    else if (choice == "hotel" && houses[i] == 4 && hotels[i] < 1) {
                        if (players[turn].getBalance() >= hotelPrices[i]) {
                            players[turn].setBalance(players[turn].getBalance() - hotelPrices[i]); // Deduct the hotel price
                            hotels[i]++;
                            houses[i] = 0; // Replace houses with a hotel
                            std::cout << "You built a hotel on " << properties[i] << ".\n";
                            std::cout << "Your new balance: $" << players[turn].getBalance() << "\n";
                        }
                        else {
                            std::cout << "You don't have enough money to build a hotel here.\n";
                        }
                    }
                    else if (choice == "none") {
                        std::cout << "You chose not to build anything on " << properties[i] << ".\n";
                    }
                    else {
                        std::cout << "Invalid choice or maximum houses/hotels already built.\n";
                    }
                }
            }
        }
    }
}


// Function to handle trading between players
void tradeProperties(vector<Player>& players, vector<int>& propertyOwners, const vector<string>& properties, int turn) {
    char targetIcon;
    int yourPropertyIndex = -1, theirPropertyIndex = -1;
    int moneyOffer = 0, moneyRequest = 0;

    cout << "Enter the icon of the player you want to trade with: ";
    cin >> targetIcon;

    // Find the target player based on the icon
    int toPlayer = -1;
    for (int i = 0; i < players.size(); i++) {
        if (players[i].getIcon() == targetIcon) { // Use the getter for icon
            toPlayer = i;
            break;
        }
    }

    if (toPlayer == -1) {
        cout << "No player with the icon '" << targetIcon << "' was found. Trade canceled.\n";
        return;
    }

    cout << "Do you want to trade a property for another property? (y/n): ";
    char propertyTradeChoice;
    cin >> propertyTradeChoice;

    if (propertyTradeChoice == 'y' || propertyTradeChoice == 'Y') {
        // Property-for-property trade
        cout << "Enter the index of the property you want to offer (0-" << properties.size() - 1 << "): ";
        cin >> yourPropertyIndex;

        if (yourPropertyIndex < 0 || yourPropertyIndex >= properties.size() || propertyOwners[yourPropertyIndex] != turn) {
            cout << "Invalid property selection or you do not own this property.\n";
            return;
        }

        int theirPropertyIndex = -1;
        do {
            cout << "Enter the index of the property you want from " << players[toPlayer].getName() << " (0-" << properties.size() - 1 << "): ";
            cin >> theirPropertyIndex;

            // Validate the input
            if (cin.fail() || theirPropertyIndex < 0 || theirPropertyIndex >= properties.size()) {
                cout << "Invalid input. Please enter a number between 0 and " << properties.size() - 1 << ".\n";
                cin.clear(); // Clear the error state
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard invalid input
            }
            else if (propertyOwners[theirPropertyIndex] != toPlayer) {
                cout << "The target player does not own this property. Please select a valid property.\n";
            }
            else {
                break; // Valid input
            }
        } while (true);


        if (theirPropertyIndex < 0 || theirPropertyIndex >= properties.size() || propertyOwners[theirPropertyIndex] != toPlayer) {
            cout << "Invalid property selection or the target player does not own this property.\n";
            return;
        }

        cout << players[toPlayer].getName() << ", do you accept this trade? (y/n): "; // Use the getter for name
        char accept;
        cin >> accept;

        if (accept == 'y' || accept == 'Y') {
            // Execute the property-for-property trade
            propertyOwners[yourPropertyIndex] = toPlayer;
            propertyOwners[theirPropertyIndex] = turn;

            cout << "Trade completed successfully! You traded " << properties[yourPropertyIndex] << " for " << properties[theirPropertyIndex] << ".\n";
        }
        else {
            cout << "Trade declined.\n";
        }
    }
    else {
        // Property-for-money trade
        cout << "Enter the index of the property you want to trade (0-" << properties.size() - 1 << "): ";
        cin >> yourPropertyIndex;

        if (yourPropertyIndex < 0 || yourPropertyIndex >= properties.size() || propertyOwners[yourPropertyIndex] != turn) {
            cout << "Invalid property selection or you do not own this property.\n";
            return;
        }

        cout << "Enter the amount of money you want to offer (enter 0 if none): ";
        cin >> moneyOffer;

        // Validate that the player has enough money to offer
        if (moneyOffer > players[turn].getBalance()) { // Use the getter for balance
            cout << "You do not have enough money to offer $" << moneyOffer << ". Trade canceled.\n";
            return;
        }

        cout << "Enter the amount of money you want in return (enter 0 if none): ";
        cin >> moneyRequest;

        cout << players[toPlayer].getName() << ", do you accept this trade? (y/n): "; // Use the getter for name
        char accept;
        cin >> accept;

        if (accept == 'y' || accept == 'Y') {
            // Execute the trade
            propertyOwners[yourPropertyIndex] = toPlayer;
            players[turn].setBalance(players[turn].getBalance() - moneyOffer); // Use the setter for balance
            players[toPlayer].setBalance(players[toPlayer].getBalance() + moneyOffer); // Use the setter for balance
            players[turn].setBalance(players[turn].getBalance() + moneyRequest); // Use the setter for balance
            players[toPlayer].setBalance(players[toPlayer].getBalance() - moneyRequest); // Use the setter for balance

            cout << "Trade completed successfully!\n";
            cout << players[turn].getName() << " your updated balance is " << players[toPlayer].getBalance() << "\n";
        
		
        cout << "You traded " << properties[yourPropertyIndex] << " for $" << moneyOffer << " and received $" << moneyRequest << " in return.\n";
            // Replace the undefined "out" with "std::cout" to fix the error.
            std::cout << "You traded " << properties[yourPropertyIndex] << " for $" << moneyOffer << " and received $" << moneyRequest << " in return.\n";
		cout << players[toPlayer].getName() << " your updated balance is " << players[turn].getBalance() << "\n";
	}
        else {
            cout << "Trade declined.\n";
        }
    }
}

void sellPropertyToBoard(Player& player, int playerID, std::vector<int>& propertyOwners, std::vector<int>& propertyPrices, const std::vector<std::string>& properties) {
    cout << player.getName() << ", here are your properties available for sale:\n";

    // Display the player's owned properties
    std::vector<int> ownedProperties;
    for (int i = 0; i < propertyOwners.size(); i++) {
        if (propertyOwners[i] == playerID) { // Compare with player ID
            ownedProperties.push_back(i);
            cout << i << ": " << properties[i] << " (Value: $" << propertyPrices[i] << ", Sale Price: $" << propertyPrices[i] / 2 << ")\n";
        }
    }

    if (ownedProperties.empty()) {
        cout << "You don't own any properties to sell.\n";
        return;
    }

    int totalFundsRaised = 0;
    while (player.getBalance() < 0) { // Stop selling if the player recovers
        int propertyIndex;
        cout << "Enter the index of the property you want to sell (or -1 to stop selling): ";
        cin >> propertyIndex;

        // Validate the input
        if (propertyIndex == -1) {
            cout << "You chose to stop selling properties.\n";
            break;
        }

        if (std::find(ownedProperties.begin(), ownedProperties.end(), propertyIndex) == ownedProperties.end()) {
            cout << "Invalid property selection. Please choose a property you own.\n";
            continue;
        }

        // Process the sale
        int salePrice = propertyPrices[propertyIndex] / 2; // Sell for half the price
        propertyOwners[propertyIndex] = -1; // Reset ownership to indicate the bank owns it
        player.setBalance(player.getBalance() + salePrice); // Add the sale price to the player's balance
        totalFundsRaised += salePrice;

        cout << "You sold " << properties[propertyIndex] << " for $" << salePrice << ".\n";
        cout << "Your new balance is $" << player.getBalance() << ".\n";

        // Remove the sold property from the list of owned properties
        ownedProperties.erase(std::remove(ownedProperties.begin(), ownedProperties.end(), propertyIndex), ownedProperties.end());

        // Check if the player has no more properties to sell
        if (ownedProperties.empty()) {
            cout << "You have no more properties to sell.\n";
            break;
        }

        // Stop selling if the player recovers
        if (player.getBalance() >= 0) {
            cout << "You have recovered from bankruptcy! No need to sell more properties.\n";
            break;
        }
    }

    cout << "Total funds raised from selling properties: $" << totalFundsRaised << ".\n";
}