#include "Game.h"

/**
 * @brief Overloaded stream operator for printing the game state.
 *
 * Prints the current round number, the board, and the list of players.
 * The output format is:
 * - A header line with the round number (1–7).
 * - The current state of the board.
 * - A list of players with their information.
 *
 * @param os Output stream.
 * @param game The Game object to print.
 * @return Reference to the output stream.
 */
std::ostream& operator<<(std::ostream& os, const Game& game) {
    os << "=== Memoarrr! - Round " << (game.currentRound + 1) << "/7 ===\n";
    os << game.board << "\n";
    os << "Players:\n";
    for (const auto& p : game.players) {
        os << "- " << p << "\n";
    }
    return os;
}
