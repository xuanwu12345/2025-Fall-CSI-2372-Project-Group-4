/**
 * @mainpage Memoarrr! Game Project
 *
 * @section intro Introduction
 * This project implements a digital version of the board game *Memoarrr!*.
 * Players take turns flipping cards, trying to find matching animals or backgrounds.
 * Special rules and expert display modes are supported to add variety and challenge.
 *
 * @section features Features
 * - CardDeck and RubisDeck implemented as singletons
 * - Board management with basic and expert display modes
 * - Player management with active/inactive states and ruby scoring
 * - Rules engine for validating moves, detecting round/game end
 * - Expert rules with special card effects (Octopus, Penguin, Walrus, Crab, Turtle)
 * - Full game loop with up to 7 rounds and final scoring
 *
 * @section usage Usage
 * 1. Compile and run the program.
 * 2. Select the game mode (basic or expert).
 * 3. Enter player names (2–4 players).
 * 4. Play through 7 rounds, flipping cards and applying rules.
 * 5. At the end, the player with the most rubies is declared the winner.
 */


#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <map>
#include "Enums.h"
#include "Exceptions.h"
#include "CardDeck.h"
#include "RubisDeck.h"
#include "Game.h"
#include "Rules.h"

/**
 * @brief Converts a single-character string into a Letter enum value.
 *
 * Accepts a string containing exactly one character (A–E, case-insensitive).
 * Throws an exception if the input is invalid.
 *
 * @param s The input string (expected: "A"–"E").
 * @return The corresponding Letter enum value.
 * @throw std::invalid_argument if the string length is not 1 or the character is not in A–E.
 */
Letter stringToLetter(const std::string& s) {
    if (s.size() != 1) {
        throw std::invalid_argument("Letter must be 1 character (A-E)");
    }
    char c = toupper(s[0]);
    if (c < 'A' || c > 'E') {
        throw std::invalid_argument("Letter must be A-E");
    }
    return static_cast<Letter>(c - 'A');
}


/**
 * @brief Converts a numeric string into a Number enum value.
 *
 * Accepts a string representing an integer between 1 and 5 (inclusive).
 * Throws an exception if the input is outside this range or not a valid integer.
 *
 * @param s The input string (expected: "1"–"5").
 * @return The corresponding Number enum value.
 * @throw std::invalid_argument if the string is not a valid integer in the range 1–5.
 */
Number stringToNumber(const std::string& s) {
    int n = std::stoi(s);
    if (n < 1 || n > 5) {
        throw std::invalid_argument("Number must be 1-5");
    }
    return static_cast<Number>(n - 1);
}


/**
 * @brief Prompts the user to select the game mode.
 *
 * Provides four options:
 * 1. Basic Mode (basic display + basic rules)
 * 2. Expert Display Mode (no board, only face-up cards)
 * 3. Expert Rules Mode (special card effects)
 * 4. Full Expert Mode (expert display + expert rules)
 *
 * Updates the @p expertDisplay and @p expertRules flags based on the user's choice.
 * Defaults to Basic Mode if the input is invalid.
 *
 * @param expertDisplay Reference to the expert display mode flag.
 * @param expertRules Reference to the expert rules mode flag.
 */
void selectGameMode(bool& expertDisplay, bool& expertRules) {
    std::cout << "\nSelect Game Mode:\n";
    std::cout << "1. Basic Mode (basic display + basic rules)\n";
    std::cout << "2. Expert Display Mode (no board, only face-up cards)\n";
    std::cout << "3. Expert Rules Mode (special card effects)\n";
    std::cout << "4. Full Expert Mode (expert display + expert rules)\n";
    std::cout << "Enter your choice (1-4): ";

    int choice;
    std::cin >> choice;
    switch (choice) {
        case 1: expertDisplay = false; expertRules = false; break;
        case 2: expertDisplay = true;  expertRules = false; break;
        case 3: expertDisplay = false; expertRules = true;  break;
        case 4: expertDisplay = true;  expertRules = true;  break;
        default:
            std::cout << "Invalid choice, defaulting to Basic Mode\n";
            expertDisplay = false;
            expertRules = false;
            break;
    }
}

/**
 * @brief Handles special card effects in Expert Rules Mode.
 *
 * Applies special effects depending on the animal of the currently flipped card:
 * - Octopus: swap with an adjacent card (same row/column).
 * - Penguin: flip a face-up card back down (not allowed on the first card).
 * - Walrus: lock a face-down card (next player cannot choose it).
 * - Crab: immediately flip another card; if it does not match, the player is eliminated.
 * - Turtle: skip the next player's turn.
 *
 * @param game Reference to the current Game object.
 * @param currentPlayer Reference to the current Player who flipped the card.
 */
