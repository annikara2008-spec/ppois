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
#include "ReceiptLine.hpp"
#include "GoodsReceipt.hpp"
#include "Customer.hpp"
#include "SalesLine.hpp"
#include "SalesOrder.hpp"
#include "Reservation.hpp"
#include "PickingItem.hpp"
#include "PickingList.hpp"
#include "Package.hpp"
#include "Shipment.hpp"
#include "Invoice.hpp"
#include "InvoiceLine.hpp"
#include "Payment.hpp"
#include "ReturnRequest.hpp"
#include "ReturnItem.hpp"
#include "StockMovement.hpp"
#include "Inventory.hpp"
#include "ReorderRule.hpp"
#include "Employee.hpp"
#include "WorkShift.hpp"
#include "DiscountPolicy.hpp"
#include "TaxPolicy.hpp"
#include "AuditRecord.hpp"
#include "WarehouseReport.hpp"

class WarehouseService {
public:
    WarehouseService();
    const std::vector<BookEdition>& catalog() const;
    const std::vector<BookCopy>& copies() const;
    void addBook(const std::string& title, const std::string& isbnValue,
                 const std::string& authorName, double purchasePrice, int quantity);
    void receiveStock(const std::string& isbnValue, int quantity);
    void sellBook(const std::string& isbnValue);
    std::string reserveBook(const std::string& isbnValue);
    void releaseReservation(const std::string& barcodeValue);
    WarehouseReport generateReport(const std::string& date) const;
private:
    std::vector<BookEdition> catalog_;
    std::vector<BookCopy> copies_;
    int lowStockThreshold_;
    long long nextBarcode_;
    static std::string normalizedIsbn(const std::string& value);
    std::size_t findEdition(const std::string& isbnValue) const;
    BookEdition& editionFor(const std::string& isbnValue);
    BookCopy& copyForBarcode(const std::string& barcodeValue);
    void addCopies(const BookEdition& edition, int quantity);
};
