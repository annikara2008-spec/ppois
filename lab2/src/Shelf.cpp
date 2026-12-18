#include "Shelf.hpp"

int Shelf::freePlaces() const { return std::max(0, capacity - static_cast<int>(copies.size())); }

void Shelf::store(const BookCopy& copy) {
        if (!accessible) throw WarehouseException("Полка недоступна");
        if (freePlaces() == 0) throw CapacityExceededException("Полка заполнена");
        copies.push_back(copy);
    }

int Shelf::countAvailable() const {
        return static_cast<int>(std::count_if(copies.begin(), copies.end(),
            [](const BookCopy& copy) { return copy.isAvailable(); }));
    }

std::vector<BookCopy> Shelf::findByTitle(const std::string& text) const {
        std::vector<BookCopy> found;
        for (const auto& copy : copies)
            if (copy.edition.book.titleContains(text)) found.push_back(copy);
        return found;
    }
