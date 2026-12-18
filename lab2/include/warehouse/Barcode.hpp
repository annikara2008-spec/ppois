#pragma once

#include <string>

class Barcode {
public:
    std::string value, shelfCode;
    bool active = false;
    int scanCount = 0;
    bool hasValidValue() const;
    void scan();
    void deactivate();
    void moveTo(const std::string& shelf);
};
