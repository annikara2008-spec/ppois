#include "Reservation.hpp"

bool Reservation::hasExpired(const std::string& now) const { return status == "active" && now > expiresAt; }

void Reservation::fulfill() {
        if (status != "active") throw InvalidOrderStateException("Резерв неактивен");
        status = "fulfilled";
    }

void Reservation::cancel() {
        if (status != "active") throw InvalidOrderStateException("Резерв неактивен");
        status = "cancelled";
    }

bool Reservation::covers(int requested) const { return status == "active" && quantity >= requested; }
