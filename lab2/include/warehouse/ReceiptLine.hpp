#pragma once

#include "BookCopy.hpp"
#include <string>

class ReceiptLine {
public:
    BookCopy copy;
    int quantity = 0;
    bool damaged = false, counted = false;
    std::string note;
    bool isAcceptable() const;
    void markCounted();
    void markDamaged(const std::string& reason);
    int acceptedQuantity() const;
};
