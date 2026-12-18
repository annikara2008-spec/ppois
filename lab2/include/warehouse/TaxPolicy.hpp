#pragma once

#include <string>

class TaxPolicy {
public:
    std::string region, category;
    double rate = 0.0;
    bool priceIncludesTax = false;
    bool active = false;
    double taxFor(double netAmount) const;
    double grossPrice(double netAmount) const;
    double extractTax(double grossAmount) const;
    bool appliesTo(const std::string& requestedRegion) const;
};
