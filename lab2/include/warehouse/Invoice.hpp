#pragma once

#include "SalesOrder.hpp"
#include <string>

class Invoice {
public:
    SalesOrder order;
    std::string number, dueDate, status;
    double amount = 0.0;
    bool overdue = false;
    void calculate();
    bool isPayable() const;
    void markPaid();
    void markOverdue();
};
