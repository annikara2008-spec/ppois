#include "Customer.hpp"

#include "WarehouseException.hpp"

namespace {

constexpr double kAmountPerLoyaltyPoint = 100.0;

} // namespace

bool Customer::hasContact() const { return !email.empty() || !phone.empty(); }

void Customer::earnPoints(double amount) {
    if (amount > 0) loyaltyPoints += static_cast<int>(amount / kAmountPerLoyaltyPoint);
}

bool Customer::canSpend(double amount) const { return amount >= 0 && amount <= creditLimit; }

void Customer::redeemPoints(int points) {
    if (points <= 0 || points > loyaltyPoints)
        throw WarehouseException("Недостаточно бонусных баллов");
    loyaltyPoints -= points;
}
