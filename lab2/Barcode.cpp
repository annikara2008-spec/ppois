#include "Barcode.hpp"

bool Barcode::hasValidValue() const {
        return value.size() >= 8 && std::all_of(value.begin(), value.end(),
            [](unsigned char c) { return std::isdigit(c); });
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
