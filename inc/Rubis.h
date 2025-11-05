#ifndef RUBIS_H
#define RUBIS_H

#include <iostream>

class RubisDeck; ///< Forward declaration of RubisDeck (friend requirement)

/**
 * @class Rubis
 * @brief Represents a ruby token in the game.
 *
 * A Rubis object stores the number of rubies (1–4).
 * Only RubisDeck can create Rubis instances, ensuring controlled construction.
 */
class Rubis {
public:
    /**
     * @brief Converts the Rubis object to an integer.
     * @return The number of rubies represented by this object.
     */
    operator int() const { return count; }

    /**
     * @brief Overloaded stream operator for printing the ruby count.
     * @param os Output stream.
     * @param rubis The Rubis object to print.
     * @return Reference to the output stream.
     */
    friend std::ostream& operator<<(std::ostream& os, const Rubis& rubis);

private:
    int count; ///< The number of rubies (valid range: 1–4).

    /**
     * @brief Private constructor. Only RubisDeck can create Rubis objects.
     * @param c The number of rubies (1–4).
     */
    Rubis(int c) : count(c) {}

    friend class RubisDeck; ///< RubisDeck can access the private constructor.
};

#endif // RUBIS_H
