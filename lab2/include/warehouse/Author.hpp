#pragma once

#include <string>

class Author {
public:
    std::string name, nationality;
    int birthYear = 0, publishedBooks = 0;
    bool isNamed() const;
    bool isAliveIn(int year) const;
    void recordPublication();
    std::string displayName() const;
};
