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

class Shelf {
public:
    std::string code, section;
    int capacity;
    std::vector<BookCopy> copies;
    bool accessible;
    int freePlaces() const;
    void store(const BookCopy& copy);
    int countAvailable() const;
    std::vector<BookCopy> findByTitle(const std::string& text) const;
};
