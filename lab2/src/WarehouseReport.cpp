#include "WarehouseReport.hpp"

void WarehouseReport::refreshCounts() {
        totalTitles = 0;
        lowStockTitles = 0;
        std::vector<std::string> countedIsbns;
        for (const auto& copy : inventory.copies) {
            const std::string isbn = copy.edition.book.isbn.digitsOnly();
            if (std::find(countedIsbns.begin(), countedIsbns.end(), isbn) != countedIsbns.end()) continue;
            countedIsbns.push_back(isbn);
            ++totalTitles;
            const int available = static_cast<int>(std::count_if(
                inventory.copies.begin(), inventory.copies.end(), [&](const BookCopy& candidate) {
                    return candidate.edition.book.isbn.digitsOnly() == isbn && candidate.isAvailable();
                }));
            if (available < inventory.lowStockThreshold) ++lowStockTitles;
        }
    }

double WarehouseReport::stockValue() const {
        double value = 0;
        for (const auto& copy : inventory.copies)
            if (copy.status != "sold") value += copy.edition.purchasePrice;
        return value;
    }

void WarehouseReport::finalize() {
        if (createdAt.empty()) throw WarehouseException("Для отчета не указана дата");
        refreshCounts();
        finalized = true;
    }

std::string WarehouseReport::status() const { return finalized ? "готов" : "черновик"; }
