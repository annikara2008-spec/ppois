#include "Rack.hpp"

#include "WarehouseException.hpp"
#include "CapacityExceededException.hpp"

#include <algorithm>

void Rack::addShelf(const Shelf& shelf) {
    if (!accessible) throw WarehouseException("Стеллаж недоступен");
    if (static_cast<int>(shelves.size()) >= maximumShelves)
        throw CapacityExceededException("Стеллаж заполнен");
    shelves.push_back(shelf);
}

int Rack::totalCopies() const {
    int total = 0;
    for (const auto& shelf : shelves) total += static_cast<int>(shelf.copies.size());
    return total;
}

bool Rack::containsShelf(const std::string& shelfCode) const {
    return std::any_of(shelves.begin(), shelves.end(),
        [&](const Shelf& shelf) { return shelf.code == shelfCode; });
}

void Rack::closeAccess() { accessible = false; }
