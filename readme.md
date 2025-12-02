## Project file structure
/src/*.h

/src/*.cpp

/README.md (current file)

## Project compilation:
g++ main.cpp Member.cpp Loan.cpp Library.cpp Book.cpp Author.cpp -o main.exe

## Главен файл main.cpp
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