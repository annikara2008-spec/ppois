#include "WarehouseService.hpp"

    WarehouseService::WarehouseService() : lowStockThreshold_(3), nextBarcode_(4600000000000LL) {}

const std::vector<BookEdition>& WarehouseService::catalog() const { return catalog_; }

const std::vector<BookCopy>& WarehouseService::copies() const { return copies_; }

void WarehouseService::addBook(const std::string& title, const std::string& isbnValue,
                 const std::string& authorName, double purchasePrice, int quantity) {
        IsbnCode isbn{isbnValue, "978", true, false};
        isbn.validate();
        if (title.empty() || authorName.empty() || purchasePrice < 0 || quantity <= 0)
            throw WarehouseException("Проверьте название, автора, цену и количество");
        if (findEdition(isbnValue) != catalog_.size())
            throw WarehouseException("Книга с таким ISBN уже есть в каталоге");

        Address publisherAddress{"Складская, 1", "Москва", "101000", "Россия"};
        Author author{authorName, "", 0, 0};
        Publisher publisher{"Книжный поставщик", publisherAddress, 2000, true};
        Genre genre{"Без категории", 0, 120, 0};
        Book book{title, isbn, author, publisher, genre, 1, true};
        BookEdition edition{book, 2026, 1, 1, purchasePrice, quantity};
        catalog_.push_back(edition);
        addCopies(catalog_.back(), quantity);
    }

void WarehouseService::receiveStock(const std::string& isbnValue, int quantity) {
        BookEdition& edition = editionFor(isbnValue);
        edition.receive(quantity);
        addCopies(edition, quantity);
    }

void WarehouseService::sellBook(const std::string& isbnValue) {
        BookEdition& edition = editionFor(isbnValue);
        auto copy = std::find_if(copies_.begin(), copies_.end(), [&](const BookCopy& item) {
            return item.edition.book.isbn.digitsOnly() == normalizedIsbn(isbnValue) && item.isAvailable();
        });
        if (copy == copies_.end()) throw InsufficientStockException("Нет доступных экземпляров");
        edition.removeFromStock(1);
        copy->status = "sold";
    }

std::string WarehouseService::reserveBook(const std::string& isbnValue) {
        editionFor(isbnValue);
        auto copy = std::find_if(copies_.begin(), copies_.end(), [&](const BookCopy& item) {
            return item.edition.book.isbn.digitsOnly() == normalizedIsbn(isbnValue) && item.isAvailable();
        });
        if (copy == copies_.end()) throw BookUnavailableException("Нет свободного экземпляра для резерва");
        copy->reserve();
        return copy->barcode.value;
    }

void WarehouseService::releaseReservation(const std::string& barcodeValue) {
        BookCopy& copy = copyForBarcode(barcodeValue);
        copy.releaseReservation();
    }

WarehouseReport WarehouseService::generateReport(const std::string& date) const {
        if (date.empty()) throw WarehouseException("Укажите дату отчета");
        Inventory inventory{copies_, lowStockThreshold_, "Книжный склад", date, false};
        WarehouseReport report{inventory, date, inventory.warehouseName, 0, 0, false};
        report.finalize();
        return report;
    }

std::string WarehouseService::normalizedIsbn(const std::string& value) {
        IsbnCode isbn{value, "", true, false};
        return isbn.digitsOnly();
    }

std::size_t WarehouseService::findEdition(const std::string& isbnValue) const {
        const std::string normalized = normalizedIsbn(isbnValue);
        for (std::size_t i = 0; i < catalog_.size(); ++i)
            if (catalog_[i].book.isbn.digitsOnly() == normalized) return i;
        return catalog_.size();
    }

BookEdition& WarehouseService::editionFor(const std::string& isbnValue) {
        const std::size_t index = findEdition(isbnValue);
        if (index == catalog_.size()) throw WarehouseException("ISBN отсутствует в каталоге");
        return catalog_[index];
    }

BookCopy& WarehouseService::copyForBarcode(const std::string& barcodeValue) {
        auto copy = std::find_if(copies_.begin(), copies_.end(), [&](const BookCopy& item) {
            return item.barcode.value == barcodeValue;
        });
        if (copy == copies_.end()) throw InvalidBarcodeException("Экземпляр с таким штрихкодом не найден");
        return *copy;
    }

void WarehouseService::addCopies(const BookEdition& edition, int quantity) {
        for (int i = 0; i < quantity; ++i) {
            Barcode barcode{std::to_string(nextBarcode_++), "UNASSIGNED", true, 0};
            copies_.push_back(BookCopy{edition, barcode, "available", "UNASSIGNED", false});
        }
    }
