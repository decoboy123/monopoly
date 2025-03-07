

#include <iostream>
#include <string>
#include <cmath>
using namespace std;

struct Player {
    string name;
    vector<int> rolls; // Stores dice roll history
};

// Function to roll two dice
pair<int, int> rollDice() {
    return make_pair(rand() % 6 + 1, rand() % 6 + 1);
}

int main()
{
	//Initialising players and *pPlayers
	int numPlayers; 
	 
	//Basic Hello Screen and User interface for player number
	cout << "***************************MONOPOLY*******************************" << '\n';
	cout << "             Welcome! This is our game of Monopoly!               " << '\n';
	cout << "        Please enter the number of players playing today! (2-4):  " << '\n';
	cout << "******************************************************************" << '\n';
	//User input stored in int players
	std::cin >> numPlayers;

    std::cout << '\n';

	//Incase player enters number not between 2-4
	while (numPlayers <= 1 || numPlayers >= 5) {
		cout << "No! You idiot! Try again! Enter the number of people playing between (2-4)" << '\n';
        cin >> numPlayers;
	}
    vector<Player> players(numPlayers);
	//For loop to gather player names
	for (int i = 0; i < numPlayers; i++) {
		cout << "Please enter first name of player #" << i + 1 << ": ";
        cin >> players[i].name;
            }

	 //Outout player chosen names and number
	for (int i = 0; i < numPlayers; i++) 
		std::cout << '\n' << "Player " << i + 1 << " is: " << players[i].name << '\n';

		
	
	//Initialise balance for each player
	double balance = 1500;

	char playerSymbol;

    //Inform users of their starting balances
	std::cout << '\n' << "You each have: $" << balance << " units in monopoly money to begin!" << '\n';

    cout << ("\n");
    cout << ("\n                    STRAND                 FLEET    TRAFALGUR  LIVERP ST.  LEICESTER  COVENTRY    WATER    PICCADILLY                         ");
    cout << ("\n                                            ST.   SQUARE        STATION     SQUARE      ST.       WORKS                                       ");
    cout << ("\n        ________________________________________________________________________________________________________________________              ");
    cout << ("\n       |          |          |          |          |          |          |          |          |          |          |          |             ");
    cout << ("\n       |   FREE   |          |  CHANCE  |          |          |          |          |          |          |          |  GO TO   |             ");
    cout << ("\n       |  PARKING |          |    ?     |          |          |          |          |          |          |          |   JAIL   |             ");
    cout << ("\n       |          |          |          |          |          |          |          |          |          |          |          |             ");
    cout << ("\n       |__________|__________|__________|__________|__________|__________|__________|__________|__________|__________|__________|             ");
    cout << ("\n       |          |                                                                                                  |          |             ");
    cout << ("\n VINE  |          |                                                                                                  |          | REGENT      ");
    cout << ("\n ST.   |          |                                                                                                  |          |   ST.       ");
    cout << ("\n       |          |                                                                                                  |          |             ");
    cout << ("\n       |__________|                                                                                                  |__________|             ");
    cout << ("\n       |          |                                                                                                  |          |             ");
    cout << ("\n MARL  |          |                                                                                                  |          | OXFORD      ");
    cout << ("\n ST.   |          |                                                                                                  |          |   ST.       ");
    cout << ("\n       |          |                                                                                                  |          |             ");
    cout << ("\n       |__________|                                                                                                  |__________|             ");
    cout << ("\n       |          |                                                                                                  |          |             ");
    cout << ("\n       |COMMUNITY |                                                                                                  |COMMUNITY |             ");
    cout << ("\n       |  CHEST   |                                                                                                  |  CHEST   |             ");
    cout << ("\n       |          |                                                                                                  |          |             ");
    cout << ("\n       |__________|                                                                                                  |__________|             ");
    cout << ("\n       |          |                                                                                                  |          |             ");
    cout << ("\n BOW   |          |                                                                                                  |          | BOND        ");
    cout << ("\n ST.   |          |                                                                                                  |          |  ST.        ");
    cout << ("\n       |          |                                                                                                  |          |             ");
    cout << ("\n       |__________|                                                                                                  |__________|             ");
    cout << ("\n       |          |                                                                                                  |          |             ");
    cout << ("\n FENCH |          |                                                                                                  |          | KINGS CROSS ");
    cout << ("\n ST.   |          |                                                                                                  |          |   STATION   ");
    cout << ("\n STATI |          |                                                                                                  |          |             ");
    cout << ("\n       |__________|                                                                                                  |__________|             ");
    cout << ("\n       |          |                                                                                                  |          |             ");
    cout << ("\n NORTH |          |                                                                                                  |  CHANCE  |             ");
    cout << ("\n LAND  |          |                                                                                                  |     ?    |             ");
    cout << ("\n AVE   |          |                                                                                                  |          |             ");
    cout << ("\n       |__________|                                                                                                  |__________|             ");
    cout << ("\n       |          |                                                                                                  |          |             ");
    cout << ("\n       |          |                                                                                                  |          | PARK        ");
    cout << ("\n WHITE |          |                                                                                                  |          | LANE        ");
    cout << ("\n CHAP  |          |                                                                                                  |          |             ");
    cout << ("\n       |__________|                                                                                                  |__________|             ");
    cout << ("\n       |          |                                                                                                  |          |             ");
    cout << ("\n ELECT |          |                                                                                                  |          | NATIONAL    ");
    cout << ("\n COMP  |          |                                                                                                  |          | INSURANCE   ");
    cout << ("\n       |          |                                                                                                  |          |             ");
    cout << ("\n       |__________|                                                                                                  |__________|             ");
    cout << ("\n       |          |                                                                                                  |          |             ");
    cout << ("\n PALL  |          |                                                                                                  |          |             ");
    cout << ("\n MALL  |          |                                                                                                  |          | MAYFAIR     ");
    cout << ("\n       |          |                                                                                                  |          |             ");
    cout << ("\n       |__________|__________________________________________________________________________________________________|__________|             ");
    cout << ("\n       |          |          |          |          |          |          |          |          |          |          | COLLECT  |             ");
    cout << ("\n       |   JUST   |          |          |  CHANCE  |          |          |  INCOME  |          |COMMUNITY |          |  $2000   |             ");
    cout << ("\n       | VISITING |          |          |    ?     |          |          |   TAX    |          |  CHEST   |          |  AS YOU  |             ");
    cout << ("\n       |          |          |          |          |          |          |          |          |          |          | PASS GO  |             ");
    cout << ("\n       |__________|__________|__________|__________|__________|__________|__________|__________|__________|__________|__________|             ");
    cout << ("\n                    PENTONVI   EUSTON               THE ANGEL  MARLEBONE               OLD KENT             WHITECHAP                        ");
    cout << ("\n                     ROAD       ROAD                ISLINGTON   STATION                  ROAD                  ROAD                           ");
	cout << ("\n                                                                                                                                            ");
	cout << ("\n                                                                                                                                            ");


    int turn = 0;
    string command;

    while (true) {
        cout << players[turn].name << "'s turn. Type 'roll' to roll the dice or 'exit' to quit: \n";
        cin >> command;

        if (command == "roll") {
            // Properly store the dice roll values
            pair<int, int> diceRoll = rollDice();
            int die1 = diceRoll.first;
            int die2 = diceRoll.second;
            int total = die1 + die2;

            players[turn].rolls.push_back(total);
            cout << "\n"<< players[turn].name << " rolled: " << die1 << " + " << die2 << " = " << total << endl;

            // Switch to next player
            turn = (turn + 1) % numPlayers;
        }
        else if (command == "exit") {
            cout << "Game Over! Here are the roll histories:\n";
            for (const auto& player : players) {
                cout << player.name << "'s rolls: ";
                for (int roll : player.rolls) {
                    cout << roll << " ";
                }
                cout << endl;
            }
            break;
        }
        else {
            cout << "Invalid command. Type 'roll' to roll the dice or 'exit' to quit.\n";
        }
    }

    return 0;

}

