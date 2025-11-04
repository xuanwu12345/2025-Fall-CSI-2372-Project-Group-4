#include "Card.h"

/**
 * @brief Retrieves the string representation of the card for a given row.
 *
 * If the card is face down, returns "zzz".
 * If the card is face up, returns a 3-character string:
 * - Row 0: three background characters (e.g., "yyy")
 * - Row 1: background + animal + background (e.g., "yWy")
 * - Row 2: three background characters (e.g., "yyy")
 *
 * @param row The row index (0–2).
 * @return A string representing the specified row of the card, or an empty string if the row is invalid.
 */
std::string Card::operator()(int row) const {
    if (row < 0 || row >= 3) return "";

    if (!isFaceUp) return "zzz";

    char bgChar = getBackgroundChar(background);
    char animalChar = getAnimalChar(animal);

    switch (row) {
        case 0: return std::string(3, bgChar);
        case 1: return std::string(1, bgChar) + animalChar + std::string(1, bgChar);
        case 2: return std::string(3, bgChar);
        default: return "";
    }
}

/**
 * @brief Maps a FaceAnimal enum value to its uppercase character representation.
 * @param animal The FaceAnimal value.
 * @return The corresponding uppercase character, or '?' if invalid.
 */
char Card::getAnimalChar(FaceAnimal animal) {
    switch (animal) {
        case FaceAnimal::Crab: return 'C';
        case FaceAnimal::Penguin: return 'P';
        case FaceAnimal::Octopus: return 'O';
        case FaceAnimal::Turtle: return 'T';
        case FaceAnimal::Walrus: return 'W';
        default: return '?';
    }
}

/**
 * @brief Maps a FaceBackground enum value to its lowercase character representation.
 * @param bg The FaceBackground value.
 * @return The corresponding lowercase character, or '?' if invalid.
 */
char Card::getBackgroundChar(FaceBackground bg) {
    switch (bg) {
        case FaceBackground::Red: return 'r';
        case FaceBackground::Green: return 'g';
        case FaceBackground::Purple: return 'p';
        case FaceBackground::Blue: return 'b';
        case FaceBackground::Yellow: return 'y';
        default: return '?';
    }
}
