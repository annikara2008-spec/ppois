#pragma once

#include "BookEdition.hpp"
#include "Customer.hpp"
#include <string>

class Reservation {
public:
    std::string number, expiresAt, status;
    Customer customer;
    BookEdition edition;
    int quantity = 0;
    bool hasExpired(const std::string& now) const;
    void fulfill();
    void cancel();
    bool covers(int requested) const;
};
