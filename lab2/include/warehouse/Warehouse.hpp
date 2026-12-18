#pragma once

#include "warehouse_common.hpp"
#include "WarehouseException.hpp"
#include "Address.hpp"
#include "Zone.hpp"

class Warehouse {
public:
    std::string name;
    Address address;
    std::vector<Zone> zones;
    int capacity;
    bool acceptingDeliveries;

    void validate() const;
    void addZone(const Zone& zone);
    int totalZones() const;
    void stopDeliveries();
};
