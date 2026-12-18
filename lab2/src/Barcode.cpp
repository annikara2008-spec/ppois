#include "Barcode.hpp"

#include "InvalidBarcodeException.hpp"

#include <algorithm>
#include <cctype>
#include <cstddef>

namespace {

constexpr std::size_t kMinimumBarcodeLength = 8;

bool isDigit(unsigned char symbol) { return std::isdigit(symbol) != 0; }

} // namespace

bool Barcode::hasValidValue() const {
    const bool longEnough = value.size() >= kMinimumBarcodeLength;
    return longEnough && std::all_of(value.begin(), value.end(), isDigit);
}

void Barcode::scan() {
    if (!active || !hasValidValue()) throw InvalidBarcodeException("Штрихкод недоступен");
    ++scanCount;
}

void Barcode::deactivate() { active = false; }

void Barcode::moveTo(const std::string& shelf) {
    if (shelf.empty()) throw InvalidBarcodeException("Не указан код полки");
    shelfCode = shelf;
}
