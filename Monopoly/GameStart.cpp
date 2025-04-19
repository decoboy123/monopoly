#include "GameStart.h"
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <map>
#include "Properties.h"

using namespace std;

void welcomeMessage() {
    std::cout << "*******************************MONOPOLY***********************************" << '\n';
    std::cout << "                 Welcome! This is our game of Monopoly!               " << '\n';
	std::cout << "     We recommend you track who owns what property with pen and paper!" << '\n';  
	std::cout << " We also recommend you keep track of houses and hotel count on properties" << '\n';
    std::cout << "     Please enter the number of players playing today! (2-4):     " << '\n';
    std::cout << "**************************************************************************" << '\n';
}

void displayProperties(
    const std::vector<Player>& players,
    const std::vector<int>& propertyOwners,
    const std::vector<std::string>& properties,
    const std::vector<std::string>& propertyColors,
    const std::vector<int>& houses,
    const std::vector<int>& hotels
) {
    // Define the order of color groups as they appear on the board
    std::vector<std::string> colorOrder = {
        "Brown", "Light Blue", "Pink", "Orange", "Red", "Yellow", "Green", "Dark Blue", "Train Stations", "Utilities"
    };

    // Group properties by color in board order
    std::map<std::string, std::vector<size_t>> colorGroups;
    for (size_t i = 0; i < properties.size(); ++i) {
        // Skip non-purchasable spaces
        if (properties[i] == "PASS GO!" || properties[i] == "COMMUNITY CHEST" || properties[i] == "CHANCE" ||
            properties[i] == "FREE PARKING" || properties[i] == "JUST VISITING" || properties[i] == "GO TO JAIL" ||
            properties[i] == "INCOME TAX" || properties[i] == "NATIONAL INSURANCE") {
            continue;
        }

        // Special handling for Train Stations and Utilities
        if (propertyColors[i] == "Train Station") {
            colorGroups["Train Stations"].push_back(i);
        }
        else if (propertyColors[i] == "Utility") {
            colorGroups["Utilities"].push_back(i);
        }
        else {
            colorGroups[propertyColors[i]].push_back(i);
        }
    }

    // Display properties grouped by color in board order
    for (const auto& color : colorOrder) {
        if (colorGroups.find(color) != colorGroups.end()) {
            std::cout << "\n" << color << " Properties:\n"; // Group header (color name)
            for (size_t index : colorGroups[color]) {
                std::cout << "  " << properties[index];

                // Show ownership
                if (propertyOwners[index] != -1) {
                    std::cout << " - OWNED BY " << players[propertyOwners[index]].name;
                }
                else {
                    std::cout << " - not owned";
                }

                // Show houses or hotels, if any
                if (houses[index] > 0) {
                    std::cout << " (" << houses[index] << " house" << (houses[index] > 1 ? "s" : "") << ")";
                }
                else if (hotels[index] > 0) {
                    std::cout << " (1 hotel)";
                }

                std::cout << "\n";
            }
        }
    }
}

int getNumberOfPlayers() {
    float numPlayers;
    std::cin >> numPlayers;
    std::cout << '\n';

    while (numPlayers <= 1 || numPlayers >= 5) {
        std::cout << "No you didn't enter an appropriate input! Try again! Enter the number of people playing between (2-4)" << '\n';
        std::cin >> numPlayers;
        std::cin.clear();
        std::cin.ignore(1);
    }

    return numPlayers;
}

std::vector<Player> getPlayerNames(int numPlayers) {
    std::vector<Player> players(numPlayers);

    for (int i = 0; i < numPlayers; i++) {
        std::cout << "Please enter first name of player #" << i + 1 << ": ";
        std::cin >> players[i].name;
    }

    for (int i = 0; i < numPlayers; i++) {
        std::cout << '\n' << "Player " << i + 1 << " is: " << players[i].name << '\n';
    }

    std::cout << '\n';
    return players;
}

void determinePlayerOrder(std::vector<Player>& players) {
    srand(time(0)); // Seed random number generator

    // Roll dice for each player to determine order
    for (auto& player : players) {
        player.initialRoll = rand() % 6 + 1;
        std::cout << player.name << " rolled a " << player.initialRoll << " to determine order.\n";
    }

    // Sort players based on their initial roll
    std::sort(players.begin(), players.end(), [](const Player& a, const Player& b) {
        return a.initialRoll > b.initialRoll;
        });

    // Check for ties and re-roll if necessary
    for (size_t i = 0; i < players.size() - 1; ++i) {
        if (players[i].initialRoll == players[i + 1].initialRoll) {
            std::cout << players[i].name << " and " << players[i + 1].name << " rolled the same number. Re-rolling...\n";
            players[i].initialRoll = rand() % 6 + 1;
            players[i + 1].initialRoll = rand() % 6 + 1;
            i = -1; // Restart the loop to re-check the order
            std::sort(players.begin(), players.end(), [](const Player& a, const Player& b) {
                return a.initialRoll > b.initialRoll;
                });
        }
    }

    std::cout << "\nOrder of play:\n";
    for (const auto& player : players) {
        std::cout << player.name << " (rolled " << player.initialRoll << ")\n";
    }
    std::cout << '\n';
}

void displayGameRules() {
    std::cout << "***************************MONOPOLY RULES*******************************" << '\n';
    std::cout << '\n' << "1. Players take turns to roll two dice and move their token clockwise around the board." << '\n';
	std::cout << '\n' << "2. If a player rolls doubles, they get to roll again. If they roll doubles twice in a row, they go to jail." << '\n';
	std::cout << '\n' << "3. Players can't buy any properties their first time round the board." << '\n';
    std::cout << '\n' << "4. If a player lands on an unowned property, they may buy it from the bank." << '\n';
    std::cout << '\n' << "5. If a player lands on a property owned by another player, they must pay rent." << '\n';
    std::cout << '\n' << "6. Players can build houses and hotels on their properties to increase rent." << '\n';
	std::cout << '\n' << "7. Players can trade properties with each other." << '\n';
	std::cout << '\n' << "8. If a player goes bankrupt they're eliminated." << '\n';
    std::cout << '\n' << "9. The game continues until only one player remains." << '\n';
    std::cout << '\n' << "************************************************************************" << '\n';
}
