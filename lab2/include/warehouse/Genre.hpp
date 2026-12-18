#pragma once

#include <string>

class Genre {
public:
    std::string name;
    int minimumAge = 0, maximumAge = 0;
    double demandScore = 0.0;
    bool isSuitableFor(int age) const;
    void registerSale();
    void registerReturn();
    std::string popularity() const;
};
