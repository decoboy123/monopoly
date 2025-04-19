#include "GameStart.h"
#include <algorithm>
#include <cstdlib>
#include <ctime>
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

void displayProperties(const std::vector<Player>& players, const std::vector<int>& propertyOwners, const std::vector<std::string>& properties) {
    cout << "Properties and their owners:\n";
    for (size_t i = 0; i < properties.size(); ++i) {
        // Skip non-purchasable spaces
        if (properties[i] == "PASS GO!" || properties[i] == "COMMUNITY CHEST" || properties[i] == "CHANCE" ||
            properties[i] == "FREE PARKING" || properties[i] == "JUST VISITING" || properties[i] == "GO TO JAIL" ||
            properties[i] == "INCOME TAX" || properties[i] == "NATIONAL INSURANCE") {
            continue;
        }

        if (propertyOwners[i] != -1) {
            cout << properties[i] << " is owned by " << players[propertyOwners[i]].name << "\n";
        }
        else {
            cout << properties[i] << " is not owned by anyone\n";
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
    std::cout << "1. Players take turns to roll two dice and move their token clockwise around the board." << '\n';
    std::cout << "2. If a player lands on an unowned property, they may buy it from the bank." << '\n';
    std::cout << "3. If a player lands on a property owned by another player, they must pay rent." << '\n';
    std::cout << "4. Players can build houses and hotels on their properties to increase rent." << '\n';
	std::cout << "5. If a player goes bankrupt they're eliminated." << '\n';
    std::cout << "6. The game continues until only one player remains." << '\n';
    std::cout << "************************************************************************" << '\n';
}
