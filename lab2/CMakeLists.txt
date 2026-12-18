cmake_minimum_required(VERSION 3.16)
project(BookWarehouse LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(WAREHOUSE_COVERAGE "Собирать с инструментированием покрытия (gcov)" OFF)
option(WAREHOUSE_STATIC "Статическая линковка исполняемых файлов для релиза" OFF)

add_library(warehouse_domain
    src/WarehouseException.cpp
    src/InvalidIsbnException.cpp
    src/InvalidBarcodeException.cpp
    src/InvalidAddressException.cpp
    src/BookUnavailableException.cpp
    src/CapacityExceededException.cpp
    src/InvalidOrderStateException.cpp
    src/InsufficientStockException.cpp
    src/PaymentDeclinedException.cpp
    src/InvalidReturnException.cpp
    src/SupplierInactiveException.cpp
    src/EmployeeUnavailableException.cpp
    src/InvalidPriceException.cpp
    src/Address.cpp
    src/IsbnCode.cpp
    src/Barcode.cpp
    src/Author.cpp
    src/Publisher.cpp
    src/Genre.cpp
    src/Book.cpp
    src/BookEdition.cpp
    src/BookCopy.cpp
    src/Shelf.cpp
    src/Rack.cpp
    src/Zone.cpp
    src/Warehouse.cpp
    src/Supplier.cpp
    src/PurchaseLine.cpp
    src/PurchaseOrder.cpp
    src/ReceiptLine.cpp
    src/GoodsReceipt.cpp
    src/Customer.cpp
    src/SalesLine.cpp
    src/SalesOrder.cpp
    src/Reservation.cpp
    src/PickingItem.cpp
    src/PickingList.cpp
    src/Package.cpp
    src/Shipment.cpp
    src/Invoice.cpp
    src/InvoiceLine.cpp
    src/Payment.cpp
    src/ReturnRequest.cpp
    src/ReturnItem.cpp
    src/StockMovement.cpp
    src/Inventory.cpp
    src/ReorderRule.cpp
    src/Employee.cpp
    src/WorkShift.cpp
    src/DiscountPolicy.cpp
    src/TaxPolicy.cpp
    src/AuditRecord.cpp
    src/WarehouseReport.cpp
    src/WarehouseService.cpp
)
target_include_directories(warehouse_domain PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/include/warehouse
)

add_executable(warehouse app/main.cpp)
target_link_libraries(warehouse PRIVATE warehouse_domain)

add_executable(warehouse_tests tests/tests.cpp)
target_link_libraries(warehouse_tests PRIVATE warehouse_domain)

enable_testing()
add_test(NAME warehouse_unit_tests COMMAND warehouse_tests)

if(WAREHOUSE_COVERAGE AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(warehouse_domain PRIVATE -O0 --coverage)
    target_compile_options(warehouse_tests PRIVATE -O0 --coverage)
    target_link_options(warehouse PRIVATE --coverage)
    target_link_options(warehouse_tests PRIVATE --coverage)
endif()

if(WAREHOUSE_STATIC AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_link_options(warehouse PRIVATE -static)
endif()
