#include "Customer.hpp"

bool Customer::hasContact() const { return !email.empty() || !phone.empty(); }

void Customer::earnPoints(double amount) {
        if (amount > 0) loyaltyPoints += static_cast<int>(amount / 100);
    }

bool Customer::canSpend(double amount) const { return amount >= 0 && amount <= creditLimit; }

void Customer::redeemPoints(int points) {
        if (points <= 0 || points > loyaltyPoints) throw WarehouseException("Недостаточно бонусных баллов");
        loyaltyPoints -= points;
    }
