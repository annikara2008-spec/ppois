#include "Author.hpp"

#include "WarehouseException.hpp"

bool Author::isNamed() const { return !name.empty(); }

bool Author::isAliveIn(int year) const { return birthYear > 0 && year >= birthYear; }

void Author::recordPublication() {
    if (!isNamed()) throw WarehouseException("У автора должно быть имя");
    ++publishedBooks;
}

std::string Author::displayName() const {
    return nationality.empty() ? name : name + " (" + nationality + ")";
}
