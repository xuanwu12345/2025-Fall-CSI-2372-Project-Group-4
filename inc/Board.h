/**
 * @file Board.h
 * @brief Defines the Board class for Memoarrr! game as specified in Project_CSI2372A_F2025.pdf
 * @details Manages the 5x5 game board (center empty) and card visibility
 */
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
 * @brief Represents the 5x5 game board (center C3 empty) with methods to manage cards
 * @note Requirements from Project_CSI2372A_F2025.pdf § Board Class (2 MARKS):
 * - Methods: isFaceUp(), turnFaceUp(), turnFaceDown(), getCard(), setCard(), allFacesDown()
 * - Printable via ostream operator (supports basic/expert display modes)
 * - Exceptions: OutOfRange (invalid position), NoMoreCards (insufficient cards)
 * - Center position (C3) is empty
 */
class Board {
public:
    /**
     * @brief Constructor: creates board from CardDeck (uses 24 cards, skips center C3)
     * @param cardDeck Reference to the CardDeck singleton (source of cards)
     * @throw NoMoreCards If CardDeck has fewer than 24 cards
     */
    Board(CardDeck& cardDeck);

    /**
     * @brief Destructor: cleans up dynamic memory for cards
     */
    ~Board() {
        for (auto& pair : cardPositions) {
            delete pair.second.first; // Delete Card instances
        }
    }

    /**
     * @brief Checks if the card at a position is face-up
     * @param l Row identifier (Letter: A-E)
     * @param n Column identifier (Number: 1-5)
     * @return bool True if card is face-up, false otherwise
     * @throw OutOfRange If position is invalid (out of bounds or center C3)
     */
    bool isFaceUp(const Letter& l, const Number& n) const;

    /**
     * @brief Flips a card to face-up (returns false if already face-up)
     * @param l Row identifier (Letter: A-E)
     * @param n Column identifier (Number: 1-5)
     * @return bool True if card was flipped, false if already face-up
     * @throw OutOfRange If position is invalid (out of bounds or center C3)
     */
    bool turnFaceUp(const Letter& l, const Number& n);

    /**
     * @brief Flips a card to face-down (returns false if already face-down)
     * @param l Row identifier (Letter: A-E)
     * @param n Column identifier (Number: 1-5)
     * @return bool True if card was flipped, false if already face-down
     * @throw OutOfRange If position is invalid (out of bounds or center C3)
     */
    bool turnFaceDown(const Letter& l, const Number& n);

    /**
     * @brief Gets the card at a specific position
     * @param l Row identifier (Letter: A-E)
     * @param n Column identifier (Number: 1-5)
     * @return Card* Pointer to the card (nullptr if no card exists)
     * @throw OutOfRange If position is invalid (out of bounds or center C3)
     */
    Card* getCard(const Letter& l, const Number& n);

    /**
     * @brief Sets a card at a specific position (overwrites existing card)
     * @param l Row identifier (Letter: A-E)
     * @param n Column identifier (Number: 1-5)
     * @param card Pointer to the new Card instance (ownership transferred to Board)
     * @throw OutOfRange If position is invalid (out of bounds or center C3)
     */
    void setCard(const Letter& l, const Number& n, Card* card);

    /**
     * @brief Flips all cards on the board to face-down (prepares for new round)
     * @note Specified in Project_CSI2372A_F2025.pdf § Base Game Rules (round reset)
     */
    void allFacesDown();

    /**
     * @brief Sets the display mode (basic = 19x19 board, expert = only face-up cards)
     * @param expert If true, use expert display; if false, use basic display
     * @note Specified in Project_CSI2372A_F2025.pdf § Expert Display Mode
     */
    void setExpertDisplay(bool expert) { expertDisplay = expert; }

    /**
     * @brief Overloaded ostream operator to print the board (basic/expert mode)
     * @param os The output stream
     * @param board The Board instance to print
     * @return std::ostream& Reference to the output stream
     */
    friend std::ostream& operator<<(std::ostream& os, const Board& board);

private:
    /**
     * @brief Map to store position-card pairs: key = (Letter, Number), value = (Card*, isFaceUp)
     */
    std::map<std::pair<Letter, Number>, std::pair<Card*, bool>> cardPositions;
    bool expertDisplay = false; ///< Display mode flag (false = basic, true = expert)

    /**
     * @brief Checks if a position is the center (C3, which is empty)
     * @param l Row identifier (Letter: A-E)
     * @param n Column identifier (Number: 1-5)
     * @return bool True if position is C3, false otherwise
     */
    bool isCenterPosition(const Letter& l, const Number& n) const {
        return l == Letter::C && n == Number::Three;
    }

    /**
     * @brief Validates a board position (throws OutOfRange if invalid)
     * @param l Row identifier (Letter: A-E)
     * @param n Column identifier (Number: 1-5)
     * @throw OutOfRange If position is out of bounds (A-E/1-5) or center C3
     */
    void validatePosition(const Letter& l, const Number& n) const {
        // Check if Letter is within A-E (enum values 0-4)
        int lVal = static_cast<int>(l);
        if (lVal < 0 || lVal > 4) {
            throw OutOfRange("Invalid letter (must be A-E)");
        }
        // Check if Number is within 1-5 (enum values 0-4)
        int nVal = static_cast<int>(n);
        if (nVal < 0 || nVal > 4) {
            throw OutOfRange("Invalid number (must be 1-5)");
        }
        // Check if position is center C3 (empty)
        if (isCenterPosition(l, n)) {
            throw OutOfRange("Center position (C3) has no card");
        }
    }

    /**
     * @brief Prints the board in expert mode (only face-up cards + positions)
     * @param os The output stream to write to
     * @note Specified in Project_CSI2372A_F2025.pdf § Expert Display Mode Example
     */
    void printExpertDisplay(std::ostream& os) const;

    /**
     * @brief Prints the board in basic mode (19x19 grid with all positions)
     * @param os The output stream to write to
     * @note Specified in Project_CSI2372A_F2025.pdf § Base Game Display (19x19 board)
     */
    void printBasicDisplay(std::ostream& os) const;
};

#endif // BOARD_H