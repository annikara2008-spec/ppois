#include "Multiset.h"
#include <stdexcept>

using namespace std;

Multiset::Multiset() : Set() {}

Multiset::Multiset(const string& str) : Set() {
    string cleanStr = trim(str);
    if (cleanStr.empty()) {
        isAtom = false;
        return;
    }
    size_t pos = 0;
    *this = parseMulti(cleanStr, pos);
}

Multiset::Multiset(const Multiset& other)
    : Set(other), multiElements(other.multiElements) {}

Multiset& Multiset::operator=(const Multiset& other) {
    if (this != &other) {
        Set::operator=(other);
        multiElements = other.multiElements;
    }
    return *this;
}

Multiset Multiset::parseMultiSet(const string& str, size_t& pos) {
    Multiset result;
    result.isAtom = false;
    pos++;

    while (pos < str.size()) {
        while (pos < str.size() && (str[pos] == ' ' || str[pos] == ',')) {
            pos++;
        }
        if (pos < str.size() && str[pos] == '}') {
            pos++;
            return result;
        }
        result.add(parseMulti(str, pos));
    }
    throw invalid_argument("Ошибка: не закрыта фигурная скобка '}'");
}

Multiset Multiset::parseMulti(const string& str, size_t& pos) {
    while (pos < str.size() && (str[pos] == ' ' || str[pos] == ',')) {
        pos++;
    }
    if (pos >= str.size()) return Multiset();
    if (str[pos] == '{') return parseMultiSet(str, pos);

    Multiset atom;
    atom.isAtom = true;
    size_t start = pos;
    while (pos < str.size() && str[pos] != ',' && str[pos] != '}') {
        pos++;
    }
    atom.value = trim(str.substr(start, pos - start));
    return atom;
}

bool Multiset::isEmpty() const {
    return !isAtom && multiElements.empty();
}

size_t Multiset::cardinality() const {
    return isAtom ? 1 : multiElements.size();
}

void Multiset::add(const Multiset& item) {
    if (!isAtom) {
        multiElements.push_back(item);
    }
}

void Multiset::add(const string& itemStr) {
    add(Multiset(itemStr));
}

bool Multiset::remove(const Multiset& item) {
    if (isAtom) return false;
    for (size_t i = 0; i < multiElements.size(); ++i) {
        if (multiElements[i] == item) {
            multiElements.erase(multiElements.begin() + i);
            return true;
        }
    }
    return false;
}

bool Multiset::remove(const string& itemStr) {
    return remove(Multiset(itemStr));
}

bool Multiset::operator[](const Multiset& item) const {
    if (isAtom) return *this == item;
    for (size_t i = 0; i < multiElements.size(); ++i) {
        if (multiElements[i] == item) return true;
    }
    return false;
}

bool Multiset::operator[](const string& itemStr) const {
    return (*this)[Multiset(itemStr)];
}

size_t Multiset::countOccurrences(const Multiset& item) const {
    size_t count = 0;
    for (size_t i = 0; i < multiElements.size(); ++i) {
        if (multiElements[i] == item) count++;
    }
    return count;
}

bool Multiset::operator==(const Multiset& other) const {
    if (isAtom != other.isAtom) return false;
    if (isAtom) return value == other.value;
    if (multiElements.size() != other.multiElements.size()) return false;

    for (size_t i = 0; i < multiElements.size(); ++i) {
        if (countOccurrences(multiElements[i]) != other.countOccurrences(multiElements[i])) {
            return false;
        }
    }
    return true;
}

bool Multiset::operator!=(const Multiset& other) const {
    return !(*this == other);
}

Multiset Multiset::operator+(const Multiset& other) const {
    Multiset result = *this;
    for (size_t i = 0; i < other.multiElements.size(); ++i) {
        result.add(other.multiElements[i]);
    }
    return result;
}

Multiset& Multiset::operator+=(const Multiset& other) {
    *this = *this + other;
    return *this;
}

Multiset Multiset::operator*(const Multiset& other) const {
    Multiset result;
    Multiset available = other;
    for (size_t i = 0; i < multiElements.size(); ++i) {
        if (available.remove(multiElements[i])) {
            result.add(multiElements[i]);
        }
    }
    return result;
}

Multiset& Multiset::operator*=(const Multiset& other) {
    *this = *this * other;
    return *this;
}

Multiset Multiset::operator-(const Multiset& other) const {
    Multiset result = *this;
    for (size_t i = 0; i < other.multiElements.size(); ++i) {
        result.remove(other.multiElements[i]);
    }
    return result;
}

Multiset& Multiset::operator-=(const Multiset& other) {
    *this = *this - other;
    return *this;
}

Multiset Multiset::boolean() const {
    Multiset result;
    size_t n = multiElements.size();
    size_t totalSubsets = 1ULL << n;

    for (size_t mask = 0; mask < totalSubsets; ++mask) {
        Multiset subset;
        for (size_t i = 0; i < n; ++i) {
            if ((mask & (1ULL << i)) != 0) {
                subset.add(multiElements[i]);
            }
        }
        result.add(subset);
    }
    return result;
}

string Multiset::toString() const {
    if (isAtom) return value;

    string res = "{";
    for (size_t i = 0; i < multiElements.size(); ++i) {
        res += multiElements[i].toString();
        if (i + 1 < multiElements.size()) res += ", ";
    }
    res += "}";
    return res;
}

ostream& operator<<(ostream& os, const Multiset& mset) {
    os << mset.toString();
    return os;
}

istream& operator>>(istream& is, Multiset& mset) {
    string line;
    if (getline(is, line)) {
        mset = Multiset(line);
    }
    return is;
}