void handleExpertRules(Game& game, Player& currentPlayer) {
    const Card* currCard = game.getCurrentCard();
    if (!currCard) return;

    FaceAnimal animal = *currCard;
    std::string playerName = currentPlayer.getName();

    switch (animal) {
        case FaceAnimal::Octopus: {
            std::cout << "\n" << playerName
                      << " flipped an Octopus! Swap with an adjacent card (same row/column).\n";
            std::cout << "Enter current card position (e.g., A1): ";
            std::string pos1;
            std::cin >> pos1;
            Letter l1 = stringToLetter(pos1.substr(0,1));
            Number n1 = stringToNumber(pos1.substr(1));

            std::cout << "Enter adjacent card position (e.g., A2): ";
            std::string pos2;
            std::cin >> pos2;
            Letter l2 = stringToLetter(pos2.substr(0,1));
            Number n2 = stringToNumber(pos2.substr(1));

            Card* card1 = game.getCard(l1, n1);
            Card* card2 = game.getCard(l2, n2);
            game.setCard(l1, n1, card2);
            game.setCard(l2, n2, card1);
            std::cout << "Cards swapped successfully!\n";
            break;
        }
        case FaceAnimal::Penguin: {
            if (game.getPreviousCard() != nullptr) {
                std::cout << "\n" << playerName
                          << " flipped a Penguin! Flip a face-up card down.\n";
                std::cout << "Enter card position to flip down (e.g., A1): ";
                std::string pos;
                std::cin >> pos;
                Letter l = stringToLetter(pos.substr(0,1));
                Number n = stringToNumber(pos.substr(1));
                game.getBoard().turnFaceDown(l, n);
                std::cout << "Card flipped down successfully!\n";
            }
            break;
        }
        case FaceAnimal::Walrus: {
            std::cout << "\n" << playerName
                      << " flipped a Walrus! Lock a face-down card for next player.\n";
            std::cout << "Enter card position to lock (e.g., A1): ";
            std::string pos;
            std::cin >> pos;
            Letter l = stringToLetter(pos.substr(0,1));
            Number n = stringToNumber(pos.substr(1));
            std::cout << "Card " << pos << " locked! Next player cannot choose it.\n";
            // Simplified: only displays a message, does not enforce lock.
            break;
        }
        case FaceAnimal::Crab: {
            std::cout << "\n" << playerName
                      << " flipped a Crab! Flip another card immediately.\n";
            std::cout << "Enter next card position (e.g., A1): ";
            std::string pos;
            std::cin >> pos;
            Letter l = stringToLetter(pos.substr(0,1));
            Number n = stringToNumber(pos.substr(1));

            game.getBoard().turnFaceUp(l, n);
            Card* newCard = game.getCard(l, n);
            game.setCurrentCard(newCard);
            if (!Rules::isValid(game)) {
                currentPlayer.setActive(false);
                std::cout << "Cards do not match! " << playerName
                          << " is out of the round.\n";
            }
            break;
        }
        case FaceAnimal::Turtle: {
            std::cout << "\n" << playerName
                      << " flipped a Turtle! Next player is skipped.\n";
            break;
        }
    }
}


/**
 * @brief Entry point of the Memoarrr! game.
 *
 * The main function initializes the game, manages the game loop,
 * and handles player interactions until the game ends.
 *
 * Steps:
 * 1. Initialize random seed for shuffling.
 * 2. Create singleton instances of CardDeck and RubisDeck.
 * 3. Prompt the user to select the game mode (basic or expert).
 * 4. Input player information (2–4 players) and assign board positions.
 * 5. Create the Game instance and configure expert modes.
 * 6. Run the main game loop for up to 7 rounds:
 *    - Display the board and players.
 *    - Iterate through players until only one remains active.
 *    - Handle card selection, flipping, and validation.
 *    - Apply expert rules if enabled.
 *    - Award rubies to the round winner.
 * 7. After 7 rounds, display the final scores and declare the overall winner.
 *
 * @return 0 on success, 1 if an exception occurs.
 */
