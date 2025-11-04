#ifndef CARD_H
#define CARD_H

#include <string>
#include "Enums.h"

/**
 * @class Card
 * @brief Represents a single card with an animal type and background color.
 *
 * A Card is defined by its face (animal and background) and its face-up state.
 * Only CardDeck can create Card instances, and Board can control their face-up state.
 */
class Card {
public:
    /**
     * @brief Gets the number of rows used to display the card.
     * @return Always returns 3.
     */
    int getNRows() const { return 3; }

    /**
     * @brief Retrieves the string representation of the card for a given row.
     * @param row The row index (0–2).
     * @return A string representing the specified row of the card.
     */
    std::string operator()(int row) const;

    /**
     * @brief Converts the card to its animal type.
     * @return The FaceAnimal value of the card.
     */
    operator FaceAnimal() const { return animal; }

    /**
     * @brief Converts the card to its background type.
     * @return The FaceBackground value of the card.
     */
    operator FaceBackground() const { return background; }

    /**
     * @brief Utility function to get the uppercase initial of an animal type.
     * @param animal The FaceAnimal value.
     * @return The uppercase character representing the animal.
     */
    static char getAnimalChar(FaceAnimal animal);

    /**
     * @brief Utility function to get the lowercase initial of a background type.
     * @param bg The FaceBackground value.
     * @return The lowercase character representing the background.
     */
    static char getBackgroundChar(FaceBackground bg);

private:
    FaceAnimal animal;        ///< The animal type of the card.
    FaceBackground background;///< The background color of the card.
    bool isFaceUp = false;    ///< Indicates whether the card is face up (controlled by Board).

    /**
     * @brief Private constructor. Only CardDeck can create Card instances.
     * @param a The animal type.
     * @param b The background type.
     */
    Card(FaceAnimal a, FaceBackground b) : animal(a), background(b) {}

    friend class CardDeck; ///< CardDeck can access the private constructor.
    friend class Board;    ///< Board can modify the face-up state.
};

#endif // CARD_H
