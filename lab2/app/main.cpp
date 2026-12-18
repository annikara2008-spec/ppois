#include "warehouse/BookWarehouse.hpp"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {

class InputClosed : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

std::string prompt(const std::string& label) {
    std::cout << label;
    std::string value;
    if (!std::getline(std::cin, value)) throw InputClosed("Ввод завершен");
    return value;
}

int promptInteger(const std::string& label, int minimum) {
    for (;;) {
        const std::string value = prompt(label);
        try {
            std::size_t parsed = 0;
            const int result = std::stoi(value, &parsed);
            if (parsed == value.size() && result >= minimum) return result;
        } catch (const std::invalid_argument&) {
        } catch (const std::out_of_range&) {
        }
        std::cout << "Введите целое число не меньше " << minimum << ".\n";
    }
}

double promptPrice() {
    for (;;) {
        const std::string value = prompt("Закупочная цена: ");
        try {
            std::size_t parsed = 0;
            const double result = std::stod(value, &parsed);
            if (parsed == value.size() && std::isfinite(result) && result >= 0) return result;
        } catch (const std::invalid_argument&) {
        } catch (const std::out_of_range&) {
        }
        std::cout << "Введите неотрицательную цену.\n";
    }
}

void printCatalog(const WarehouseService& warehouse) {
    if (warehouse.catalog().empty()) {
        std::cout << "Каталог пуст.\n";
        return;
    }
    for (const BookEdition& edition : warehouse.catalog()) {
        std::cout << edition.book.title << " | ISBN "
                  << edition.book.isbn.formatted() << " | остаток "
                  << edition.stock << " | " << std::fixed << std::setprecision(2)
                  << edition.purchasePrice << " руб.\n";
    }
}

void printMenu() {
    std::cout << "\n=== Книжный склад ===\n"
              << "1. Показать каталог и остатки\n"
              << "2. Добавить книгу в каталог\n"
              << "3. Принять поставку\n"
              << "4. Продать экземпляр\n"
              << "5. Зарезервировать экземпляр\n"
              << "6. Снять резерв по штрихкоду\n"
              << "7. Сформировать отчет\n"
              << "0. Выход\n";
}

void runOperation(WarehouseService& warehouse, int operation) {
    switch (operation) {
    case 1:
        printCatalog(warehouse);
        break;
    case 2:
    {
        const std::string title = prompt("Название: ");
        const std::string isbn = prompt("ISBN-13: ");
        const std::string author = prompt("Автор: ");
        const double price = promptPrice();
        const int quantity = promptInteger("Начальный тираж: ", 1);
        warehouse.addBook(title, isbn, author, price, quantity);
        std::cout << "Книга добавлена.\n";
        break;
    }
    case 3:
        warehouse.receiveStock(prompt("ISBN-13: "),
                               promptInteger("Количество поступивших экземпляров: ", 1));
        std::cout << "Поставка принята.\n";
        break;
    case 4:
        warehouse.sellBook(prompt("ISBN-13: "));
        std::cout << "Экземпляр продан, остаток обновлен.\n";
        break;
    case 5:
        std::cout << "Резерв создан. Штрихкод: "
                  << warehouse.reserveBook(prompt("ISBN-13: ")) << '\n';
        break;
    case 6:
        warehouse.releaseReservation(prompt("Штрихкод: "));
        std::cout << "Резерв снят.\n";
        break;
    case 7: {
        const WarehouseReport report = warehouse.generateReport(prompt("Дата отчета: "));
        std::cout << "Отчет " << report.status() << ": экземпляров в учете — "
                  << report.totalTitles << ", стоимость — " << std::fixed
                  << std::setprecision(2) << report.stockValue() << " руб.\n";
        break;
    }
    default:
        std::cout << "Нет такой операции.\n";
        break;
    }
}

} // namespace

int main() {
    WarehouseService warehouse;
    for (;;) {
        printMenu();
        try {
            const int operation = promptInteger("Выберите операцию: ", 0);
            if (operation == 0) return 0;
            runOperation(warehouse, operation);
        } catch (const InputClosed&) {
            return 0;
        } catch (const WarehouseException& error) {
            std::cout << "Операция не выполнена: " << error.what() << '\n';
        }
    }
}
