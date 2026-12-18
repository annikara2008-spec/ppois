#include "Address.hpp"

#include "InvalidAddressException.hpp"

bool Address::isComplete() const {
    return !street.empty() && !city.empty() && !postalCode.empty() && !country.empty();
}

void Address::validate() const {
    if (!isComplete()) throw InvalidAddressException("Адрес заполнен не полностью");
}

std::string Address::format() const {
    validate();
    return street + ", " + city + ", " + postalCode + ", " + country;
}

bool Address::isInCity(const std::string& value) const { return city == value; }
