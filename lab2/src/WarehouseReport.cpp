#include "WarehouseReport.hpp"

#include "StatusCodes.hpp"
#include "WarehouseException.hpp"

#include <algorithm>

namespace {

bool contains(const std::vector<std::string>& values, const std::string& value) {
    return std::find(values.begin(), values.end(), value) != values.end();
}

int availableCopiesOf(const std::vector<BookCopy>& copies, const std::string& isbnDigits) {
    const auto matchesIsbn = [&](const BookCopy& copy) {
        return copy.isbnDigits() == isbnDigits && copy.isAvailable();
    };
    return static_cast<int>(std::count_if(copies.begin(), copies.end(), matchesIsbn));
}

} // namespace

void WarehouseReport::refreshCounts() {
    totalTitles = 0;
    lowStockTitles = 0;
    std::vector<std::string> countedIsbns;
    for (const auto& copy : inventory.copies) {
        const std::string isbn = copy.isbnDigits();
        if (contains(countedIsbns, isbn)) continue;
        countedIsbns.push_back(isbn);
        ++totalTitles;
        const int available = availableCopiesOf(inventory.copies, isbn);
        if (available < inventory.lowStockThreshold) ++lowStockTitles;
    }
}

double WarehouseReport::stockValue() const {
    double value = 0;
    for (const auto& copy : inventory.copies) {
        if (copy.status != kCopySold) value += copy.edition.purchasePrice;
    }
    return value;
}

void WarehouseReport::finalize() {
    if (createdAt.empty()) throw WarehouseException("Для отчета не указана дата");
    refreshCounts();
    finalized = true;
}

std::string WarehouseReport::status() const { return finalized ? kReportReady : kReportDraft; }
