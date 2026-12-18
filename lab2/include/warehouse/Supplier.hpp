#pragma once

#include "Address.hpp"
#include <string>

class Supplier {
public:
    std::string name, taxNumber;
    Address address;
    double rating = 0.0;
    int leadDays = 0;
    bool active = false;
    bool isReliable() const;
    void rate(double value);
    int estimatedArrivalDay(int orderDay) const;
    void validateForPurchase() const;
};
