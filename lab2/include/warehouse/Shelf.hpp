#pragma once

#include "BookCopy.hpp"
#include <string>
#include <vector>

class Shelf {
public:
    std::string code, section;
    int capacity = 0;
    std::vector<BookCopy> copies;
    bool accessible = false;
    int freePlaces() const;
    void store(const BookCopy& copy);
    int countAvailable() const;
    std::vector<BookCopy> findByTitle(const std::string& text) const;
};
