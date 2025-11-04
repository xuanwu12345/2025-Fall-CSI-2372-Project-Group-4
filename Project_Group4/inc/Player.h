#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include <iostream>
#include "Enums.h"
#include "Rubis.h"

class Player {
public:
    // 构造函数：初始化姓名和位置
    Player(const std::string& name, Side side) : name(name), side(side) {}

    // 获取玩家姓名
    std::string getName() const { return name; }

    // 设置玩家活跃状态（true=活跃，false=淘汰）
    void setActive(bool active) { this->active = active; }

    // 获取玩家活跃状态
    bool isActive() const { return active; }

    // 获取当前红宝石数量
    int getNRubies() const { return rubiesCount; }

    // 增加红宝石（传入Rubis对象）
    void addRubis(const Rubis& rubis) { rubiesCount += static_cast<int>(rubis); }

    // 设置显示模式（true=游戏结束，显示红宝石；false=游戏中，显示位置和状态）
    void setDisplayMode(bool endOfGame) { displayEndOfGame = endOfGame; }

    // 获取玩家在棋盘的位置
    Side getSide() const { return side; }

    // 设置玩家在棋盘的位置
    void setSide(Side side) { this->side = side; }

    // 重载输出流：按显示模式打印玩家信息
    friend std::ostream& operator<<(std::ostream& os, const Player& player);

private:
    std::string name;          // 玩家姓名
    Side side;                 // 玩家在棋盘的位置
    int rubiesCount = 0;       // 红宝石数量
    bool active = true;        // 活跃状态（默认活跃）
    bool displayEndOfGame = false; // 显示模式标志
};

#endif // PLAYER_H