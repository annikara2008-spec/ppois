#include "Package.hpp"

#include "CapacityExceededException.hpp"
#include "InvalidOrderStateException.hpp"

bool Package::canFit(double addedWeight) const {
    return addedWeight >= 0 && weight + addedWeight <= maximumWeight;
}

void Package::addCopy(const BookCopy& copy, double copyWeight) {
    if (sealed) throw InvalidOrderStateException("Упаковка уже запечатана");
    if (!canFit(copyWeight)) throw CapacityExceededException("Превышен допустимый вес упаковки");
    copies.push_back(copy);
    weight += copyWeight;
}

void Package::seal() {
    if (copies.empty()) throw InvalidOrderStateException("Нельзя запечатать пустую упаковку");
    sealed = true;
}

int Package::itemCount() const { return static_cast<int>(copies.size()); }
