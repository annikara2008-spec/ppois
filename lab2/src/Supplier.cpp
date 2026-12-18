#include "Supplier.hpp"

#include "WarehouseException.hpp"
#include "SupplierInactiveException.hpp"

namespace {

constexpr double kReliableRating = 3.0;
constexpr double kMinimumRating = 1.0;
constexpr double kMaximumRating = 5.0;
constexpr double kRatingAverageDivisor = 2.0;

} // namespace

bool Supplier::isReliable() const { return active && rating >= kReliableRating && leadDays >= 0; }

void Supplier::rate(double value) {
    if (value < kMinimumRating || value > kMaximumRating)
        throw WarehouseException("Рейтинг поставщика должен быть от 1 до 5");
    rating = (rating + value) / kRatingAverageDivisor;
}

int Supplier::estimatedArrivalDay(int orderDay) const { return orderDay + leadDays; }

void Supplier::validateForPurchase() const {
    if (!active) throw SupplierInactiveException("Поставщик неактивен: " + name);
}
