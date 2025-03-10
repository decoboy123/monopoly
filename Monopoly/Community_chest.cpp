#include "community_chest.h"

void drawCommunityChestCard() {
    const char* communityChestCards[] = {
        "Advance to Go (Collect $200)",
        "Bank error in your favor – Collect $200",
        "Doctor’s fees – Pay $50",
        "Get out of Jail free – This card may be kept until needed",
        "Go to Jail – Go directly to jail, do not pass Go, do not collect $200",
        "It is your birthday – Collect $10 from each player",
        "Life insurance matures – Collect $100",
        "Pay hospital fees of $100",
        "Pay school fees of $150",
        "Receive $25 consultancy fee",
        "You have won second prize in a beauty contest – Collect $10",
        "You inherit $100"
    };

    int numCards = sizeof(communityChestCards) / sizeof(communityChestCards[0]);
    int randomIndex = rand() % numCards;

    std::cout << "Community Chest Card: " << communityChestCards[randomIndex] << "\n";
}