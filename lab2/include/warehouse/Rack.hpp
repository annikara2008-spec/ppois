#pragma once

#include "Shelf.hpp"
#include <string>
#include <vector>

class Rack {
public:
    std::string code, aisle;
    std::vector<Shelf> shelves;
    int maximumShelves = 0;
    bool accessible = false;
    void addShelf(const Shelf& shelf);
    int totalCopies() const;
    bool containsShelf(const std::string& shelfCode) const;
    void closeAccess();
};
