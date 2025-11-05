#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include <iostream>
#include "Enums.h"
#include "Rubis.h"

/**
 * @class Player
 * @brief Represents a player in the game.
 *
 * A Player has a name, a position (side of the board), a ruby count,
 * and an active state. The display mode determines whether the player
 * is shown with their rubies (end of game) or with their position and state (during the game).
 */
class Player {
public:
    /**
     * @brief Constructs a Player with a given name and side.
     * @param name The player's name.
     * @param side The side of the board where the player is located.
     */
    Player(const std::string& name, Side side) : name(name), side(side) {}

    /**
     * @brief Gets the player's name.
     * @return The player's name as a string.
     */
    std::string getName() const { return name; }

    /**
     * @brief Sets the player's active state.
     * @param active True if the player is active, false if eliminated.
     */
    void setActive(bool active) { this->active = active; }

    /**
     * @brief Checks if the player is active.
     * @return True if the player is active, false otherwise.
     */
    bool isActive() const { return active; }

    /**
     * @brief Gets the number of rubies the player currently has.
     * @return The number of rubies.
     */
    int getNRubies() const { return rubiesCount; }

    /**
     * @brief Adds rubies to the player's total.
     * @param rubis The Rubis object representing the number of rubies to add.
     */
    void addRubis(const Rubis& rubis) { rubiesCount += static_cast<int>(rubis); }

    /**
     * @brief Sets the display mode for the player.
     * @param endOfGame True to display rubies (end of game), false to display position and state (during the game).
     */
    void setDisplayMode(bool endOfGame) { displayEndOfGame = endOfGame; }

    /**
     * @brief Gets the player's side on the board.
     * @return The side of the board where the player is located.
     */
    Side getSide() const { return side; }

    /**
     * @brief Sets the player's side on the board.
     * @param side The new side of the board.
     */
    void setSide(Side side) { this->side = side; }

    /**
     * @brief Overloaded stream operator for printing player information.
     *
     * The output depends on the display mode:
     * - End of game: shows ruby count.
     * - During game: shows position and active state.
     *
     * @param os Output stream.
     * @param player The Player object to print.
     * @return Reference to the output stream.
     */
    friend std::ostream& operator<<(std::ostream& os, const Player& player);

private:
    std::string name;          ///< The player's name.
    Side side;                 ///< The player's position on the board.
    int rubiesCount = 0;       ///< The number of rubies the player has.
    bool active = true;        ///< The player's active state (true = active, false = eliminated).
    bool displayEndOfGame = false; ///< Display mode flag (true = end of game, false = in-game).
};

#endif // PLAYER_H
