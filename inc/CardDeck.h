#ifndef CARDDECK_H
#define CARDDECK_H

#include "DeckFactory.h"
#include "Card.h"
#include "Enums.h"

/**
 * @class CardDeck
 * @brief Singleton class representing a deck of 25 unique cards (5 animals × 5 backgrounds).
 *
 * The CardDeck is responsible for creating and managing all possible card combinations.
 * It follows the Singleton design pattern to ensure only one instance exists.
 */
class CardDeck : public DeckFactory<Card> {
public:
    /**
     * @brief Provides access to the single CardDeck instance.
     * @return Reference to the unique CardDeck instance.
     */
    static CardDeck& make_CardDeck();

    /// Deleted copy constructor to enforce Singleton pattern.
    CardDeck(const CardDeck&) = delete;

    /// Deleted assignment operator to enforce Singleton pattern.
    CardDeck& operator=(const CardDeck&) = delete;

private:
    /**
     * @brief Private constructor that initializes the 25 unique cards
     * (all combinations of 5 animals × 5 backgrounds).
     */
    CardDeck();
};

#endif // CARDDECK_H
