#include "TaxPolicy.hpp"

#include <algorithm>

double TaxPolicy::taxFor(double netAmount) const { return active ? std::max(0.0, netAmount) * rate : 0; }

double TaxPolicy::grossPrice(double netAmount) const {
    return priceIncludesTax ? netAmount : netAmount + taxFor(netAmount);
}

double TaxPolicy::extractTax(double grossAmount) const {
    return active && priceIncludesTax && rate >= 0 ? grossAmount * rate / (1 + rate) : 0;
}

bool TaxPolicy::appliesTo(const std::string& requestedRegion) const {
    return active && region == requestedRegion;
}
