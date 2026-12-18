#include "warehouse/BookWarehouse.hpp"

#include <functional>
#include <iostream>
#include <string>

namespace {

int passed = 0;
int failed = 0;

void check(const std::string& name, bool condition) {
    if (condition) {
        ++passed;
    } else {
        ++failed;
        std::cerr << "FAIL: " << name << '\n';
    }
}

template <typename Exception, typename Action>
void throws(const std::string& name, Action action) {
    try {
        action();
        check(name, false);
    } catch (const Exception&) {
        check(name, true);
    } catch (...) {
        check(name, false);
    }
}

Address address() {
    return {"Книжная, 1", "Москва", "101000", "Россия"};
}

IsbnCode isbn() {
    return {"978-5-00000-000-7", "978", true, false};
}

Book book() {
    Address place = address();
    Author writer{"Иван Авторов", "Россия", 1980, 2};
    Publisher press{"Литера", place, 1990, true};
    Genre category{"Фантастика", 12, 100, 40};
    return {"Звездный архив", isbn(), writer, press, category, 320, true};
}

BookEdition edition(int stock = 5) {
    return {book(), 2025, 1, 320, 420, stock};
}

BookCopy copy() {
    Barcode code{"4601234567890", "A-01", true, 0};
    return {edition(), code, "available", "A-01", false};
}

SalesLine salesLine() {
    return {copy(), 2, 100, 0.1, 0.2};
}

void testAddress() {
    Address value = address();
    check("address complete", value.isComplete());
    value.validate();
    check("address format", value.format() == "Книжная, 1, Москва, 101000, Россия");
    check("address city match", value.isInCity("Москва"));
    check("address city mismatch", !value.isInCity("Казань"));
    Address incomplete{};
    check("address incomplete", !incomplete.isComplete());
    throws<InvalidAddressException>("address validation error", [&] { incomplete.validate(); });
    throws<InvalidAddressException>("address format error", [&] { incomplete.format(); });
}

void testIsbn() {
    IsbnCode value = isbn();
    check("isbn digits", value.digitsOnly() == "9785000000007");
    check("isbn valid", value.isValid());
    value.validate();
    check("isbn formatted", value.formatted() == "9785000000007");
    IsbnCode bad{"9785000000002", "", false, false};
    check("isbn invalid checksum", !bad.isValid());
    bad.value = "978-abc";
    check("isbn invalid length", !bad.isValid());
    throws<InvalidIsbnException>("isbn validation error", [&] { bad.validate(); });
    throws<InvalidIsbnException>("isbn formatting error", [&] { bad.formatted(); });
}

void testBarcode() {
    Barcode code{"4601234567890", "A-01", true, 0};
    check("barcode valid", code.hasValidValue());
    code.scan();
    check("barcode scan count", code.scanCount == 1);
    code.moveTo("B-02");
    check("barcode moved", code.shelfCode == "B-02");
    throws<InvalidBarcodeException>("barcode empty shelf", [&] { code.moveTo(""); });
    code.deactivate();
    throws<InvalidBarcodeException>("barcode inactive scan", [&] { code.scan(); });
    Barcode invalid{"ABC", "", true, 0};
    check("barcode invalid value", !invalid.hasValidValue());
    throws<InvalidBarcodeException>("barcode invalid scan", [&] { invalid.scan(); });
}

void testAuthorPublisherGenreBook() {
    Author writer{"Иван Авторов", "Россия", 1980, 0};
    check("author named", writer.isNamed());
    check("author alive year", writer.isAliveIn(2025));
    check("author before birth", !writer.isAliveIn(1979));
    writer.recordPublication();
    check("author publication recorded", writer.publishedBooks == 1);
    check("author display", writer.displayName() == "Иван Авторов (Россия)");
    writer.nationality.clear();
    check("author display without nationality", writer.displayName() == "Иван Авторов");
    Author unnamed{"", "", 0, 0};
    check("author unnamed", !unnamed.isNamed());
    check("author unknown year", !unnamed.isAliveIn(2025));
    throws<WarehouseException>("unnamed publication", [&] { unnamed.recordPublication(); });

    Publisher press{"Литера", address(), 1990, true};
    check("publisher can publish", press.canPublish());
    check("publisher operating years", press.yearsOperating(2025) == 35);
    check("publisher future founded", press.yearsOperating(1980) == 0);
    press.validateForOrder();
    press.close();
    check("publisher closed", !press.canPublish());
    throws<SupplierInactiveException>("closed publisher order", [&] { press.validateForOrder(); });
    Publisher incomplete{"", {}, 0, false};
    check("publisher incomplete", !incomplete.canPublish());

    Genre genre{"Детектив", 16, 100, 99.5};
    check("genre age accepted", genre.isSuitableFor(20));
    check("genre age rejected", !genre.isSuitableFor(10));
    genre.registerSale();
    check("genre demand upper bound", genre.demandScore == 100);
    check("genre high demand", genre.popularity() == "высокий спрос");
    genre.demandScore = 30;
    check("genre medium demand", genre.popularity() == "средний спрос");
    genre.demandScore = 0.2;
    genre.registerReturn();
    check("genre demand lower bound", genre.demandScore == 0);
    check("genre low demand", genre.popularity() == "низкий спрос");

    Book item = book();
    check("book catalog ready", item.isCatalogReady());
    item.validateForSale();
    check("book title search hit", item.titleContains("архив"));
    check("book title search miss", !item.titleContains("море"));
    item.retire();
    check("book retired", !item.active);
    throws<BookUnavailableException>("retired book sale", [&] { item.validateForSale(); });
    item.active = true;
    item.pageCount = 0;
    check("book catalog incomplete", !item.isCatalogReady());
}

void testEditionCopyShelf() {
    BookEdition item = edition(5);
    check("edition inventory value", item.inventoryValue() == 2100);
    check("edition needs restock", item.needsRestock(6));
    check("edition stock sufficient", !item.needsRestock(5));
    item.receive(2);
    check("edition received", item.stock == 7);
    throws<InsufficientStockException>("edition zero receipt", [&] { item.receive(0); });
    item.removeFromStock(3);
    check("edition removed", item.stock == 4);
    throws<InsufficientStockException>("edition oversell", [&] { item.removeFromStock(5); });

    BookCopy itemCopy = copy();
    check("copy available", itemCopy.isAvailable());
    itemCopy.reserve();
    check("copy reserved unavailable", !itemCopy.isAvailable());
    itemCopy.releaseReservation();
    itemCopy.sell();
    check("copy sold state", itemCopy.status == "sold");
    check("copy sale reduces edition", itemCopy.edition.stock == 4);
    throws<BookUnavailableException>("copy sold twice", [&] { itemCopy.sell(); });
    throws<InvalidOrderStateException>("copy release without reserve", [&] {
        itemCopy.releaseReservation();
    });
    BookCopy unavailable = copy();
    unavailable.status = "sold";
    throws<BookUnavailableException>("copy reserve unavailable", [&] { unavailable.reserve(); });

    Shelf shelf{"A-01", "Фантастика", 2, {}, true};
    check("shelf free capacity", shelf.freePlaces() == 2);
    shelf.store(copy());
    check("shelf available count", shelf.countAvailable() == 1);
    check("shelf title search", shelf.findByTitle("Звездный").size() == 1);
    check("shelf search miss", shelf.findByTitle("Детектив").empty());
    shelf.store(copy());
    check("shelf full", shelf.freePlaces() == 0);
    throws<CapacityExceededException>("shelf capacity error", [&] { shelf.store(copy()); });
    Shelf blocked{"B-01", "", 1, {}, false};
    throws<WarehouseException>("inaccessible shelf", [&] { blocked.store(copy()); });
    check("shelf count empty", blocked.countAvailable() == 0);
}

void testRackZoneWarehouse() {
    Rack rack{"R-1", "1", {}, 1, true};
    Shelf shelf{"S-1", "", 2, {}, true};
    rack.addShelf(shelf);
    check("rack total copies", rack.totalCopies() == 0);
    check("rack has shelf", rack.containsShelf("S-1"));
    check("rack missing shelf", !rack.containsShelf("S-2"));
    throws<CapacityExceededException>("rack full", [&] { rack.addShelf(shelf); });
    rack.closeAccess();
    throws<WarehouseException>("rack inaccessible", [&] { rack.addShelf(shelf); });

    Zone zone{"A", {}, {}, 2, 0};
    check("zone free capacity", zone.freeCapacity() == 2);
    zone.addRack(rack);
    zone.addRack(rack);
    zone.registerLoad(2);
    check("zone full", zone.freeCapacity() == 0);
    throws<CapacityExceededException>("zone load overflow", [&] { zone.registerLoad(1); });
    throws<CapacityExceededException>("zone rack overflow", [&] { zone.addRack(rack); });
    zone.releaseLoad(2);
    check("zone load released", zone.currentLoad == 0);
    throws<WarehouseException>("zone invalid release", [&] { zone.releaseLoad(1); });

    Warehouse depot{"Книжный склад", address(), {}, 1, true};
    depot.validate();
    depot.addZone(zone);
    check("warehouse zone count", depot.totalZones() == 1);
    throws<CapacityExceededException>("warehouse full", [&] { depot.addZone(zone); });
    depot.stopDeliveries();
    check("warehouse stops deliveries", !depot.acceptingDeliveries);
    Warehouse invalid{"", {}, {}, 0, true};
    throws<WarehouseException>("warehouse invalid data", [&] { invalid.validate(); });
}

void testSupplierPurchaseReceipt() {
    Supplier supplier{"КнигиОпт", "123", address(), 4, 3, true};
    check("supplier reliable", supplier.isReliable());
    check("supplier arrival date", supplier.estimatedArrivalDay(10) == 13);
    supplier.rate(2);
    check("supplier rating updated", supplier.rating == 3);
    throws<WarehouseException>("supplier invalid rating", [&] { supplier.rate(6); });
    supplier.validateForPurchase();
    supplier.active = false;
    check("supplier inactive", !supplier.isReliable());
    throws<SupplierInactiveException>("inactive supplier order", [&] { supplier.validateForPurchase(); });

    PurchaseLine line{edition(0), 5, 0, 400, true};
    check("purchase line total", line.lineTotal() == 2000);
    check("purchase line remaining", line.remainingQuantity() == 5);
    line.receive(2);
    check("purchase line received", line.receivedQuantity == 2);
    check("purchase line balance", line.remainingQuantity() == 3);
    throws<InsufficientStockException>("purchase line overreceipt", [&] { line.receive(4); });
    line.rejectQuality();
    check("purchase line quality rejected", !line.qualityApproved);

    PurchaseOrder order{"PO-1", "draft", "today", supplier, {}, false};
    check("empty purchase total", order.totalCost() == 0);
    order.supplier.active = true;
    order.addLine(line);
    check("purchase total", order.totalCost() == 2000);
    throws<InvalidPriceException>("invalid purchase line", [&] {
        PurchaseLine bad{edition(), 0, 0, -1, true};
        order.addLine(bad);
    });
    order.submit();
    check("purchase submitted", order.status == "submitted");
    check("purchase not fully received", !order.isFullyReceived());
    order.lines[0].receivedQuantity = order.lines[0].quantity;
    check("purchase fully received", order.isFullyReceived());
    throws<InvalidOrderStateException>("purchase edit after submit", [&] { order.addLine(line); });
    supplier.active = true;
    PurchaseOrder empty{"PO-2", "draft", "", supplier, {}, false};
    throws<InvalidOrderStateException>("empty purchase submit", [&] { empty.submit(); });

    ReceiptLine receiptLine{copy(), 2, false, false, ""};
    check("receipt line acceptable", receiptLine.isAcceptable());
    check("receipt line uncounted", receiptLine.acceptedQuantity() == 0);
    receiptLine.markCounted();
    check("receipt line counted", receiptLine.acceptedQuantity() == 2);
    receiptLine.markDamaged("Порвана обложка");
    check("receipt line damaged", !receiptLine.isAcceptable());
    check("damaged receipt excluded", receiptLine.acceptedQuantity() == 0);

    GoodsReceipt receipt{"GR-1", "today", "open", order, {}, false};
    receipt.addLine(receiptLine);
    check("receipt accepted copies before inspection", receipt.acceptedCopies() == 0);
    throws<InvalidOrderStateException>("receipt close before inspection", [&] { receipt.close(); });
    receipt.inspect();
    check("receipt inspected", receipt.inspected);
    receipt.close();
    check("receipt closed", receipt.status == "closed");
    throws<InvalidOrderStateException>("receipt add after close", [&] { receipt.addLine(receiptLine); });
}

void testCustomerSalesReservation() {
    Customer customer{"Покупатель", "a@example.com", "", address(), 20, 1000};
    check("customer contact", customer.hasContact());
    customer.earnPoints(350);
    check("customer earns points", customer.loyaltyPoints == 23);
    check("customer can spend", customer.canSpend(1000));
    check("customer cannot overspend", !customer.canSpend(1001));
    customer.redeemPoints(3);
    check("customer points redeemed", customer.loyaltyPoints == 20);
    throws<WarehouseException>("customer insufficient points", [&] { customer.redeemPoints(21); });
    Customer noContact{"", "", "", {}, 0, 0};
    check("customer missing contact", !noContact.hasContact());

    SalesLine line = salesLine();
    check("sales subtotal", line.subtotal() == 200);
    check("sales discount", line.discountAmount() == 20);
    check("sales total with tax", line.totalWithTax() == 216);
    line.validate();
    SalesLine invalid = line;
    invalid.discountRate = 2;
    throws<InvalidPriceException>("invalid sales line", [&] { invalid.validate(); });

    SalesOrder order{"SO-1", "draft", "today", customer, {}, false};
    check("empty sales order total", order.total() == 0);
    order.addLine(line);
    check("sales order total", order.total() == 216);
    order.confirm();
    check("sales order confirmed", order.status == "confirmed");
    throws<InvalidOrderStateException>("sales order edit after confirm", [&] { order.addLine(line); });
    order.cancel();
    check("sales order cancelled", order.status == "cancelled");
    throws<InvalidOrderStateException>("sales order cancel twice", [&] { order.cancel(); });
    SalesOrder empty{"SO-2", "draft", "", customer, {}, false};
    throws<InvalidOrderStateException>("empty sales confirm", [&] { empty.confirm(); });

    Reservation reservation{"RS-1", "2026-12-20", "active", customer, edition(), 2};
    check("reservation covers quantity", reservation.covers(1));
    check("reservation insufficient quantity", !reservation.covers(3));
    check("reservation expiry", reservation.hasExpired("2026-12-21"));
    check("reservation not expired", !reservation.hasExpired("2026-12-18"));
    reservation.fulfill();
    check("reservation fulfilled", reservation.status == "fulfilled");
    throws<InvalidOrderStateException>("reservation fulfill twice", [&] { reservation.fulfill(); });
    Reservation cancelled{"RS-2", "2026-12-20", "active", customer, edition(), 1};
    cancelled.cancel();
    check("reservation cancelled", cancelled.status == "cancelled");
}

void testPickingPackageShipment() {
    PickingItem item{copy(), false, false, "", 0};
    item.markPicked();
    check("picking item ready", item.isReady());
    item.reset();
    check("picking reset", !item.isReady());
    item.reportDamage("Повреждена");
    check("picking damage", item.damaged && !item.isReady());
    throws<BookUnavailableException>("pick damaged copy", [&] { item.markPicked(); });

    SalesOrder order{"SO-1", "confirmed", "", {}, {salesLine()}, false};
    PickingList list{order, {}, "Сборщик", "open", 1};
    check("empty picking remaining", list.remainingItems() == 0);
    check("empty picking cannot complete", !list.complete());
    PickingItem picked{copy(), true, false, "", 1};
    list.addItem(picked);
    check("picking remaining after add", list.remainingItems() == 0);
    check("picking complete", list.complete());
    check("picking completed status", list.status == "completed");
    throws<InvalidOrderStateException>("add after picking complete", [&] { list.addItem(picked); });
    list.escalate();
    check("picking escalated", list.priority == 2);

    Package package{"box", "LBL-1", {}, 0, 5, false};
    check("package can fit", package.canFit(3));
    check("package rejects excess weight", !package.canFit(6));
    package.addCopy(copy(), 2);
    check("package item count", package.itemCount() == 1);
    package.seal();
    check("package sealed", package.sealed);
    throws<InvalidOrderStateException>("add to sealed package", [&] { package.addCopy(copy(), 1); });
    Package empty{"box", "", {}, 0, 5, false};
    throws<InvalidOrderStateException>("seal empty package", [&] { empty.seal(); });
    Package heavy{"box", "", {}, 4, 5, false};
    throws<CapacityExceededException>("package overweight", [&] { heavy.addCopy(copy(), 2); });

    Customer recipient{"Получатель", "r@example.com", "", address(), 0, 0};
    Shipment shipment{"SH-1", "Курьер", "TRACK-1", "draft", recipient, {}, ""};
    check("empty shipment weight", shipment.totalWeight() == 0);
    shipment.addPackage(package);
    check("shipment weight", shipment.totalWeight() == 2);
    throws<InvalidOrderStateException>("shipment dispatch without tracking", [&] {
        Shipment missing{"SH-2", "Курьер", "", "draft", recipient, {package}, ""};
        missing.dispatch();
    });
    shipment.dispatch();
    check("shipment dispatched", shipment.status == "dispatched");
    shipment.markDelivered();
    check("shipment delivered", shipment.status == "delivered");
    throws<InvalidOrderStateException>("shipment delivered twice", [&] { shipment.markDelivered(); });
}

void testInvoicePaymentReturns() {
    SalesOrder order{"SO-1", "confirmed", "", {}, {salesLine()}, false};
    Invoice invoice{order, "INV-1", "2026-12-30", "new", 0, false};
    invoice.calculate();
    check("invoice calculated", invoice.amount == 216);
    check("invoice payable", invoice.isPayable());
    invoice.markOverdue();
    check("invoice overdue", invoice.overdue);
    invoice.markPaid();
    check("invoice paid", invoice.status == "paid" && !invoice.overdue);
    throws<InvalidOrderStateException>("invoice paid twice", [&] { invoice.markPaid(); });

    InvoiceLine line{salesLine(), "Книга", "BOOK", 1, 0, 0};
    line.calculateAmounts();
    check("invoice line gross", line.grossAmount() == 216);
    check("invoice line numbered", line.hasValidNumber());
    line.applyTaxRate(0.1);
    check("invoice line tax applied", line.taxAmount == 18);
    line.lineNumber = 0;
    check("invoice line invalid number", !line.hasValidNumber());
    throws<InvalidPriceException>("negative invoice tax", [&] { line.applyTaxRate(-1); });

    Invoice payable{order, "INV-2", "", "new", 216, false};
    Payment payment{payable, 250, "cash", "today", "TX-1", false};
    check("payment covers invoice", payment.coversInvoice());
    payment.authorize();
    check("payment authorized", payment.authorized);
    check("payment change", payment.changeDue() == 34);
    payment.capture();
    check("payment captured", payment.invoice.status == "paid");
    Payment shortPayment{payable, 1, "card", "", "", false};
    check("short payment insufficient", !shortPayment.coversInvoice());
    throws<PaymentDeclinedException>("short payment declined", [&] { shortPayment.authorize(); });
    throws<PaymentDeclinedException>("uncaptured payment", [&] { shortPayment.capture(); });

    ReturnRequest request{{"Покупатель", "", "", {}, 0, 0}, "RR-1", "лишняя книга",
                          "new", 5, true};
    check("return within window", request.isWithinReturnWindow(14));
    check("return outside window", !request.isWithinReturnWindow(2));
    check("return open", request.isOpen());
    request.approve(14);
    check("return approved", request.status == "approved");
    throws<InvalidReturnException>("return approval outside window", [&] {
        ReturnRequest late{{}, "RR-2", "", "new", 30, true};
        late.approve(14);
    });
    ReturnRequest noReceipt{{}, "RR-3", "", "new", 1, false};
    throws<InvalidReturnException>("return without receipt", [&] { noReceipt.approve(14); });
    request.reject("решение изменено");
    check("return rejected", request.status == "rejected: решение изменено");
    check("closed return", !request.isOpen());

    ReturnItem returned{copy(), "лишняя книга", "", 0, false};
    check("return item not resalable", !returned.isResalable());
    returned.inspect("good");
    check("return item accepted", returned.accepted && returned.isResalable());
    returned.calculateRefund(100);
    check("return refund", returned.refundAmount == 100);
    returned.restock();
    check("returned copy restocked", returned.copy.status == "available");
    ReturnItem rejected{copy(), "", "damaged", 0, false};
    rejected.inspect("damaged");
    throws<InvalidReturnException>("rejected item refund", [&] { rejected.calculateRefund(10); });
    throws<InvalidReturnException>("rejected item restock", [&] { rejected.restock(); });
}

void testMovementInventoryReorder() {
    StockMovement movement{copy(), "unknown", "A", "B", "today", 1};
    check("movement balanced", movement.isBalanced());
    movement.transfer("C");
    check("movement transfer", movement.copy.location == "C" && movement.movementType == "transfer");
    throws<WarehouseException>("movement invalid quantity", [&] {
        StockMovement invalid{copy(), "", "A", "A", "", 0};
        invalid.transfer("B");
    });
    movement.markAsReceipt();
    check("movement receipt type", movement.movementType == "receipt");
    movement.markAsSale();
    check("movement sale type", movement.movementType == "sale");

    Inventory inventory{{copy()}, 3, "Склад", "", false};
    check("inventory available copies", inventory.availableCopies() == 1);
    inventory.addCopy(copy());
    check("inventory copy added", inventory.copies.size() == 2);
    BookCopy sold = copy();
    sold.status = "sold";
    throws<BookUnavailableException>("inventory rejects sold copy", [&] { inventory.addCopy(sold); });
    check("inventory below threshold", inventory.isBelowThreshold());
    inventory.startCount();
    check("inventory count started", inventory.countInProgress);
    throws<WarehouseException>("inventory duplicate count", [&] { inventory.startCount(); });
    inventory.finishCount("today");
    check("inventory count finished", !inventory.countInProgress && inventory.lastCountedAt == "today");
    throws<WarehouseException>("inventory finish without count", [&] { inventory.finishCount(""); });

    ReorderRule rule{edition(2), 3, 10, 4, true};
    check("reorder required", rule.shouldReorder());
    check("reorder quantity", rule.quantityToOrder() == 8);
    check("reorder buffer", rule.expectedBuffer() == 12);
    rule.disable();
    check("reorder disabled", !rule.shouldReorder());
    ReorderRule stocked{edition(12), 3, 10, 4, true};
    check("no reorder quantity when stock above target", stocked.quantityToOrder() == 0);
}

void testEmployeePoliciesAuditReport() {
    Employee employee{"Складовщик", "приемка", "E-1", 500, true, 0};
    check("employee can work", employee.canWork());
    check("employee pay", employee.payForHours(4) == 2000);
    throws<EmployeeUnavailableException>("employee negative hours", [&] { employee.payForHours(-1); });
    employee.recordTask();
    check("employee task recorded", employee.completedTasks == 1);
    employee.deactivate();
    check("employee deactivated", !employee.canWork());
    throws<EmployeeUnavailableException>("inactive employee pay", [&] { employee.payForHours(1); });
    Employee invalid{"", "", "", 0, true, 0};
    check("invalid employee", !invalid.canWork());

    WorkShift shift{Employee{"Работник", "", "E-2", 300, true, 0},
                    "today", "сборка", "planned", 22, 2};
    check("overnight shift duration", shift.durationHours() == 4);
    WorkShift overlap{shift.employee, "today", "приемка", "", 23, 1};
    check("shifts overlap", shift.overlaps(overlap));
    WorkShift different{shift.employee, "tomorrow", "", "", 23, 1};
    check("shifts do not overlap", !shift.overlaps(different));
    shift.validate();
    check("shift labor cost", shift.laborCost() == 1200);
    WorkShift invalidShift{invalid, "", "", "", -1, 24};
    throws<EmployeeUnavailableException>("invalid shift", [&] { invalidShift.validate(); });

    DiscountPolicy discount{"SALE", "Скидка", 0.1, 50, 100, true};
    check("discount applies", discount.appliesTo(200));
    check("discount amount capped", discount.discountFor(1000) == 50);
    check("discount final price", discount.finalPrice(200) == 180);
    check("discount minimum not met", !discount.appliesTo(50));
    check("no discount below minimum", discount.discountFor(50) == 0);
    discount.deactivate();
    check("discount deactivated", !discount.appliesTo(200));

    TaxPolicy tax{"RU", "books", 0.2, false, true};
    check("tax amount", tax.taxFor(100) == 20);
    check("gross with tax", tax.grossPrice(100) == 120);
    check("tax region match", tax.appliesTo("RU"));
    check("tax region mismatch", !tax.appliesTo("US"));
    tax.priceIncludesTax = true;
    check("tax extracted", tax.extractTax(120) == 20);
    tax.active = false;
    check("inactive tax", tax.taxFor(100) == 0);
    check("inactive tax extraction", tax.extractTax(120) == 0);

    AuditRecord audit{employee, "stock count", "A-01", "today", "routine", false};
    check("audit complete", audit.isComplete());
    check("audit summary", audit.summary() == "Складовщик: stock count -> A-01");
    audit.markCritical();
    check("audit critical", audit.critical);
    check("audit actor match", audit.belongsTo("E-1"));
    check("audit actor mismatch", !audit.belongsTo("E-2"));
    AuditRecord incomplete{employee, "", "", "", "", false};
    check("audit incomplete", !incomplete.isComplete());

    Inventory inventory{{copy()}, 2, "Склад", "today", false};
    WarehouseReport report{inventory, "today", "Склад", 0, 0, false};
    check("report draft status", report.status() == "черновик");
    report.refreshCounts();
    check("report count refresh", report.totalTitles == 1 && report.lowStockTitles == 1);
    check("report stock value", report.stockValue() == 420);
    report.finalize();
    check("report finalized", report.finalized && report.status() == "готов");
    WarehouseReport invalidReport{inventory, "", "", 0, 0, false};
    throws<WarehouseException>("report missing date", [&] { invalidReport.finalize(); });
}

void testWarehouseService() {
    WarehouseService service;
    check("service starts empty", service.catalog().empty() && service.copies().empty());
    service.addBook("Книга", "9785000000007", "Автор", 100, 2);
    check("service added catalog entry", service.catalog().size() == 1);
    check("service added copies", service.copies().size() == 2);
    throws<WarehouseException>("service duplicate ISBN", [&] {
        service.addBook("Дубликат", "978-5-00000-000-7", "Автор", 100, 1);
    });
    throws<InvalidIsbnException>("service invalid ISBN", [&] {
        service.addBook("Плохая книга", "9785000000002", "Автор", 100, 1);
    });
    throws<WarehouseException>("service invalid book data", [&] {
        service.addBook("", "9785000000007", "Автор", 100, 1);
    });
    service.receiveStock("9785000000007", 3);
    check("service receives copies", service.catalog()[0].stock == 5 && service.copies().size() == 5);
    throws<InsufficientStockException>("service invalid receipt quantity", [&] {
        service.receiveStock("9785000000007", 0);
    });
    throws<WarehouseException>("service missing edition", [&] {
        service.receiveStock("9785000000014", 1);
    });
    const std::string reservedBarcode = service.reserveBook("9785000000007");
    check("service reserves copy", !service.copies()[0].isAvailable());
    service.releaseReservation(reservedBarcode);
    check("service releases reservation", service.copies()[0].isAvailable());
    throws<InvalidOrderStateException>("service release without reservation", [&] {
        service.releaseReservation(reservedBarcode);
    });
    service.sellBook("9785000000007");
    check("service sells copy", service.catalog()[0].stock == 4);
    const int remainingCopies = service.catalog()[0].stock;
    throws<InvalidBarcodeException>("service unknown barcode", [&] {
        service.releaseReservation("missing");
    });
    WarehouseReport report = service.generateReport("today");
    check("service generated report", report.finalized && report.totalTitles == 1);
    throws<WarehouseException>("service report without date", [&] { service.generateReport(""); });
    for (int sold = 0; sold < remainingCopies; ++sold) service.sellBook("9785000000007");
    throws<InsufficientStockException>("service sold out", [&] { service.sellBook("9785000000007"); });
    throws<BookUnavailableException>("service reserve sold out", [&] {
        service.reserveBook("9785000000007");
    });
}

} // namespace

int main() {
    testAddress();
    testIsbn();
    testBarcode();
    testAuthorPublisherGenreBook();
    testEditionCopyShelf();
    testRackZoneWarehouse();
    testSupplierPurchaseReceipt();
    testCustomerSalesReservation();
    testPickingPackageShipment();
    testInvoicePaymentReturns();
    testMovementInventoryReorder();
    testEmployeePoliciesAuditReport();
    testWarehouseService();

    std::cout << "Проверок пройдено: " << passed << ", ошибок: " << failed << '\n';
    return failed == 0 ? 0 : 1;
}
