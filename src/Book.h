#pragma once
#include <string>
#include "Author.h"

class Book {
private:
    std::string title;
    Author author;
    int year;
    double price;
    std::string isbn;

    static int totalBooks;

public:
    Book();
    Book(const std::string& t, const Author& a, int y, double p, const std::string& i);

    Book(const Book&) = default;
    Book(Book&&) noexcept = default;
    Book& operator=(const Book&) = default;
    Book& operator=(Book&&) noexcept = default;
    ~Book();

    const std::string& getTitle() const;
    const Author& getAuthor() const;
    int getYear() const;
    double getPrice() const;
    const std::string& getISBN() const;

    void setYear(int y);
    void setPrice(double p);

    std::string to_string() const;

    static int getTotalBooks();
};
