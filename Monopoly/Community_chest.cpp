#include "community_chest.h"
#include "monopoly.h"

using namespace std;

void drawCommunityChestCard() {
    
    int event = rand() % 12; //chooses random event from 1-12, can change the 12 if more or less switches made
    switch (event) {
    case 0:
        cout << "Community card : Advance to Go (Collect $200)" << '\n';
        //code to express change
        break;
    case 1:
        cout << "Community card : Bank error in your favor – Collect $200" << '\n';
        //code to express change
        break;
    case 2:
        cout << "Community card : Doctor's fees! Pay $50" << '\n';
        //code to express change
        break;
    case 3:
        cout << "Community card : Get out of Jail Free! This card may be kept until needed" << '\n';
        //code to express change
        break;
    case 4:
        cout << "Community card : Go to Jail! Go directly to jail, do not pass Go, do not collect $200" << '\n';
        //code to express change
        break;
    case 5:
        cout << "Community card : It is your birthday! Collect $10 from each player" << '\n';
        //code to express change
        break;
    case 6:
        cout << "Community card : Life insurance matures! Collect $100" << '\n';
        //code to express change
        break;
    case 7:
        cout << "Community card : Pay hospital fees of $100" << '\n';
        //code to express change
        break;
    case 8:
        cout << "Community card : Pay school fees of $150" << '\n';
        //code to express change
        break;
    case 9:
        cout << "Community card : Receive $25 consultancy fee" << '\n';
        //code to express change
        break;
    case 10:
        cout << "Community card : You have won second prize in a beauty contest! Collect $10" << '\n';
        //code to express change
        break;
    case 11:
        cout << "Community card : You inherit $100" << '\n';
        //code to express change
        break;

    }
}







