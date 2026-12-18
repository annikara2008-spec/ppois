#include "Warehouse.hpp"

#include "WarehouseException.hpp"
#include "CapacityExceededException.hpp"

void Warehouse::validate() const {
    if (name.empty() || !address.isComplete() || capacity <= 0)
        throw WarehouseException("Некорректные данные склада");
}

void Warehouse::addZone(const Zone& zone) {
    if (static_cast<int>(zones.size()) >= capacity)
        throw CapacityExceededException("На складе нет места для зоны");
    zones.push_back(zone);
}

int Warehouse::totalZones() const { return static_cast<int>(zones.size()); }

void Warehouse::stopDeliveries() { acceptingDeliveries = false; }
