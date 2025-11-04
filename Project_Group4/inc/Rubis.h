#ifndef RUBIS_H
#define RUBIS_H

#include <iostream>

// 前向声明RubisDeck（友元需求）
class RubisDeck;

class Rubis {
public:
    // 转换为int（返回红宝石数量）
    operator int() const { return count; }

    // 重载输出流（打印红宝石数量）
    friend std::ostream& operator<<(std::ostream& os, const Rubis& rubis);

private:
    int count; // 红宝石数量（1-4）

    // 私有构造：仅RubisDeck可创建
    Rubis(int c) : count(c) {}

    // 友元：RubisDeck可访问私有构造
    friend class RubisDeck;
};

#endif // RUBIS_H