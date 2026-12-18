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

class TaxPolicy {
public:
    std::string region, category;
    double rate;
    bool priceIncludesTax;
    bool active;
    double taxFor(double netAmount) const;
    double grossPrice(double netAmount) const;
    double extractTax(double grossAmount) const;
    bool appliesTo(const std::string& requestedRegion) const;
};
