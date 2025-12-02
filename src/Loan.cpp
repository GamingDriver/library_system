#include "Loan.h"
#include <stdexcept>
#include <sstream>

Loan::Loan(const std::string& i, const std::string& m,
    const std::string& start, const std::string& due)
    : isbn(i), memberId(m), startDate(start), dueDate(due), returned(false)
{
    if (due < start)
        throw std::invalid_argument("Due date must be >= start date.");
}

void Loan::markReturned() { returned = true; }
bool Loan::isReturned() const { return returned; }

bool Loan::isOverdue(const std::string& today) const {
    if (returned) {
        return false;
    }
    return today > dueDate;
}

const std::string& Loan::getISBN() const { return isbn; }
const std::string& Loan::getMemberId() const { return memberId; }

std::string Loan::to_string() const {
    std::ostringstream out;
    out << "Loan: ISBN " << isbn << " ? Member " << memberId
        << ", " << startDate << " to " << dueDate
        << (returned ? " (returned)" : " (active)");
    return out.str();
}
