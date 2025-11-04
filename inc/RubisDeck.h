#ifndef RUBISDECK_H
#define RUBISDECK_H

#include "DeckFactory.h"
#include "Rubis.h"

/**
 * @class RubisDeck
 * @brief Singleton class representing a deck of ruby tokens.
 *
 * The RubisDeck manages a predefined set of ruby tokens with values:
 * - 3 tokens of value 1
 * - 2 tokens of value 2
 * - 1 token of value 3
 * - 1 token of value 4
 *
 * It follows the Singleton design pattern to ensure only one instance exists.
 */
class RubisDeck : public DeckFactory<Rubis> {
public:
    /**
     * @brief Provides access to the single RubisDeck instance.
     * @return Reference to the unique RubisDeck instance.
     */
    static RubisDeck& make_RubisDeck();

    /// Deleted copy constructor to enforce Singleton pattern.
    RubisDeck(const RubisDeck&) = delete;

    /// Deleted assignment operator to enforce Singleton pattern.
    RubisDeck& operator=(const RubisDeck&) = delete;

private:
    /**
     * @brief Private constructor that initializes the ruby tokens.
     *
     * Initializes the deck with:
     * - 3 tokens of value 1
     * - 2 tokens of value 2
     * - 1 token of value 3
     * - 1 token of value 4
     */
    RubisDeck();
};

#endif // RUBISDECK_H
