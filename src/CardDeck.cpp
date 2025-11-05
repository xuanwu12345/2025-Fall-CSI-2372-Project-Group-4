#include "CardDeck.h"

/**
 * @brief Provides access to the single CardDeck instance.
 *
 * Implements the Singleton pattern using a static local variable
 * to ensure only one instance of CardDeck exists throughout the program.
 *
 * @return Reference to the unique CardDeck instance.
 */
CardDeck& CardDeck::make_CardDeck() {
    static CardDeck instance;
    return instance;
}

/**
 * @brief Private constructor that initializes all 25 unique card combinations.
 *
 * Creates one card for each combination of 5 animals × 5 backgrounds
 * and stores them in the deck. The deck is shuffled after initialization.
 */
CardDeck::CardDeck() {
    for (int a = 0; a < 5; ++a) {
        FaceAnimal animal = static_cast<FaceAnimal>(a);
        for (int b = 0; b < 5; ++b) {
            FaceBackground bg = static_cast<FaceBackground>(b);
            deck.push_back(new Card(animal, bg));
        }
    }
    shuffle();
}
