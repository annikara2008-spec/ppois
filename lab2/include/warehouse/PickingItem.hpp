#pragma once

#include "BookCopy.hpp"
#include <string>

class PickingItem {
public:
    BookCopy copy;
    bool picked = false, damaged = false;
    std::string pickerNote;
    int attempts = 0;
    void markPicked();
    void reportDamage(const std::string& reason);
    bool isReady() const;
    void reset();
};
