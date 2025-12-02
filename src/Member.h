#pragma once
#include <string>

class Member {
private:
    std::string name;
    std::string memberId;
    int yearJoined;

public:
    Member();
    Member(const std::string& n, const std::string& id, int y);

    const std::string& getName() const;
    const std::string& getId() const;
    int getYearJoined() const;

    std::string to_string() const;
};
