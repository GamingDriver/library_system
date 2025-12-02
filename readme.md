## C++ mini library system

#### document structure
* [how to compile](#Project-compilation)

* [main file](#main-file-main.cpp)

* [output](#output)

* [quick breakdown](#quick-review)

* [Detailed class description](#Detailed-class-description)

## Project file structure
/src/*.h

/src/*.cpp

/README.md (current file)

## Project compilation:
g++ main.cpp Member.cpp Loan.cpp Library.cpp Book.cpp Author.cpp -o main.exe

## quick breakdown
The project contains the following components:
* Author — represents the author (name, year).
* Book — book: title, author, year, price, ISBN; tracks the total number of books created.
* Member — reader: name, ID, year of joining.
* Loan — loan: ISBN, memberId, start and end date, status returned/not.
* Library — manages collections and operations: add, borrow, return and search.

## Detailed class description
Author
* Fields: `std::string name`, `int birthYear`
* Constructors: default and with parameters.
* Validation: `setBirthYear(int)` accepts 1850–2025.
* Methods: `getName()`, `getBirthYear()`, `setBirthYear()`, `to_string()`.

Book
* Fields: `title`, `author` (Author), `year`, `price`, `isbn`, `static int totalBooks`
* Validation: year in [1500,2025]; price >= 0.
* Supports Rule of 5; tracks `totalBooks`.
* Methods: getters/setters, `to_string()`, `getTotalBooks()`.

Member
* Fields: `name`, `memberId`, `yearJoined`
* Valid member: `memberId` is not empty.
* Methods: getters and `bool valid()`.

Loan
* Fields: `isbn`, `memberId`, `startDate`, `dueDate`, `returned`
* Date format: `YYYY-MM-DD` (lexicographical comparison works correctly).
* Constructor validates: empty fields or due < start throw `std::invalid_argument`.
* Methods: `markReturned()`, `isReturned()`, `isOverdue(today)`, `to_string()`.

Library
* Fields: vectors `books`, `members`, `loans`
* Basic operations:
* `addBook(const Book&)` — adds if ISBN is missing
* `addMember(const Member&)` — adds a valid member
* `hasBook`, `hasMember`
* `isBookAvailable(isbn)` — available if it exists and there is no active loan
* `loanBook(isbn, memberId, start, due)` — creates a Loan (returns false on error)
* `returnBook(isbn, memberId)` — marks a loan as returned
* `findByAuthor(authorName)`, `findByTitle(titlePart)`

* `to_string()` — summary information (number of books, members, active loans)

## main file main.cpp
Library lib;
Author a{ "Ivan Vazov", 1850 };
Book b1{ "Pod igoto", a, 1894, 25.50, "ISBN-001" };
Book b2{ "Nema zemya", a, 1900, 18.90, "ISBN-002" };

lib.addBook(b1);
lib.addBook(b2);
lib.addMember(Member{ "Petar Petrov", "M001", 2023 });

std::cout << lib.to_string() << "\n";

if (lib.loanBook("ISBN-001", "M001", "2025-11-03", "2025-11-17"))
    std::cout << "Loan created.\n";

std::cout << "Available ISBN-001? " << std::boolalpha << lib.isBookAvailable("ISBN-001") << "\n";
lib.returnBook("ISBN-001", "M001");
std::cout << "Available ISBN-001? " << std::boolalpha << lib.isBookAvailable("ISBN-001") << "\n";

for (const auto& bk : lib.findByAuthor("Vazov")) {
    std::cout << bk.to_string() << "\n";
}

## Output
Library: 2 books, 1 members, 0 active loans.
Loan created.
Available ISBN-001? false
Available ISBN-001? true
"Pod igoto" by Ivan Vazov (1850), 1894, 25.5 USD, ISBN: ISBN-001
"Nema zemya" by Ivan Vazov (1850), 1900, 18.9 USD, ISBN: ISBN-002