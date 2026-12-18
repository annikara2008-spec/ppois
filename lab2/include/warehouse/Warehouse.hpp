#pragma once

#include "Address.hpp"
#include "Zone.hpp"
#include <string>
#include <vector>

class Warehouse {
public:
    std::string name;
    Address address;
    std::vector<Zone> zones;
    int capacity = 0;
    bool acceptingDeliveries = false;

    void validate() const;
    void addZone(const Zone& zone);
    int totalZones() const;
    void stopDeliveries();
};
