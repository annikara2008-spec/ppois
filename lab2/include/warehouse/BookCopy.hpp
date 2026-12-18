#pragma once

#include "Barcode.hpp"
#include "BookEdition.hpp"
#include <string>

class BookCopy {
public:
    BookEdition edition;
    Barcode barcode;
    std::string status, location;
    bool reserved = false;
    std::string isbnDigits() const;
    bool isAvailable() const;
    void reserve();
    void releaseReservation();
    void sell();
};
