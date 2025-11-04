#ifndef ENUMS_H
#define ENUMS_H

// 玩家在棋盘的位置
enum class Side { Top, Bottom, Left, Right };

// 卡牌动物类型（5种）
enum class FaceAnimal { Crab, Penguin, Octopus, Turtle, Walrus };

// 卡牌背景色（5种）
enum class FaceBackground { Red, Green, Purple, Blue, Yellow };

// 棋盘行标识（A-E，对应5行）
enum class Letter { A, B, C, D, E };

// 棋盘列标识（1-5，对应5列）
enum class Number { One, Two, Three, Four, Five };

#endif // ENUMS_H