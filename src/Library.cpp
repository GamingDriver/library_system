#include "Library.h"
#include <algorithm>
#include <sstream>

void Library::addBook(const Book& b) {
    books.push_back(b);
}

void Library::addMember(const Member& m) {
    members.push_back(m);
}

bool Library::hasBook(const std::string& isbn) const {
    for (const auto& book : books) {
        if (book.getISBN() == isbn) {
            return true;
        }
    }
    return false;
}


bool Library::isBookAvailable(const std::string& isbn) const {
    for (const auto& loan : loans)
        if (loan.getISBN() == isbn && !loan.isReturned())
            return false;
    return true;
}

bool Library::loanBook(const std::string& isbn, const std::string& memberId,
    const std::string& start, const std::string& due)
{
    if (!hasBook(isbn) || !isBookAvailable(isbn))
        return false;

    bool memberExists = std::any_of(members.begin(), members.end(),
        [&](const Member& m) { return m.getId() == memberId; });

    if (!memberExists) return false;

    loans.emplace_back(isbn, memberId, start, due);
    return true;
}

bool Library::returnBook(const std::string& isbn, const std::string& memberId) {
    for (auto& loan : loans) {
        if (loan.getISBN() == isbn && loan.getMemberId() == memberId && !loan.isReturned()) {
            loan.markReturned();
            return true;
        }
    }
    return false;
}

std::vector<Book> Library::findByAuthor(const std::string& authorName) const {
    std::vector<Book> result;
    for (const auto& b : books)
        if (b.getAuthor().getName().find(authorName) != std::string::npos)
            result.push_back(b);
    return result;
}

std::string Library::to_string() const {
    int activeLoans = 0;
    for (const auto& l : loans)
        if (!l.isReturned()) activeLoans++;

    std::ostringstream out;
    out << "Library: " << books.size() << " books, "
        << members.size() << " members, "
        << activeLoans << " active loans.";
    return out.str();
}
