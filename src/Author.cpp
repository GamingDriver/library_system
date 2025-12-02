#include "Author.h"
#include <stdexcept>
#include <sstream>

Author::Author() : name("Unknown"), birthYear(1900) {}

Author::Author(const std::string& n, int y)
    : name(n), birthYear(y) {
    setBirthYear(y);
}

const std::string& Author::getName() const { return name; }
int Author::getBirthYear() const { return birthYear; }

void Author::setBirthYear(int y) {
    if (y < 1850 || y > 2025)
        throw std::invalid_argument("Invalid birth year.");
    birthYear = y;
}

std::string Author::to_string() const {
    std::ostringstream out;
    out << name << " (" << birthYear << ")";
    return out.str();
}
