#ifndef GAMESTART_H
#define GAMESTART_H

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
public: 
    std::string name;
    std::vector<int> rolls; // Stores dice roll history
    int initialRoll; // Stores the initial roll to determine order
	int position; // Current position on the board
    float balance = 1500; //retrieve from here when dispaying balances. 
	bool jail; // Indicates if the player is in jail
	bool jailCard; // Indicates if the player has a "Get Out of Jail Free" card
	int lap; // Number of laps completed
	char icon; // Icon representing the player on the board
    bool bankrupt;
	std::vector<std::string> properties; // Properties owned by the player


};

void welcomeMessage();
int getNumberOfPlayers();
std::vector<Player> getPlayerNames(int numPlayers); 
void determinePlayerOrder(std::vector<Player>& players);
void displayGameRules();
void displayProperties(const std::vector<Player>& players, const std::vector<int>& propertyOwners, const std::vector<std::string>& properties, const std::vector<std::string>& propertyColors, const std::vector<int>& houses, const std::vector<int>& hotels);
#endif // GAMESTART_H
