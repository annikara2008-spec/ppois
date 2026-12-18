#include "Publisher.hpp"

#include "SupplierInactiveException.hpp"

bool Publisher::canPublish() const { return active && !name.empty() && address.isComplete(); }

int Publisher::yearsOperating(int year) const {
    const bool operating = foundedYear > 0 && year >= foundedYear;
    return operating ? year - foundedYear : 0;
}

void Publisher::close() { active = false; }

void Publisher::validateForOrder() const {
    if (!canPublish()) throw SupplierInactiveException("Издательство не может поставлять книги");
}
