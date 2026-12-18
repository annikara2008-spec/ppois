#include "BookEdition.hpp"

#include "InsufficientStockException.hpp"

std::string BookEdition::isbnDigits() const { return book.isbn.digitsOnly(); }

double BookEdition::inventoryValue() const { return purchasePrice * stock; }

bool BookEdition::needsRestock(int minimum) const { return stock < minimum; }

void BookEdition::receive(int quantity) {
    if (quantity <= 0)
        throw InsufficientStockException("Количество поступления должно быть положительным");
    stock += quantity;
}

void BookEdition::removeFromStock(int quantity) {
    if (quantity <= 0 || quantity > stock)
        throw InsufficientStockException("Недостаточно экземпляров издания");
    stock -= quantity;
}
