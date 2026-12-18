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

class Genre {
public:
    std::string name;
    int minimumAge, maximumAge;
    double demandScore;
    bool isSuitableFor(int age) const;
    void registerSale();
    void registerReturn();
    std::string popularity() const;
};
