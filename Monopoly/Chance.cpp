#include "Chance.h"

void drawChanceCard() {
    const char* chanceCards[] = {
        "Advance to Go (Collect $200)",
        "Bank pays you dividend of $50",
        "Go back 3 spaces",
        "Go directly to Jail – Do not pass Go, do not collect $200",
        "Pay poor tax of $15",
        "Take a trip to Reading Railroad",                                          //to be changed
        "You have been elected Chairman of the Board – Pay each player $50",    
        "Your building loan matures – Collect $150"
    };
    
    int numCards = sizeof(chanceCards) / sizeof(chanceCards[0]);
    int randomIndex = rand() % numCards;

    std::cout << "Chance Card: " << chanceCards[randomIndex] << "\n";
}