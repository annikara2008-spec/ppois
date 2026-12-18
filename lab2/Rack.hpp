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

class Rack {
public:
    std::string code, aisle;
    std::vector<Shelf> shelves;
    int maximumShelves;
    bool accessible;
    void addShelf(const Shelf& shelf);
    int totalCopies() const;
    bool containsShelf(const std::string& shelfCode) const;
    void closeAccess();
};
