#include "WarehouseService.hpp"

#include "StatusCodes.hpp"
#include "WarehouseException.hpp"
#include "InvalidBarcodeException.hpp"
#include "BookUnavailableException.hpp"
#include "InsufficientStockException.hpp"

#include <algorithm>
#include <string>

namespace {

constexpr int kDefaultLowStockThreshold = 3;
constexpr long long kFirstBarcode = 4600000000000LL;
constexpr int kSingleCopy = 1;

constexpr const char* kIsbnCountryPrefix = "978";
constexpr const char* kUnassignedLocation = "UNASSIGNED";
constexpr const char* kWarehouseName = "Книжный склад";
constexpr const char* kDefaultPublisherName = "Книжный поставщик";
constexpr const char* kDefaultGenreName = "Без категории";
constexpr int kDefaultPublisherFoundedYear = 2000;
constexpr int kDefaultGenreMaximumAge = 120;
constexpr int kDefaultPublicationYear = 2026;
constexpr int kDefaultEditionNumber = 1;
constexpr int kDefaultPageCount = 1;

Address defaultPublisherAddress() { return {"Складская, 1", "Москва", "101000", "Россия"}; }

Book buildBook(const std::string& title, const IsbnCode& isbn, const std::string& authorName) {
    Author author{authorName, "", 0, 0};
    Publisher publisher{kDefaultPublisherName, defaultPublisherAddress(), kDefaultPublisherFoundedYear, true};
    Genre genre{kDefaultGenreName, 0, kDefaultGenreMaximumAge, 0};
    return {title, isbn, author, publisher, genre, kDefaultPageCount, true};
}

} // namespace

WarehouseService::WarehouseService()
    : lowStockThreshold_(kDefaultLowStockThreshold), nextBarcode_(kFirstBarcode) {}

const std::vector<BookEdition>& WarehouseService::catalog() const { return catalog_; }

const std::vector<BookCopy>& WarehouseService::copies() const { return copies_; }

void WarehouseService::addBook(const std::string& title, const std::string& isbnValue,
                               const std::string& authorName, double purchasePrice, int quantity) {
    IsbnCode isbn{isbnValue, kIsbnCountryPrefix, true, false};
    isbn.validate();
    const bool dataValid = !title.empty() && !authorName.empty() && purchasePrice >= 0 && quantity > 0;
    if (!dataValid) throw WarehouseException("Проверьте название, автора, цену и количество");
    if (findEdition(isbnValue) != catalog_.size())
        throw WarehouseException("Книга с таким ISBN уже есть в каталоге");

    const Book book = buildBook(title, isbn, authorName);
    BookEdition edition{book, kDefaultPublicationYear, kDefaultEditionNumber, kDefaultPageCount,
                        purchasePrice, quantity};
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
    auto copy = findAvailableCopy(isbnValue);
    if (copy == copies_.end()) throw InsufficientStockException("Нет доступных экземпляров");
    edition.removeFromStock(kSingleCopy);
    copy->status = kCopySold;
}

std::string WarehouseService::reserveBook(const std::string& isbnValue) {
    editionFor(isbnValue);
    auto copy = findAvailableCopy(isbnValue);
    if (copy == copies_.end())
        throw BookUnavailableException("Нет свободного экземпляра для резерва");
    copy->reserve();
    return copy->barcode.value;
}

void WarehouseService::releaseReservation(const std::string& barcodeValue) {
    BookCopy& copy = copyForBarcode(barcodeValue);
    copy.releaseReservation();
}

WarehouseReport WarehouseService::generateReport(const std::string& date) const {
    if (date.empty()) throw WarehouseException("Укажите дату отчета");
    Inventory inventory{copies_, lowStockThreshold_, kWarehouseName, date, false};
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
    for (std::size_t index = 0; index < catalog_.size(); ++index) {
        if (catalog_[index].isbnDigits() == normalized) return index;
    }
    return catalog_.size();
}

BookEdition& WarehouseService::editionFor(const std::string& isbnValue) {
    const std::size_t index = findEdition(isbnValue);
    if (index == catalog_.size()) throw WarehouseException("ISBN отсутствует в каталоге");
    return catalog_[index];
}

std::vector<BookCopy>::iterator WarehouseService::findAvailableCopy(const std::string& isbnValue) {
    const std::string normalized = normalizedIsbn(isbnValue);
    const auto matches = [&](const BookCopy& item) {
        return item.isbnDigits() == normalized && item.isAvailable();
    };
    return std::find_if(copies_.begin(), copies_.end(), matches);
}

BookCopy& WarehouseService::copyForBarcode(const std::string& barcodeValue) {
    const auto matches = [&](const BookCopy& item) { return item.barcode.value == barcodeValue; };
    auto copy = std::find_if(copies_.begin(), copies_.end(), matches);
    if (copy == copies_.end())
        throw InvalidBarcodeException("Экземпляр с таким штрихкодом не найден");
    return *copy;
}

void WarehouseService::addCopies(const BookEdition& edition, int quantity) {
    for (int created = 0; created < quantity; ++created) {
        Barcode barcode{std::to_string(nextBarcode_++), kUnassignedLocation, true, 0};
        copies_.push_back(BookCopy{edition, barcode, kCopyAvailable, kUnassignedLocation, false});
    }
}
