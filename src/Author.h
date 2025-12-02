#pragma once
#include <string>

class Author {
private:
    std::string name;
    int birthYear;

public:
    Author();
    Author(const std::string& n, int y);

    const std::string& getName() const;
    int getBirthYear() const;

    void setBirthYear(int y);

    std::string to_string() const;
};
