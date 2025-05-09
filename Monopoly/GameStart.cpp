#include "GameStart.h"
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <map>
#include "Properties.h"
#include "movePlayer.h"
#include "playerTurn.h"


using namespace std;

void choosePlayerIcons(vector<Player>& players) {
    char icon;
    for (int i = 0; i < players.size(); i++) {
        cout << players[i].getName() << ", please choose an icon for your player:" << endl;
        cout << "Enter a single character (e.g., X, O, #, @): ";
        cin >> icon;

        // Store the icon in the player's icon field
        players[i].setIcon(icon); // Use setter for icon

        cout << players[i].getName() << "'s icon is now: " << players[i].getIcon() << endl << endl;
    }
}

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
                    std::cout << " - OWNED BY " << players[propertyOwners[index]].getName();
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
    int numPlayers;

    while (true) {
        std::cin >> numPlayers;

        // Check if input is valid and within range
        if (std::cin.fail() || numPlayers < 2 || numPlayers > 4) {
            std::cout << "No you didn't enter an appropriate input! Try again! Enter the number of people playing between (2-4)" << '\n';

            // Clear the error state and discard invalid input
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        else {
            break; // Valid input, exit the loop
        }
    }

    return numPlayers;
}

std::vector<Player> getPlayerNames(int numPlayers) {
    std::vector<Player> players(numPlayers);

    for (int i = 0; i < numPlayers; i++) {
        std::string name;
        std::cout << "Please enter first name of player #" << i + 1 << ": ";
        std::cin >> name;
        players[i].setName(name);
    }

    for (int i = 0; i < numPlayers; i++) {
        std::cout << '\n' << "Player " << i + 1 << " is: " << players[i].getName() << '\n';
    }

    std::cout << '\n';
    return players;
}

void determinePlayerOrder(std::vector<Player>& players) {
    srand(static_cast<unsigned int>(time(0))); // Seed random number generator

    // Roll dice for each player to determine order
    for (auto& player : players) {
        int roll = rand() % 6 + 1;
        player.setInitialRoll(roll);
        std::cout << player.getName() << " rolled a " << player.getInitialRoll() << " to determine order.\n";
    }

    // Sort players based on their initial roll
    std::sort(players.begin(), players.end(), [](const Player& a, const Player& b) {
        return a.getInitialRoll() > b.getInitialRoll();
        });

    // Check for ties and re-roll if necessary
    for (size_t i = 0; i < players.size() - 1; ++i) {
        if (players[i].getInitialRoll() == players[i + 1].getInitialRoll()) {
            std::cout << players[i].getName() << " and " << players[i + 1].getName() << " rolled the same number. Re-rolling...\n";
            players[i].setInitialRoll(rand() % 6 + 1);
            players[i + 1].setInitialRoll(rand() % 6 + 1);
            i = -1; // Restart the loop to re-check the order
            std::sort(players.begin(), players.end(), [](const Player& a, const Player& b) {
                return a.getInitialRoll() > b.getInitialRoll();
                });
        }
    }

    std::cout << "\nOrder of play:\n";
    for (const auto& player : players) {
        std::cout << player.getName() << " (rolled " << player.getInitialRoll() << ")\n";
    }
    std::cout << '\n';
}
