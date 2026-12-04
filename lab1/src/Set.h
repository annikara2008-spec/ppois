#ifndef SET_H
#define SET_H

#include <iostream>
#include <string>
#include <vector>

/**
 * @brief Класс неориентированного канторовского множества (вариант 1.4.1).
 * Может хранить как обычные строки (атомы), так и другие множества.
 */
class Set {
protected:
    bool isAtom;                 ///< true - это обычный элемент, false - это множество
    std::string value;           ///< Значение элемента (если isAtom == true)
    std::vector<Set> elements;   ///< Список вложенных элементов (если isAtom == false)

    /// Вспомогательная функция для удаления пробелов по краям строки
    static std::string trim(const std::string& str);

    /// Вспомогательный парсер строки в множество
    static Set parse(const std::string& str, size_t& pos);

    /// Вспомогательный парсер содержимого фигурных скобок
    static Set parseSet(const std::string& str, size_t& pos);

public:
    /// Конструктор по умолчанию (создаёт пустое множество)
    Set();

    /// Конструктор из строки вида "{a, b, {c}}" или одиночного элемента "a"
    explicit Set(const std::string& str);

    /// Конструктор копирования
    Set(const Set& other);

    /// Оператор присваивания копированием
    Set& operator=(const Set& other);

    /// Виртуальный деструктор для безопасного наследования
    virtual ~Set() = default;

    /// Проверка на пустое множество
    virtual bool isEmpty() const;

    /// Определение мощности множества (количества элементов)
    virtual size_t cardinality() const;

    /// Добавление элемента (множества или атома)
    void add(const Set& item);

    /// Добавление элемента из строки
    void add(const std::string& itemStr);

    /// Удаление элемента
    bool remove(const Set& item);

    /// Удаление элемента по строке
    bool remove(const std::string& itemStr);

    /// Проверка принадлежности элемента множеству
    bool operator[](const Set& item) const;

    /// Проверка принадлежности строкового элемента множеству
    bool operator[](const std::string& itemStr) const;

    /// Сравнение на равенство (порядок элементов не важен)
    bool operator==(const Set& other) const;

    /// Сравнение на неравенство
    bool operator!=(const Set& other) const;

    /// Объединение множеств
    Set operator+(const Set& other) const;
    Set& operator+=(const Set& other);

    /// Пересечение множеств
    Set operator*(const Set& other) const;
    Set& operator*=(const Set& other);

    /// Разность множеств
    Set operator-(const Set& other) const;
    Set& operator-=(const Set& other);

    /// Построение булеана (множества всех подмножеств)
    Set boolean() const;

    /// Перевод множества в красивую строку
    virtual std::string toString() const;

    /// Вывод множества в поток
    friend std::ostream& operator<<(std::ostream& os, const Set& set);

    /// Чтение множества из потока
    friend std::istream& operator>>(std::istream& is, Set& set);
};

#endif // SET_H
