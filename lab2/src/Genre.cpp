#include "Genre.hpp"

bool Genre::isSuitableFor(int age) const { return age >= minimumAge && age <= maximumAge; }

void Genre::registerSale() { demandScore = std::min(100.0, demandScore + 1.0); }

void Genre::registerReturn() { demandScore = std::max(0.0, demandScore - 0.5); }

std::string Genre::popularity() const {
        return demandScore >= 70 ? "высокий спрос" : demandScore >= 30 ? "средний спрос" : "низкий спрос";
    }
