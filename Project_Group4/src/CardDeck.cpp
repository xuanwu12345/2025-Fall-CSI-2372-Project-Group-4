#include "CardDeck.h"

// 单例实例化：静态局部变量确保唯一
CardDeck& CardDeck::make_CardDeck() {
    static CardDeck instance;
    return instance;
}

// 私有构造：生成所有25种卡牌组合
CardDeck::CardDeck() {
    // 遍历所有动物和背景色组合
    for (int a = 0; a < 5; ++a) {
        FaceAnimal animal = static_cast<FaceAnimal>(a);
        for (int b = 0; b < 5; ++b) {
            FaceBackground bg = static_cast<FaceBackground>(b);
            deck.push_back(new Card(animal, bg)); // 创建卡牌并加入deck
        }
    }
    shuffle(); // 初始洗牌
}