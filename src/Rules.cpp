#include "Rules.h"

// 判断当前卡牌选择是否有效
bool Rules::isValid(const Game& game) {
    const Card* prev = game.getPreviousCard();
    const Card* curr = game.getCurrentCard();

    // 第一张牌：有效
    if (!prev || !curr) return true;

    // 匹配条件：动物相同 或 背景色相同
    FaceAnimal prevAnimal = *prev;
    FaceAnimal currAnimal = *curr;
    FaceBackground prevBg = *prev;
    FaceBackground currBg = *curr;

    return (prevAnimal == currAnimal) || (prevBg == currBg);
}

// 判断游戏是否结束（7轮完成）
bool Rules::gameOver(const Game& game) {
    return game.getRound() >= 7;
}

// 判断当前回合是否结束（仅剩1名活跃玩家）
bool Rules::roundOver(const Game& game) {
    int activeCount = 0;
    for (const auto& p : game.players) {
        if (p.isActive()) activeCount++;
    }
    return activeCount == 1;
}

// 获取玩家在列表中的索引
int Rules::getPlayerIndex(const Game& game, const Player& player) {
    for (int i = 0; i < game.players.size(); ++i) {
        if (game.players[i].getName() == player.getName()) {
            return i;
        }
    }
    throw std::invalid_argument("Player not found in game");
}

// 获取下一位活跃玩家
Player& Rules::getNextPlayer(const Game& game, const Player& currentPlayer) {
    int currentIdx = getPlayerIndex(game, currentPlayer);
    int playerCount = game.players.size();

    // 循环查找下一个活跃玩家（从当前玩家下一位开始）
    for (int i = 1; i <= playerCount; ++i) {
        int nextIdx = (currentIdx + i) % playerCount;
        if (game.players[nextIdx].isActive()) {
            return const_cast<Player&>(game.players[nextIdx]); // 移除const（允许修改玩家状态）
        }
    }

    // 理论上不会到达此处（至少有1名活跃玩家）
    throw std::runtime_error("No active players found");
}