#include "Set.h"
#include <stdexcept>

using namespace std;

Set::Set() : isAtom(false), value("") {}

//читаем и преобразовываем

Set::Set(const string& str) {
    string cleanStr = trim(str);
    if (cleanStr.empty()) {
        isAtom = false;
        return;
    }
    size_t pos = 0;
    *this = parse(cleanStr, pos);
}

//конструктор копирования

Set::Set(const Set& other)
    : isAtom(other.isAtom), value(other.value), elements(other.elements) {}

//оператор присваивания

Set& Set::operator=(const Set& other) {
    if (this != &other) {
        isAtom = other.isAtom;
        value = other.value;
        elements = other.elements;
    }
    return *this;
}

//убираем лишнее

string Set::trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\n\r");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\n\r");
    return str.substr(first, (last - first + 1));
}

Set Set::parseSet(const string& str, size_t& pos) {
    Set result;
    result.isAtom = false;
    pos++; // пропускаем '{'

    while (pos < str.size()) {
        while (pos < str.size() && (str[pos] == ' ' || str[pos] == ',')) {
            pos++;
        }
        if (pos < str.size() && str[pos] == '}') {
            pos++; // пропускаем '}'
            return result;
        }
        result.add(parse(str, pos));
    }
    throw invalid_argument("Ошибка: не закрыта фигурная скобка '}'");
}

Set Set::parse(const string& str, size_t& pos) {
    while (pos < str.size() && (str[pos] == ' ' || str[pos] == ',')) {
        pos++;
    }
    if (pos >= str.size()) {
        return Set();
    }
    if (str[pos] == '{') {
        return parseSet(str, pos);
    }

    Set atom;
    atom.isAtom = true;
    size_t start = pos;
    while (pos < str.size() && str[pos] != ',' && str[pos] != '}') {
        pos++;
    }
    atom.value = trim(str.substr(start, pos - start));
    return atom;
}

bool Set::isEmpty() const {
    return !isAtom && elements.empty();
}

size_t Set::cardinality() const {
    if (isAtom) return 1;
    return elements.size();
}

void Set::add(const Set& item) {
    if (isAtom) return;
    if (!(*this)[item]) {
        elements.push_back(item);
    }
}

void Set::add(const string& itemStr) {
    add(Set(itemStr));
}

bool Set::remove(const Set& item) {
    if (isAtom) return false;
    for (size_t i = 0; i < elements.size(); ++i) {
        if (elements[i] == item) {
            elements.erase(elements.begin() + i);
            return true;
        }
    }
    return false;
}

bool Set::remove(const string& itemStr) {
    return remove(Set(itemStr));
}

bool Set::operator[](const Set& item) const {
    if (isAtom) return *this == item;
    for (size_t i = 0; i < elements.size(); ++i) {
        if (elements[i] == item) {
            return true;
        }
    }
    return false;
}

bool Set::operator[](const string& itemStr) const {
    return (*this)[Set(itemStr)];
}

bool Set::operator==(const Set& other) const {
    if (isAtom != other.isAtom) return false;
    if (isAtom) return value == other.value;

    if (elements.size() != other.elements.size()) return false;

    for (size_t i = 0; i < elements.size(); ++i) {
        if (!other[elements[i]]) {
            return false;
        }
    }
    return true;
}

bool Set::operator!=(const Set& other) const {
    return !(*this == other);
}

Set Set::operator+(const Set& other) const {
    Set result = *this;
    for (size_t i = 0; i < other.elements.size(); ++i) {
        result.add(other.elements[i]);
    }
    return result;
}

Set& Set::operator+=(const Set& other) {
    *this = *this + other;
    return *this;
}

Set Set::operator*(const Set& other) const {
    Set result;
    for (size_t i = 0; i < elements.size(); ++i) {
        if (other[elements[i]]) {
            result.add(elements[i]);
        }
    }
    return result;
}

Set& Set::operator*=(const Set& other) {
    *this = *this * other;
    return *this;
}

Set Set::operator-(const Set& other) const {
    Set result;
    for (size_t i = 0; i < elements.size(); ++i) {
        if (!other[elements[i]]) {
            result.add(elements[i]);
        }
    }
    return result;
}

Set& Set::operator-=(const Set& other) {
    *this = *this - other;
    return *this;
}

Set Set::boolean() const {
    Set result;
    size_t n = elements.size();
    size_t totalSubsets = 1ULL << n;

    for (size_t mask = 0; mask < totalSubsets; ++mask) {
        Set subset;
        for (size_t i = 0; i < n; ++i) {
            if ((mask & (1ULL << i)) != 0) {
                subset.add(elements[i]);
            }
        }
        result.add(subset);
    }
    return result;
}

string Set::toString() const {
    if (isAtom) return value;

    string res = "{";
    for (size_t i = 0; i < elements.size(); ++i) {
        res += elements[i].toString();
        if (i + 1 < elements.size()) {
            res += ", ";
        }
    }
    res += "}";
    return res;
}

ostream& operator<<(ostream& os, const Set& set) {
    os << set.toString();
    return os;
}

istream& operator>>(istream& is, Set& set) {
    string line;
    if (getline(is, line)) {
        set = Set(line);
    }
    return is;
}
