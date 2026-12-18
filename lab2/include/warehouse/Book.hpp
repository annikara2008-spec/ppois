#pragma once

#include "IsbnCode.hpp"
#include "Author.hpp"
#include "Publisher.hpp"
#include "Genre.hpp"
#include <string>

class Book {
public:
    std::string title;
    IsbnCode isbn;
    Author author;
    Publisher publisher;
    Genre genre;
    int pageCount = 0;
    bool active = false;
    bool isCatalogReady() const;
    void validateForSale() const;
    bool titleContains(const std::string& word) const;
    void retire();
};
