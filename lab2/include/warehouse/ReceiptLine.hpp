#pragma once

#include "warehouse_common.hpp"
#include "WarehouseException.hpp"
#include "InvalidIsbnException.hpp"
#include "InvalidBarcodeException.hpp"
#include "InvalidAddressException.hpp"
#include "BookUnavailableException.hpp"
#include "CapacityExceededException.hpp"
#include "InvalidOrderStateException.hpp"
#include "InsufficientStockException.hpp"
#include "PaymentDeclinedException.hpp"
#include "InvalidReturnException.hpp"
#include "SupplierInactiveException.hpp"
#include "EmployeeUnavailableException.hpp"
#include "InvalidPriceException.hpp"
#include "Address.hpp"
#include "IsbnCode.hpp"
#include "Barcode.hpp"
#include "Author.hpp"
#include "Publisher.hpp"
#include "Genre.hpp"
#include "Book.hpp"
#include "BookEdition.hpp"
#include "BookCopy.hpp"
#include "Shelf.hpp"
#include "Rack.hpp"
#include "Zone.hpp"
#include "Warehouse.hpp"
#include "Supplier.hpp"
#include "PurchaseLine.hpp"
#include "PurchaseOrder.hpp"

class ReceiptLine {
public:
    BookCopy copy;
    int quantity;
    bool damaged, counted;
    std::string note;
    bool isAcceptable() const;
    void markCounted();
    void markDamaged(const std::string& reason);
    int acceptedQuantity() const;
};
