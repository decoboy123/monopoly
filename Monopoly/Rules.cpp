#include <iostream>
#include "Rules.h"


void displayGameRules() {
    std::cout << "***************************MONOPOLY RULES*******************************" << '\n';
    std::cout << '\n' << "1. Players take turns to roll two dice and move their token clockwise around the board." << '\n';
    std::cout << '\n' << "2. If a player rolls doubles, they get to roll again. If they roll doubles twice in a row, they go to jail." << '\n';
    std::cout << '\n' << "3. Players can't buy any properties their first time round the board." << '\n';
    std::cout << '\n' << "4. If a player lands on an unowned property, they may buy it from the bank." << '\n';
    std::cout << '\n' << "5. If a player lands on a property owned by another player, they must pay rent." << '\n';
    std::cout << '\n' << "6. Players can build houses and hotels on their properties to increase rent." << '\n';
    std::cout << '\n' << "7. Players can upgrade properties with houses and hotels ONLY if they have all properties of the same colour." << '\n';
    std::cout << '\n' << "8. Players can trade properties with each other." << '\n';
    std::cout << '\n' << "9. If a player goes bankrupt (balance goes less than 0) they're eliminated." << '\n';
    std::cout << '\n' << "10. The game continues until only one player remains." << '\n';
    std::cout << '\n' << "************************************************************************" << '\n';
}

void initialMessage() {
    std::cout << "****************************************INITIAL MESSAGE**********************************" << '\n';
    std::cout << '\n' << "You each have: $1500 units in monopoly money to begin!" << '\n';

    std::cout << '\n' << "You can type 'exit' or 'e' at any time to end the game." << '\n';

    std::cout << '\n' << "You can type 'roll' or 'r' at any time to roll the dice." << '\n';

    std::cout << '\n' << "You can type 'properties' or 'p' at any time to see the properties and ownership." << '\n';

    std::cout << '\n' << "You can type 'build' or 'b' at any time to build houses or hotels." << '\n';

    std::cout << '\n' << "You can type 'trade' or 't' at any time to trade properties." << '\n';

    std::cout << '\n' << "You can type 'pot' at any time to see the Free Parking pot." << '\n';

    std::cout << '\n' << "***********************************************************************************" << '\n';
}