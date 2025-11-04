#include "Rubis.h"

// 打印红宝石数量（如"1 ruby"或"2 rubies"）
std::ostream& operator<<(std::ostream& os, const Rubis& rubis) {
    os << rubis.count << " ruby" << (rubis.count != 1 ? "ies" : "");
    return os;
}