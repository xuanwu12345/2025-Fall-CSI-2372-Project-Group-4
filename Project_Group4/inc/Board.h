#ifndef BOARD_H
#define BOARD_H

#include <map>
#include <string>
#include <iostream>
#include "Enums.h"
#include "Exceptions.h"
#include "Card.h"
#include "CardDeck.h"

/**
 * @class Board
 * @brief Represents the game board that holds cards in a 5x5 grid (excluding the center C3).
 *
 * The Board manages card placement, flipping states (face up/down),
 * and provides different display modes (basic and expert).
 */
class Board {
public:
    /**
     * @brief Constructs a Board by drawing 24 cards from the given CardDeck (skipping the center C3).
     * @param cardDeck Reference to the CardDeck used to initialize the board.
     */
    Board(CardDeck& cardDeck);

    /**
     * @brief Destructor. Releases any unused Card objects.
     */
    ~Board() {
        for (auto& pair : cardPositions) {
            delete pair.second.first;
        }
    }

    /**
     * @brief Checks if the card at the given position is face up.
     * @param l The letter coordinate (A-E).
     * @param n The number coordinate (1-5).
     * @return True if the card is face up, false otherwise.
     */
    bool isFaceUp(const Letter& l, const Number& n) const;

    /**
     * @brief Turns the card at the given position face up.
     * @param l The letter coordinate (A-E).
     * @param n The number coordinate (1-5).
     * @return True if the card was successfully turned face up, false if it was already face up.
     */
    bool turnFaceUp(const Letter& l, const Number& n);

    /**
     * @brief Turns the card at the given position face down.
     * @param l The letter coordinate (A-E).
     * @param n The number coordinate (1-5).
     * @return True if the card was successfully turned face down, false if it was already face down.
     */
    bool turnFaceDown(const Letter& l, const Number& n);

    /**
     * @brief Retrieves the card at the given position.
     * @param l The letter coordinate (A-E).
     * @param n The number coordinate (1-5).
     * @return Pointer to the Card at the position, or nullptr if no card exists.
     */
    Card* getCard(const Letter& l, const Number& n);

    /**
     * @brief Sets a card at the given position, replacing any existing card.
     * @param l The letter coordinate (A-E).
     * @param n The number coordinate (1-5).
     * @param card Pointer to the Card to be placed.
     */
    void setCard(const Letter& l, const Number& n, Card* card);

    /**
     * @brief Turns all cards on the board face down.
     */
    void allFacesDown();

    /**
     * @brief Sets the display mode of the board.
     * @param expert True for expert display mode, false for basic display mode.
     */
    void setExpertDisplay(bool expert) { expertDisplay = expert; }

    /**
     * @brief Overloaded stream operator for printing the board.
     * @param os Output stream.
     * @param board The Board object to print.
     * @return Reference to the output stream.
     */
    friend std::ostream& operator<<(std::ostream& os, const Board& board);

private:
    /**
     * @brief Stores the mapping between positions and cards.
     * 
     * Key: (Letter, Number)  
     * Value: (Card pointer, isFaceUp flag)
     */
    std::map<std::pair<Letter, Number>, std::pair<Card*, bool>> cardPositions;

    /**
     * @brief Display mode flag.
     * True = expert display, False = basic display.
     */
    bool expertDisplay = false;

    /**
     * @brief Checks if the given position is the center (C3), which has no card.
     * @param l The letter coordinate.
     * @param n The number coordinate.
     * @return True if the position is C3, false otherwise.
     */
    bool isCenterPosition(const Letter& l, const Number& n) const {
        return l == Letter::C && n == Number::Three;
    }

    /**
     * @brief Validates whether the given position is within range (A-E, 1-5) and not the center.
     * @param l The letter coordinate.
     * @param n The number coordinate.
     * @throws OutOfRange if the position is invalid or is the center (C3).
     */
    void validatePosition(const Letter& l, const Number& n) const;

    /**
     * @brief Prints the board in expert display mode.
     * Shows face-up cards with their positions.
     * @param os Output stream.
     */
    void printExpertDisplay(std::ostream& os) const;

    /**
     * @brief Prints the board in basic display mode.
     * Displays a 19x19 grid representation.
     * @param os Output stream.
     */
    void printBasicDisplay(std::ostream& os) const;
};

#endif // BOARD_H
