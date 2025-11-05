#ifndef ENUMS_H
#define ENUMS_H

/**
 * @enum Side
 * @brief Represents the position of a player on the board.
 */
enum class Side { Top, Bottom, Left, Right };

/**
 * @enum FaceAnimal
 * @brief Represents the animal type shown on a card.
 *
 * There are 5 possible animal types.
 */
enum class FaceAnimal { Crab, Penguin, Octopus, Turtle, Walrus };

/**
 * @enum FaceBackground
 * @brief Represents the background color of a card.
 *
 * There are 5 possible background colors.
 */
enum class FaceBackground { Red, Green, Purple, Blue, Yellow };

/**
 * @enum Letter
 * @brief Represents the row identifiers of the board (A–E).
 *
 * Corresponds to the 5 rows of the board.
 */
enum class Letter { A, B, C, D, E };

/**
 * @enum Number
 * @brief Represents the column identifiers of the board (1–5).
 *
 * Corresponds to the 5 columns of the board.
 */
enum class Number { One, Two, Three, Four, Five };

#endif // ENUMS_H
