#include "Reservation.hpp"

#include "StatusCodes.hpp"
#include "InvalidOrderStateException.hpp"

bool Reservation::hasExpired(const std::string& now) const {
    return status == kStatusActive && now > expiresAt;
}

void Reservation::fulfill() {
    if (status != kStatusActive) throw InvalidOrderStateException("Резерв неактивен");
    status = kStatusFulfilled;
}

void Reservation::cancel() {
    if (status != kStatusActive) throw InvalidOrderStateException("Резерв неактивен");
    status = kStatusCancelled;
}

bool Reservation::covers(int requested) const { return status == kStatusActive && quantity >= requested; }
