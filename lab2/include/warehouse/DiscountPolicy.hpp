#pragma once

#include <string>

class DiscountPolicy {
public:
    std::string code, description;
    double percentage = 0.0, maximumDiscount = 0.0;
    double minimumOrder = 0.0;
    bool active = false;
    bool appliesTo(double orderTotal) const;
    double discountFor(double orderTotal) const;
    double finalPrice(double orderTotal) const;
    void deactivate();
};
