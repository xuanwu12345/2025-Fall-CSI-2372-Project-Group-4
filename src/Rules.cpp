#include "Rules.h"

/**
 * @brief Checks whether the current card selection is valid.
 *
 * A selection is valid if:
 * - It is the first card flipped in the round (no previous card).
 * - OR the current card matches the previous card by animal or background.
 *
 * @param game Reference to the current Game object.
 * @return True if the selection is valid, false otherwise.
 */
bool Rules::isValid(const Game& game) {
    const Card* prev = game.getPreviousCard();
    const Card* curr = game.getCurrentCard();

    if (!prev || !curr) return true;

    FaceAnimal prevAnimal = *prev;
    FaceAnimal currAnimal = *curr;
    FaceBackground prevBg = *prev;
    FaceBackground currBg = *curr;

    return (prevAnimal == currAnimal) || (prevBg == currBg);
}

/**
 * @brief Determines whether the game is over.
 *
 * The game ends after 7 rounds.
 *
 * @param game Reference to the current Game object.
 * @return True if the game is over, false otherwise.
 */
bool Rules::gameOver(const Game& game) {
    return game.getRound() >= 7;
}

/**
 * @brief Determines whether the current round is over.
 *
 * A round ends when only one active player remains.
 *
 * @param game Reference to the current Game object.
 * @return True if the round is over, false otherwise.
 */
bool Rules::roundOver(const Game& game) {
    int activeCount = 0;
    for (const auto& p : game.players) {
        if (p.isActive()) activeCount++;
    }
    return activeCount == 1;
}

/**
 * @brief Helper function to get the index of a player in the player list.
 * @param game Reference to the current Game object.
 * @param player Reference to the Player whose index is requested.
 * @return The index of the player in the player list.
 * @throw std::invalid_argument if the player is not found in the game.
 */
int Rules::getPlayerIndex(const Game& game, const Player& player) {
    for (int i = 0; i < game.players.size(); ++i) {
        if (game.players[i].getName() == player.getName()) {
            return i;
        }
    }
    throw std::invalid_argument("Player not found in game");
}

/**
 * @brief Retrieves the next active player in turn order.
 *
 * Iterates through the player list starting from the current player
 * and returns the next active player.
 *
 * @param game Reference to the current Game object.
 * @param currentPlayer Reference to the current Player.
 * @return Reference to the next active Player.
 * @throw std::runtime_error if no active players are found (should not occur).
 */
Player& Rules::getNextPlayer(const Game& game, const Player& currentPlayer) {
    int currentIdx = getPlayerIndex(game, currentPlayer);
    int playerCount = game.players.size();

    for (int i = 1; i <= playerCount; ++i) {
        int nextIdx = (currentIdx + i) % playerCount;
        if (game.players[nextIdx].isActive()) {
            return const_cast<Player&>(game.players[nextIdx]);
        }
    }

    throw std::runtime_error("No active players found");
}
