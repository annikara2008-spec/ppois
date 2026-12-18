#include "Genre.hpp"

#include <algorithm>

namespace {

constexpr double kMinimumDemandScore = 0.0;
constexpr double kMaximumDemandScore = 100.0;
constexpr double kSaleDemandIncrement = 1.0;
constexpr double kReturnDemandDecrement = 0.5;
constexpr double kHighDemandThreshold = 70.0;
constexpr double kMediumDemandThreshold = 30.0;

} // namespace

bool Genre::isSuitableFor(int age) const { return age >= minimumAge && age <= maximumAge; }

void Genre::registerSale() {
    demandScore = std::min(kMaximumDemandScore, demandScore + kSaleDemandIncrement);
}

void Genre::registerReturn() {
    demandScore = std::max(kMinimumDemandScore, demandScore - kReturnDemandDecrement);
}

std::string Genre::popularity() const {
    if (demandScore >= kHighDemandThreshold) return "высокий спрос";
    if (demandScore >= kMediumDemandThreshold) return "средний спрос";
    return "низкий спрос";
}
