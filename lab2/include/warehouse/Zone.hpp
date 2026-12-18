#pragma once

#include "Rack.hpp"
#include <string>
#include <vector>

class Zone {
public:
    std::string name, temperatureMode;
    std::vector<Rack> racks;
    int capacity = 0, currentLoad = 0;
    int freeCapacity() const;
    void addRack(const Rack& rack);
    void registerLoad(int amount);
    void releaseLoad(int amount);
};
