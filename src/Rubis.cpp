#include "Rubis.h"

/**
 * @brief Overloaded stream operator for printing the ruby count.
 *
 * Prints the number of rubies in the format:
 * - "1 ruby" if the count is 1
 * - "N rubies" if the count is greater than 1
 *
 * @param os Output stream.
 * @param rubis The Rubis object to print.
 * @return Reference to the output stream.
 */
std::ostream& operator<<(std::ostream& os, const Rubis& rubis) {
    os << rubis.count << " ruby" << (rubis.count != 1 ? "ies" : "");
    return os;
}
