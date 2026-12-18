#include "Publisher.hpp"

bool Publisher::canPublish() const { return active && !name.empty() && address.isComplete(); }

int Publisher::yearsOperating(int year) const { return foundedYear > 0 && year >= foundedYear ? year - foundedYear : 0; }

void Publisher::close() { active = false; }

void Publisher::validateForOrder() const {
        if (!canPublish()) throw SupplierInactiveException("Издательство не может поставлять книги");
    }
