#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdexcept>
#include <string>

// 无效位置异常（如超出A-E/1-5或选择中心C3）
class OutOfRange : public std::invalid_argument {
public:
    OutOfRange(const std::string& msg) : std::invalid_argument(msg) {}
};

// 无卡牌可用异常（Board构造时CardDeck为空）
class NoMoreCards : public std::runtime_error {
public:
    NoMoreCards(const std::string& msg) : std::runtime_error(msg) {}
};

#endif // EXCEPTIONS_H