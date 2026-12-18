#include "Shipment.hpp"

#include "StatusCodes.hpp"
#include "InvalidOrderStateException.hpp"

double Shipment::totalWeight() const {
    double total = 0;
    for (const auto& package : packages) total += package.weight;
    return total;
}

void Shipment::addPackage(const Package& package) {
    if (status != kStatusDraft || !package.sealed)
        throw InvalidOrderStateException("Добавьте запечатанную упаковку в черновик");
    packages.push_back(package);
}

void Shipment::dispatch() {
    if (packages.empty() || trackingNumber.empty())
        throw InvalidOrderStateException("Не хватает данных для отправки");
    status = kStatusDispatched;
}

void Shipment::markDelivered() {
    if (status != kStatusDispatched)
        throw InvalidOrderStateException("Отправление еще не передано перевозчику");
    status = kStatusDelivered;
}
