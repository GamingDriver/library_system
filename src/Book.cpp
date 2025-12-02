#include "Book.h"
#include <sstream>
#include <stdexcept>

int Book::totalBooks = 0;

Book::Book()
    : title("Untitled"), author(), year(2000), price(0.0), isbn("0000000000")
{
    ++totalBooks;
}

Book::Book(const std::string& t, const Author& a, int y, double p, const std::string& i)
    : title(t), author(a), year(y), price(p), isbn(i)
{
    setYear(y);
    setPrice(p);
    ++totalBooks;
}

Book::~Book() {
    --totalBooks;
}

const std::string& Book::getTitle() const { return title; }
const Author& Book::getAuthor() const { return author; }
int Book::getYear() const { return year; }
double Book::getPrice() const { return price; }
const std::string& Book::getISBN() const { return isbn; }

void Book::setYear(int y) {
    if (y < 1500 || y > 2025)
        throw std::invalid_argument("Invalid book year.");
    year = y;
}

void Book::setPrice(double p) {
    if (p < 0)
        throw std::invalid_argument("Price must be non-negative.");
    price = p;
}

std::string Book::to_string() const {
    std::ostringstream out;
    out << "\"" << title << "\" by " << author.to_string()
        << ", " << year << ", " << price << " USD, ISBN: " << isbn;
    return out.str();
}

int Book::getTotalBooks() {
    return totalBooks;
}
