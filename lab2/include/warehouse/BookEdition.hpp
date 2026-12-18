#pragma once

#include "Book.hpp"
#include <string>

class BookEdition {
public:
    Book book;
    int publicationYear = 0, editionNumber = 0, pageCount = 0;
    double purchasePrice = 0.0;
    int stock = 0;
    std::string isbnDigits() const;
    double inventoryValue() const;
    bool needsRestock(int minimum) const;
    void receive(int quantity);
    void removeFromStock(int quantity);
};
