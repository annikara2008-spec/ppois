#pragma once

#include <string>

class Address {
public:
    std::string street, city, postalCode, country;
    bool isComplete() const;
    void validate() const;
    std::string format() const;
    bool isInCity(const std::string& value) const;
};
