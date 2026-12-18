#include "IsbnCode.hpp"

#include "InvalidIsbnException.hpp"

#include <cctype>
#include <cstddef>

namespace {

constexpr std::size_t kIsbn13Length = 13;
constexpr std::size_t kChecksumPosition = kIsbn13Length - 1;
constexpr int kEvenPositionWeight = 1;
constexpr int kOddPositionWeight = 3;
constexpr int kChecksumModulus = 10;

int digitValue(char symbol) { return symbol - '0'; }

} // namespace

std::string IsbnCode::digitsOnly() const {
    std::string result;
    for (char symbol : value) {
        if (std::isdigit(static_cast<unsigned char>(symbol))) result += symbol;
    }
    return result;
}

bool IsbnCode::isValid() const {
    const std::string digits = digitsOnly();
    if (digits.size() != kIsbn13Length) return false;
    int weightedSum = 0;
    for (std::size_t position = 0; position < kChecksumPosition; ++position) {
        const int weight = position % 2 == 0 ? kEvenPositionWeight : kOddPositionWeight;
        weightedSum += digitValue(digits[position]) * weight;
    }
    const int expectedChecksum = (kChecksumModulus - weightedSum % kChecksumModulus) % kChecksumModulus;
    return expectedChecksum == digitValue(digits[kChecksumPosition]);
}

void IsbnCode::validate() const {
    if (!isValid()) throw InvalidIsbnException("Некорректный ISBN-13: " + value);
}

std::string IsbnCode::formatted() const {
    validate();
    return digitsOnly();
}
