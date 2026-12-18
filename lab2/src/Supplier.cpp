#include "Supplier.hpp"

bool Supplier::isReliable() const { return active && rating >= 3.0 && leadDays >= 0; }

void Supplier::rate(double value) {
        if (value < 1 || value > 5) throw WarehouseException("Рейтинг поставщика должен быть от 1 до 5");
        rating = (rating + value) / 2.0;
    }

int Supplier::estimatedArrivalDay(int orderDay) const { return orderDay + leadDays; }

void Supplier::validateForPurchase() const {
        if (!active) throw SupplierInactiveException("Поставщик неактивен: " + name);
    }
