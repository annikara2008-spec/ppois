#pragma once

#include "BookEdition.hpp"
#include "BookCopy.hpp"
#include "WarehouseReport.hpp"
#include <cstddef>
#include <string>
#include <vector>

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
    int lowStockThreshold_ = 0;
    long long nextBarcode_;
    static std::string normalizedIsbn(const std::string& value);
    std::size_t findEdition(const std::string& isbnValue) const;
    BookEdition& editionFor(const std::string& isbnValue);
    std::vector<BookCopy>::iterator findAvailableCopy(const std::string& isbnValue);
    BookCopy& copyForBarcode(const std::string& barcodeValue);
    void addCopies(const BookEdition& edition, int quantity);
};
