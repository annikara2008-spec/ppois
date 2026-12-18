#include "DiscountPolicy.hpp"

#include <algorithm>

bool DiscountPolicy::appliesTo(double orderTotal) const { return active && orderTotal >= minimumOrder; }

double DiscountPolicy::discountFor(double orderTotal) const {
    if (!appliesTo(orderTotal)) return 0;
    return std::min(orderTotal * percentage, maximumDiscount);
}

double DiscountPolicy::finalPrice(double orderTotal) const {
    const double discount = discountFor(orderTotal);
    return std::max(0.0, orderTotal - discount);
}

void DiscountPolicy::deactivate() { active = false; }
