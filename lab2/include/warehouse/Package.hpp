#pragma once

#include "BookCopy.hpp"
#include <string>
#include <vector>

class Package {
public:
    std::string packageType, label;
    std::vector<BookCopy> copies;
    double weight = 0.0, maximumWeight = 0.0;
    bool sealed = false;
    bool canFit(double addedWeight) const;
    void addCopy(const BookCopy& copy, double copyWeight);
    void seal();
    int itemCount() const;
};
