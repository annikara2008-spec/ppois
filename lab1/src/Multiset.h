#ifndef MULTISET_H
#define MULTISET_H

#include "Set.h"
#include <vector>

/**
 * @brief Класс неориентированного мультимножества (вариант 1.4.2).
 * В отличие от Set, допускает повторяющиеся элементы.
 */
class Multiset : public Set {
private:
    std::vector<Multiset> multiElements; ///< Список элементов с учётом повторений

    static Multiset parseMulti(const std::string& str, size_t& pos);
    static Multiset parseMultiSet(const std::string& str, size_t& pos);
    size_t countOccurrences(const Multiset& item) const;

public:
    Multiset();
    explicit Multiset(const std::string& str);
    Multiset(const Multiset& other);
    Multiset& operator=(const Multiset& other);
    ~Multiset() override = default;

    bool isEmpty() const override;
    size_t cardinality() const override;

    void add(const Multiset& item);
    void add(const std::string& itemStr);

    bool remove(const Multiset& item);
    bool remove(const std::string& itemStr);

    bool operator[](const Multiset& item) const;
    bool operator[](const std::string& itemStr) const;

    bool operator==(const Multiset& other) const;
    bool operator!=(const Multiset& other) const;

    Multiset operator+(const Multiset& other) const;
    Multiset& operator+=(const Multiset& other);

    Multiset operator*(const Multiset& other) const;
    Multiset& operator*=(const Multiset& other);

    Multiset operator-(const Multiset& other) const;
    Multiset& operator-=(const Multiset& other);

    Multiset boolean() const;
    std::string toString() const override;

    friend std::ostream& operator<<(std::ostream& os, const Multiset& mset);
    friend std::istream& operator>>(std::istream& is, Multiset& mset);
};

#endif // MULTISET_H
