#pragma once

#include "Address.hpp"
#include <string>

class Customer {
public:
    std::string name, email, phone;
    Address address;
    int loyaltyPoints = 0;
    double creditLimit = 0.0;
    bool hasContact() const;
    void earnPoints(double amount);
    bool canSpend(double amount) const;
    void redeemPoints(int points);
};
