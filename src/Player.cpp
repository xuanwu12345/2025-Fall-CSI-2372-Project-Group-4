#include "Player.h"

/**
 * @brief Overloaded stream operator for printing player information.
 *
 * The output depends on the display mode:
 * - End of game mode: prints the player's name and ruby count (e.g., "Alice: 3 rubies").
 * - In-game mode: prints the player's name, side, and active state
 *   (e.g., "Alice: top (active)").
 *
 * @param os Output stream.
 * @param player The Player object to print.
 * @return Reference to the output stream.
 */
std::ostream& operator<<(std::ostream& os, const Player& player) {
    if (player.displayEndOfGame) {
        os << player.name << ": " << player.rubiesCount << " ruby"
           << (player.rubiesCount != 1 ? "ies" : "");
    } else {
        std::string sideStr;
        switch (player.side) {
            case Side::Top: sideStr = "top"; break;
            case Side::Bottom: sideStr = "bottom"; break;
            case Side::Left: sideStr = "left"; break;
            case Side::Right: sideStr = "right"; break;
        }
        os << player.name << ": " << sideStr
           << " (" << (player.active ? "active" : "inactive") << ")";
    }
    return os;
}
