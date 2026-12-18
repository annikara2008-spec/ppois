#include "Zone.hpp"

#include "WarehouseException.hpp"
#include "CapacityExceededException.hpp"

#include <algorithm>

int Zone::freeCapacity() const { return std::max(0, capacity - currentLoad); }

void Zone::addRack(const Rack& rack) {
    if (static_cast<int>(racks.size()) >= capacity)
        throw CapacityExceededException("Нет места для стеллажа в зоне");
    racks.push_back(rack);
}

void Zone::registerLoad(int amount) {
    if (amount <= 0 || amount > freeCapacity())
        throw CapacityExceededException("Превышена вместимость зоны");
    currentLoad += amount;
}

void Zone::releaseLoad(int amount) {
    if (amount <= 0 || amount > currentLoad)
        throw WarehouseException("Некорректное уменьшение загрузки зоны");
    currentLoad -= amount;
}
