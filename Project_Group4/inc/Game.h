#ifndef GAME_H
#define GAME_H

#include <vector>
#include <iostream>
#include "Board.h"
#include "Player.h"
#include "Enums.h"
#include "Card.h"

class Rules; ///< Forward declaration of Rules

/**
 * @class Game
 * @brief Represents the overall game state, including the board, players, and rounds.
 *
 * The Game class manages the board, players, current round, and card states.
 * It also supports expert display and expert rules modes.
 * The Rules class is declared as a friend to allow direct access to private members.
 */
class Game {
    friend class Rules; ///< Allows Rules to access private members
public:
    /**
     * @brief Constructs a Game with a Board initialized from the given CardDeck.
     * @param cardDeck Reference to the CardDeck used to create the Board.
     */
    Game(CardDeck& cardDeck) : board(cardDeck) {}

    /**
     * @brief Gets the current round number.
     * @return The current round (0–6).
     */
    int getRound() const { return currentRound; }

    /**
     * @brief Adds a player to the game.
     * @param player The Player object to add.
     */
    void addPlayer(const Player& player) { players.push_back(player); }

    /**
     * @brief Retrieves a player by their side.
     * @param side The side of the player (Top, Bottom, Left, Right).
     * @return Reference to the Player at the given side.
     * @throws std::invalid_argument if no player exists at the given side.
     */
    Player& getPlayer(const Side& side) {
        for (auto& p : players) {
            if (p.getSide() == side) return p;
        }
        throw std::invalid_argument("Player side not found");
    }

    /**
     * @brief Gets the previously flipped card.
     * @return Pointer to the previous Card, or nullptr if none.
     */
    const Card* getPreviousCard() const { return previousCard; }

    /**
     * @brief Gets the currently flipped card.
     * @return Pointer to the current Card, or nullptr if none.
     */
    const Card* getCurrentCard() const { return currentCard; }

    /**
     * @brief Sets the current flipped card and updates the previous card.
     * @param card Pointer to the new current Card.
     */
    void setCurrentCard(const Card* card) {
        previousCard = currentCard;
        currentCard = card;
    }

    /**
     * @brief Retrieves the card at the specified position (delegates to Board).
     * @param l The row identifier (Letter A–E).
     * @param n The column identifier (Number 1–5).
     * @return Pointer to the Card at the given position, or nullptr if none.
     */
    Card* getCard(const Letter& l, const Number& n) {
        return board.getCard(l, n);
    }

    /**
     * @brief Sets a card at the specified position (delegates to Board).
     * @param l The row identifier (Letter A–E).
     * @param n The column identifier (Number 1–5).
     * @param card Pointer to the Card to place.
     */
    void setCard(const Letter& l, const Number& n, Card* card) {
        board.setCard(l, n, card);
    }

    /**
     * @brief Sets expert modes for display and rules.
     * @param expertDisplay True to enable expert display mode.
     * @param expertRules True to enable expert rules mode.
     */
    void setExpertModes(bool expertDisplay, bool expertRules) {
        this->expertDisplay = expertDisplay;
        this->expertRules = expertRules;
        board.setExpertDisplay(expertDisplay);
    }

    /**
     * @brief Advances the game to the next round.
     *
     * Increments the round counter, resets flipped cards,
     * turns all cards face down, and reactivates all players.
     */
    void nextRound() {
        currentRound++;
        previousCard = nullptr;
        currentCard = nullptr;
        board.allFacesDown();
        for (auto& p : players) {
            p.setActive(true);
        }
    }

    /**
     * @brief Overloaded stream operator for printing the game state.
     * @param os Output stream.
     * @param game The Game object to print.
     * @return Reference to the output stream.
     */
    friend std::ostream& operator<<(std::ostream& os, const Game& game);

    /**
     * @brief Gets the game board.
     * @return Reference to the Board.
     */
    Board& getBoard() { return board; }

    /**
     * @brief Gets the list of players.
     * @return Reference to the vector of players.
     */
    std::vector<Player>& getPlayers() { return players; }

private:
    Board board;                        ///< The game board
    std::vector<Player> players;        ///< List of players
    int currentRound = 0;               ///< Current round number (0–6)
    const Card* previousCard = nullptr; ///< The previously flipped card
    const Card* currentCard = nullptr;  ///< The currently flipped card
    bool expertDisplay = false;         ///< Expert display mode flag
    bool expertRules = false;           ///< Expert rules mode flag
};

#endif // GAME_H
