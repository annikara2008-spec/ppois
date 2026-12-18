#include "Book.hpp"

#include "BookUnavailableException.hpp"

bool Book::isCatalogReady() const {
    return !title.empty() && isbn.isValid() && author.isNamed() && pageCount > 0;
}

void Book::validateForSale() const {
    if (!active || !isCatalogReady()) throw BookUnavailableException("Книга не готова к продаже");
}

bool Book::titleContains(const std::string& word) const {
    return title.find(word) != std::string::npos;
}

void Book::retire() { active = false; }
