#pragma once

#include <iostream>
#include <vector>
#include <string>

/* 
    refactor the player class such that:

    class Player {

    private: 
        name;
        roles;
        position;
        balance; 
        inJail
        (anything else where you need to know something about player
    public:
        constructor (every time you want to add a new player this is called) 
        e.g. Player player1(name) { runnning all start up logic for player);
        setters (adding all necessary information into the class e.g. return number from dice_roll(player1) -> currRoll();
        gettters ()
        rollToEscape(previous rolls, dice_roll) { if double or whatever then leave } 

    };

    config(struct boardConfig)

    

   */


class Player {
private:
    std::string name;
    int initialRoll;
    int position;
    float balance;
    bool jail;
    bool jailCard;
    int lap;
    char icon;
    bool bankrupt;
    std::vector<std::string> properties;
    std::vector<int> rolls;

public:
    // Default constructor
    Player()
        : name("Unnamed"), initialRoll(0), position(0), balance(1500.0f),
        jail(false), jailCard(false), lap(0), icon(' '), bankrupt(false) {}

    // Parameterized constructor
    Player(const std::string& playerName, char playerIcon)
        : name(playerName), initialRoll(0), position(0), balance(1500.0f),
        jail(false), jailCard(false), lap(0), icon(playerIcon), bankrupt(false) {}

    // Getters
    std::string getName() const { return name; }
    char getIcon() const { return icon; }
    int getPosition() const { return position; }
    float getBalance() const { return balance; }
    bool isInJail() const { return jail; }
    bool hasJailCard() const { return jailCard; }
    int getLap() const { return lap; }
    bool isBankrupt() const { return bankrupt; }
    const std::vector<std::string>& getProperties() const { return properties; }
    const std::vector<int>& getRolls() const { return rolls; }
    int getInitialRoll() const { return initialRoll; }

    // Setters
    void setPosition(int newPosition) { position = newPosition; }
    void setBalance(float newBalance) { balance = newBalance; }
    void setInJail(bool status) { jail = status; }
    void setJailCard(bool hasCard) { jailCard = hasCard; }
    void setBankrupt(bool status) { bankrupt = status; }
    void addProperty(const std::string& property) { properties.push_back(property); }
    void setIcon(char newIcon) { icon = newIcon; }
    void setInitialRoll(int roll) { initialRoll = roll; }

    void setName(const std::string& newName) {
        if (!newName.empty()) {
            name = newName;
        }
        else {
            std::cerr << "Error: Name cannot be empty!" << std::endl;
        }
    }

    // Roll History Methods
    void addRoll(int roll) { rolls.push_back(roll); }

    // Lap Methods
    void incrementLap() { lap++; }

    // Bankruptcy Methods
    void declareBankruptcy() {
        bankrupt = true;
        balance = 0.0f;
        properties.clear();
        std::cout << name << " has declared bankruptcy and is out of the game.\n";
    }

    void recoverFromBankruptcy() {
        if (bankrupt) {
            bankrupt = false;
            std::cout << name << " has recovered from bankruptcy and is back in the game.\n";
        }
    }

    // Sell Property Method
    void sellProperty() {
        if (properties.empty()) {
            std::cout << name << " has no properties to sell.\n";
            return;
        }

        std::cout << "Properties owned by " << name << ":\n";
        for (size_t i = 0; i < properties.size(); ++i) {
            std::cout << i + 1 << ". " << properties[i] << "\n";
        }

        std::cout << "Enter the number of the property you want to sell: ";
        int choice;
        std::cin >> choice;

        if (choice < 1 || choice > properties.size()) {
            std::cout << "Invalid choice. No property sold.\n";
            return;
        }

        // Simulate selling the property for a fixed amount (e.g., $200)
        float saleAmount = 200.0f; // Adjust this value as needed
        balance += saleAmount;
        std::cout << "Sold " << properties[choice - 1] << " for $" << saleAmount << ".\n";
        properties.erase(properties.begin() + (choice - 1));
    }
};

void welcomeMessage();
int getNumberOfPlayers();
std::vector<Player> getPlayerNames(int numPlayers); 
void determinePlayerOrder(std::vector<Player>& players);
void displayProperties(const std::vector<Player>& players, const std::vector<int>& propertyOwners, const std::vector<std::string>& properties, const std::vector<std::string>& propertyColors, const std::vector<int>& houses, const std::vector<int>& hotels);
void choosePlayerIcons(std::vector<Player>& players);