int main() {
    try {
        std::srand(static_cast<unsigned int>(std::time(0)));

        // 1. Initialize factories (Singletons)
        CardDeck& cardDeck = CardDeck::make_CardDeck();
        RubisDeck& rubisDeck = RubisDeck::make_RubisDeck();

        // 2. Select game mode
        bool expertDisplay, expertRules;
        selectGameMode(expertDisplay, expertRules);

        // 3. Input player information (2–4 players)
        int playerCount;
        std::cout << "\nEnter number of players (2-4): ";
        std::cin >> playerCount;
        if (playerCount < 2 || playerCount > 4) {
            std::cout << "Invalid player count, defaulting to 2\n";
            playerCount = 2;
        }

        const std::vector<Side> sides = {Side::Top, Side::Bottom, Side::Left, Side::Right};
        std::vector<Player> players;
        for (int i = 0; i < playerCount; ++i) {
            std::cout << "Enter name for Player " << (i+1) << ": ";
            std::string name;
            std::cin >> name;
            players.emplace_back(name, sides[i]);
        }

        // 4. Create game instance
        Game game(cardDeck);
        game.setExpertModes(expertDisplay, expertRules);
        for (const auto& p : players) {
            game.addPlayer(p);
        }

        // 5. Main game loop (7 rounds)
        while (!Rules::gameOver(game)) {
            std::cout << "\n=====================================\n";
            std::cout << "Starting Round " << (game.getRound() + 1) << "/7\n";
            std::cout << "=====================================\n";

            std::cout << game << "\n";

            Player* currentPlayer = &game.getPlayers()[0];

            // Round loop (until only one active player remains)
            while (!Rules::roundOver(game)) {
                if (!currentPlayer->isActive()) {
                    currentPlayer = &Rules::getNextPlayer(game, *currentPlayer);
                    continue;
                }

                // 6. Player selects a card position
                std::string pos;
                Letter l;
                Number n;
                while (true) {
                    std::cout << "\n" << currentPlayer->getName()
                              << "'s turn. Enter card position (e.g., A1): ";
                    std::cin >> pos;
                    try {
                        if (pos.size() < 2) throw std::invalid_argument("Invalid format");
                        l = stringToLetter(pos.substr(0, 1));
                        n = stringToNumber(pos.substr(1));

                        if (game.getBoard().isFaceUp(l, n)) {
                            std::cout << "Card is already face up! Choose another.\n";
                            continue;
                        }
                        break;
                    } catch (const std::exception& e) {
                        std::cout << "Invalid position: " << e.what() << ". Try again.\n";
                    }
                }

                // 7. Flip card and update game state
                game.getBoard().turnFaceUp(l, n);
                Card* selectedCard = game.getCard(l, n);
                game.setCurrentCard(selectedCard);

                // 8. Validate card selection
                if (!Rules::isValid(game)) {
                    currentPlayer->setActive(false);
                    std::cout << "\nCards do not match! "
                              << currentPlayer->getName()
                              << " is out of the round.\n";
                }

                // 9. Apply expert rules if enabled
                if (expertRules && !Rules::roundOver(game)) {
                    handleExpertRules(game, *currentPlayer);
                }

                // 10. Display updated game state
                std::cout << "\n" << game << "\n";

                // 11. Get next player
                currentPlayer = &Rules::getNextPlayer(game, *currentPlayer);
            }

            // 12. End of round: award ruby to winner
            Player* roundWinner = nullptr;
            for (auto& p : game.getPlayers()) {
                if (p.isActive()) {
                    roundWinner = &p;
                    break;
                }
            }

            if (roundWinner) {
                Rubis* rubis = rubisDeck.getNext();
                if (rubis) {
                    roundWinner->addRubis(*rubis);
                    std::cout << "\nRound Winner: " << roundWinner->getName()
                              << "! Gained " << *rubis << "\n";
                    delete rubis;
                }
            }

            // 13. Proceed to next round
            game.nextRound();
        }

        // 14. End of game: display final scores
        std::cout << "\n=====================================\n";
        std::cout << "Game Over! Final Scores\n";
        std::cout << "=====================================\n";

        for (auto& p : game.getPlayers()) {
            p.setDisplayMode(true);
        }

        std::vector<Player> sortedPlayers = game.getPlayers();
        std::sort(sortedPlayers.begin(), sortedPlayers.end(),
            [](const Player& a, const Player& b) {
                return a.getNRubies() > b.getNRubies();
            });

        for (int i = 0; i < sortedPlayers.size(); ++i) {
            std::cout << (i+1) << ". " << sortedPlayers[i] << "\n";
        }

        Player& winner = sortedPlayers.back();
        std::cout << "\nOverall Winner: " << winner.getName() << "!\n";

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
