#pragma once

#include "Customer.hpp"
#include "SalesLine.hpp"
#include <string>
#include <vector>

class SalesOrder {
public:
    std::string number, status, createdAt;
    Customer customer;
    std::vector<SalesLine> lines;
    bool priority = false;
    double total() const;
    void addLine(const SalesLine& line);
    void confirm();
    void cancel();
};
