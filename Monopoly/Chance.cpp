#include "Chance.h"
#include "GameStart.h"

using namespace std;

void drawChanceCard() {

    int event = rand() % 8; //chooses random event from 1-12, can change the 12 if more or less switches made
    switch (event) {
    case 0:
        cout << "Chance card : Advance to Go (Collect $200)" << '\n';
        //code to express change
        break;
    case 1:
        cout << "Chance card : Bank pays you dividend of $50" << '\n';
        //code to express change
        break;
    case 2:
        cout << "Chance card : Go back 3 spaces" << '\n';
        //code to express change
        break;
    case 3:
        cout << "Chance card : Go directly to Jail! Do not pass Go, do not collect $200" << '\n';
        //code to express change
        break;
    case 4:
        cout << "Chance card : Pay poor tax of $15" << '\n';
        //code to express change
        break;
    case 5:
        cout << "Chance card : Take a trip to Marlebone Station" << '\n';  
        //code to express change
        break;
    case 6:
        cout << "Chance card : You have been elected Chairman of the Board! Pay each player $50" << '\n';
        //code to express change
        break;
    case 7:
        cout << "Chance card : Your building loan matures! Collect $150" << '\n';
        //code to express change
        break;
    }
} 