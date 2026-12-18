#pragma once

#include "PurchaseOrder.hpp"
#include "ReceiptLine.hpp"
#include <string>
#include <vector>

class GoodsReceipt {
public:
    std::string number, receivedAt, status;
    PurchaseOrder purchaseOrder;
    std::vector<ReceiptLine> lines;
    bool inspected = false;
    int acceptedCopies() const;
    void addLine(const ReceiptLine& line);
    void inspect();
    void close();
};
