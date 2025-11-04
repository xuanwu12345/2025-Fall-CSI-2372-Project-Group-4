#include "RubisDeck.h"

/**
 * @brief Provides access to the single RubisDeck instance.
 *
 * Implements the Singleton pattern using a static local variable
 * to ensure only one instance of RubisDeck exists throughout the program.
 *
 * @return Reference to the unique RubisDeck instance.
 */
RubisDeck& RubisDeck::make_RubisDeck() {
    static RubisDeck instance;
    return instance;
}

/**
 * @brief Private constructor that initializes the ruby tokens.
 *
 * Initializes the deck with a fixed set of 7 ruby tokens:
 * - 3 tokens of value 1
 * - 2 tokens of value 2
 * - 1 token of value 3
 * - 1 token of value 4
 *
 * After initialization, the deck is shuffled.
 */
RubisDeck::RubisDeck() {
    for (int i = 0; i < 3; ++i) deck.push_back(new Rubis(1));
    for (int i = 0; i < 2; ++i) deck.push_back(new Rubis(2));
    deck.push_back(new Rubis(3));
    deck.push_back(new Rubis(4));
    shuffle();
}
