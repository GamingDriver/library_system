#include "Member.h"
#include <stdexcept>
#include <sstream>

Member::Member()
    : name("Unknown"), memberId("NONE"), yearJoined(2000) {}

Member::Member(const std::string& n, const std::string& id, int y)
    : name(n), memberId(id), yearJoined(y)
{
    if (id.empty())
        throw std::invalid_argument("Member ID cannot be empty.");
}

const std::string& Member::getName() const { return name; }
const std::string& Member::getId() const { return memberId; }
int Member::getYearJoined() const { return yearJoined; }

std::string Member::to_string() const {
    std::ostringstream out;
    out << name << " [" << memberId << "], joined " << yearJoined;
    return out.str();
}
