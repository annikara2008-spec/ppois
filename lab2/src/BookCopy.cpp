#include "BookCopy.hpp"

#include "StatusCodes.hpp"
#include "BookUnavailableException.hpp"
#include "InvalidOrderStateException.hpp"

namespace {

constexpr int kSingleCopy = 1;

} // namespace

std::string BookCopy::isbnDigits() const { return edition.isbnDigits(); }

bool BookCopy::isAvailable() const { return status == kCopyAvailable && !reserved; }

void BookCopy::reserve() {
    if (!isAvailable()) throw BookUnavailableException("Экземпляр уже занят");
    reserved = true;
}

void BookCopy::releaseReservation() {
    if (!reserved) throw InvalidOrderStateException("На экземпляр нет резерва");
    reserved = false;
}

void BookCopy::sell() {
    if (!isAvailable()) throw BookUnavailableException("Нельзя продать недоступный экземпляр");
    status = kCopySold;
    edition.removeFromStock(kSingleCopy);
}
