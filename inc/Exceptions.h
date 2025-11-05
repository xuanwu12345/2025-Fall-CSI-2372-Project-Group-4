#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdexcept>
#include <string>

/**
 * @class OutOfRange
 * @brief Exception thrown when a board position is invalid.
 *
 * This exception is used when a position is outside the valid range
 * (A–E for rows, 1–5 for columns) or when the center position (C3) is selected.
 */
class OutOfRange : public std::invalid_argument {
public:
    /**
     * @brief Constructs an OutOfRange exception with a descriptive message.
     * @param msg The error message.
     */
    OutOfRange(const std::string& msg) : std::invalid_argument(msg) {}
};

/**
 * @class NoMoreCards
 * @brief Exception thrown when no cards are available in the CardDeck.
 *
 * This exception is typically used when constructing a Board
 * but the CardDeck is already empty.
 */
class NoMoreCards : public std::runtime_error {
public:
    /**
     * @brief Constructs a NoMoreCards exception with a descriptive message.
     * @param msg The error message.
     */
    NoMoreCards(const std::string& msg) : std::runtime_error(msg) {}
};

#endif // EXCEPTIONS_H
