#pragma once

#include "Address.hpp"
#include <string>

class Publisher {
public:
    std::string name;
    Address address;
    int foundedYear = 0;
    bool active = false;
    bool canPublish() const;
    int yearsOperating(int year) const;
    void close();
    void validateForOrder() const;
};
