#pragma once

#include <string>

class IsbnCode {
public:
    std::string value;
    std::string countryPrefix;
    bool isIsbn13 = false;
    bool verified = false;
    std::string digitsOnly() const;
    bool isValid() const;
    void validate() const;
    std::string formatted() const;
};
