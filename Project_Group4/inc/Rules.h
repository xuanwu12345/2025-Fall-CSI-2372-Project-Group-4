#ifndef RULES_H
#define RULES_H

#include "Game.h"
#include "Player.h"

/**
 * @class Rules
 * @brief Provides static utility functions to evaluate and enforce game rules.
 *
 * The Rules class defines the logic for validating moves, determining
 * round/game termination, and selecting the next active player.
 * All methods are static and operate on the current Game state.
 */
class Rules {
public:
    /**
     * @brief Checks whether the current card selection is valid.
     *
     * A selection is valid if it matches the previously flipped card
     * according to the game rules.
     *
     * @param game Reference to the current Game object.
     * @return True if the selection is valid, false otherwise.
     */
    static bool isValid(const Game& game);

    /**
     * @brief Determines whether the game is over.
     *
     * The game ends when the round number reaches or exceeds 7.
     *
     * @param game Reference to the current Game object.
     * @return True if the game is over, false otherwise.
     */
    static bool gameOver(const Game& game);

    /**
     * @brief Determines whether the current round is over.
     *
     * A round ends when only one active player remains.
     *
     * @param game Reference to the current Game object.
     * @return True if the round is over, false otherwise.
     */
    static bool roundOver(const Game& game);

    /**
     * @brief Retrieves the next active player in turn order.
     *
     * Iterates through the player list in order and returns the next
     * active player after the given current player.
     *
     * @param game Reference to the current Game object.
     * @param currentPlayer Reference to the current Player.
     * @return Reference to the next active Player.
     */
    static Player& getNextPlayer(const Game& game, const Player& currentPlayer);

private:
    /**
     * @brief Helper function to get the index of a player in the player list.
     * @param game Reference to the current Game object.
     * @param player Reference to the Player whose index is requested.
     * @return The index of the player in the player list.
     */
    static int getPlayerIndex(const Game& game, const Player& player);
};

#endif // RULES_H
