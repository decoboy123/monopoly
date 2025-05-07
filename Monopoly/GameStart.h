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
    int initialRoll; // Stores the initial roll to determine order
    int position; // Current position on the board
    float balance; // Retrieve from here when displaying balances
    bool jail; // Indicates if the player is in jail
    bool jailCard; // Indicates if the player has a "Get Out of Jail Free" card
    int lap; // Number of laps completed
    char icon; // Icon representing the player on the board
    bool bankrupt;
    std::vector<std::string> properties; // Properties owned by the player
    std::vector<int> rolls; // Stores dice roll history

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
        if (!newName.empty()) { // Ensure the name is not empty
            name = newName;
        }
        else {
            std::cerr << "Error: Name cannot be empty!" << std::endl;
        }
    }

    // Roll History Methods
    void addRoll(int roll) {
        rolls.push_back(roll); // Add the roll to the history
    }

    // Lap Methods
    void incrementLap() { lap++; } // Increment lap
};

void welcomeMessage();
int getNumberOfPlayers();
std::vector<Player> getPlayerNames(int numPlayers); 
void determinePlayerOrder(std::vector<Player>& players);
void displayProperties(const std::vector<Player>& players, const std::vector<int>& propertyOwners, const std::vector<std::string>& properties, const std::vector<std::string>& propertyColors, const std::vector<int>& houses, const std::vector<int>& hotels);

