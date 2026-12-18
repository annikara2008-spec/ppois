#include "DiscountPolicy.hpp"

bool DiscountPolicy::appliesTo(double orderTotal) const { return active && orderTotal >= minimumOrder; }

double DiscountPolicy::discountFor(double orderTotal) const {
        if (!appliesTo(orderTotal)) return 0;
        return std::min(orderTotal * percentage, maximumDiscount);
    }

double DiscountPolicy::finalPrice(double orderTotal) const { return std::max(0.0, orderTotal - discountFor(orderTotal)); }

void DiscountPolicy::deactivate() { active = false; }
