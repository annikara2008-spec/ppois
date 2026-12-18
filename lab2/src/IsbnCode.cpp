#include "IsbnCode.hpp"

std::string IsbnCode::digitsOnly() const {
        std::string result;
        for (char c : value) if (std::isdigit(static_cast<unsigned char>(c))) result += c;
        return result;
    }

bool IsbnCode::isValid() const {
        const std::string digits = digitsOnly();
        if (digits.size() != 13) return false;
        int sum = 0;
        for (std::size_t i = 0; i < 12; ++i)
            sum += (digits[i] - '0') * (i % 2 == 0 ? 1 : 3);
        return (10 - sum % 10) % 10 == digits[12] - '0';
    }

void IsbnCode::validate() const {
        if (!isValid()) throw InvalidIsbnException("Некорректный ISBN-13: " + value);
    }

std::string IsbnCode::formatted() const {
        validate();
        return digitsOnly();
    }
