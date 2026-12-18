#include "BookCopy.hpp"

bool BookCopy::isAvailable() const { return status == "available" && !reserved; }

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
        status = "sold";
        edition.removeFromStock(1);
    }
