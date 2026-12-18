#pragma once

#include "Customer.hpp"
#include "Package.hpp"
#include <string>
#include <vector>

class Shipment {
public:
    std::string number, carrier, trackingNumber, status;
    Customer recipient;
    std::vector<Package> packages;
    std::string dispatchedAt;
    double totalWeight() const;
    void addPackage(const Package& package);
    void dispatch();
    void markDelivered();
};
