
#include "warehouse/BookWarehouse.hpp"

#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {

constexpr int kPriceDecimals = 2;
constexpr int kMinimumQuantity = 1;
constexpr double kMinimumPrice = 0.0;

enum class MenuOperation {
    Exit = 0,
    ShowCatalog = 1,
    AddBook = 2,
    ReceiveStock = 3,
    SellBook = 4,
    ReserveBook = 5,
    ReleaseReservation = 6,
    GenerateReport = 7
};

constexpr int kFirstMenuCode = static_cast<int>(MenuOperation::Exit);

class InputClosed : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

std::string prompt(const std::string& label) {
    std::cout << label;
    std::string value;
    if (!std::getline(std::cin, value)) {
        throw InputClosed("Ввод завершен");
    }
    return value;
}

bool parseInteger(const std::string& text, int& result) {
    try {
        std::size_t parsedLength = 0;
        result = std::stoi(text, &parsedLength);
        return parsedLength == text.size();
    } catch (const std::logic_error&) {
        return false;
    }
}

bool parsePrice(const std::string& text, double& result) {
    try {
        std::size_t parsedLength = 0;
        result = std::stod(text, &parsedLength);
        return parsedLength == text.size() && std::isfinite(result);
    } catch (const std::logic_error&) {
        return false;
    }
}

int promptInteger(const std::string& label, int minimum) {
    for (;;) {
        const std::string text = prompt(label);
        int result = 0;

        if (parseInteger(text, result) && result >= minimum) {
            return result;
        }

        std::cout << "Введите целое число не меньше "
                  << minimum << ".\n";
    }
}

double promptPrice() {
    for (;;) {
        const std::string text = prompt("Закупочная цена: ");
        double result = 0;

        if (parsePrice(text, result) && result >= kMinimumPrice) {
            return result;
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
        const Book& book = edition.book;

        std::cout << book.title
                  << " | ISBN " << book.isbn.formatted()
                  << " | остаток " << edition.stock
                  << " | " << std::fixed
                  << std::setprecision(kPriceDecimals)
                  << edition.purchasePrice << " руб.\n";
    }
}

void printMenuItem(MenuOperation operation, const std::string& title) {
    std::cout << static_cast<int>(operation)
              << ". " << title << '\n';
}

void printMenu() {
    std::cout << "\n=== Книжный склад ===\n";

    printMenuItem(MenuOperation::ShowCatalog, "Показать каталог и остатки");
    printMenuItem(MenuOperation::AddBook, "Добавить книгу в каталог");
    printMenuItem(MenuOperation::ReceiveStock, "Принять поставку");
    printMenuItem(MenuOperation::SellBook, "Продать экземпляр");
    printMenuItem(MenuOperation::ReserveBook, "Зарезервировать экземпляр");
    printMenuItem(MenuOperation::ReleaseReservation, "Снять резерв по штрихкоду");
    printMenuItem(MenuOperation::GenerateReport, "Сформировать отчет");
    printMenuItem(MenuOperation::Exit, "Выход");
}

void addBook(WarehouseService& warehouse) {
    const std::string title = prompt("Название: ");
    const std::string isbn = prompt("ISBN-13: ");
    const std::string author = prompt("Автор: ");
    const double price = promptPrice();
    const int quantity = promptInteger("Начальный тираж: ", kMinimumQuantity);

    warehouse.addBook(title, isbn, author, price, quantity);
    std::cout << "Книга добавлена.\n";
}

void receiveStock(WarehouseService& warehouse) {
    const std::string isbn = prompt("ISBN-13: ");
    const int quantity = promptInteger(
        "Количество поступивших экземпляров: ", kMinimumQuantity
    );

    warehouse.receiveStock(isbn, quantity);
    std::cout << "Поставка принята.\n";
}

void sellBook(WarehouseService& warehouse) {
    const std::string isbn = prompt("ISBN-13: ");

    warehouse.sellBook(isbn);
    std::cout << "Экземпляр продан, остаток обновлен.\n";
}

void reserveBook(WarehouseService& warehouse) {
    const std::string isbn = prompt("ISBN-13: ");
    const std::string barcode = warehouse.reserveBook(isbn);

    std::cout << "Резерв создан. Штрихкод: " << barcode << '\n';
}

void releaseReservation(WarehouseService& warehouse) {
    const std::string barcode = prompt("Штрихкод: ");

    warehouse.releaseReservation(barcode);
    std::cout << "Резерв снят.\n";
}

void generateReport(const WarehouseService& warehouse) {
    const std::string date = prompt("Дата отчета: ");
    const WarehouseReport report = warehouse.generateReport(date);

    std::cout << "Отчет " << report.status()
              << ": экземпляров в учете — " << report.totalTitles
              << ", стоимость — " << std::fixed
              << std::setprecision(kPriceDecimals)
              << report.stockValue() << " руб.\n";
}

void runOperation(WarehouseService& warehouse, MenuOperation operation) {
    switch (operation) {
    case MenuOperation::ShowCatalog:
        printCatalog(warehouse);
        break;

    case MenuOperation::AddBook:
        addBook(warehouse);
        break;

    case MenuOperation::ReceiveStock:
        receiveStock(warehouse);
        break;

    case MenuOperation::SellBook:
        sellBook(warehouse);
        break;

    case MenuOperation::ReserveBook:
        reserveBook(warehouse);
        break;

    case MenuOperation::ReleaseReservation:
        releaseReservation(warehouse);
        break;

    case MenuOperation::GenerateReport:
        generateReport(warehouse);
        break;

    default:
        std::cout << "Нет такой операции.\n";
        break;
    }
}

} // namespace

int main() {

#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    WarehouseService warehouse;

    for (;;) {
        printMenu();

        try {
            const int code = promptInteger(
                "Выберите операцию: ", kFirstMenuCode
            );

            const auto operation = static_cast<MenuOperation>(code);

            if (operation == MenuOperation::Exit) {
                return 0;
            }

            runOperation(warehouse, operation);

        } catch (const InputClosed&) {
            return 0;

        } catch (const WarehouseException& error) {
            std::cout << "Операция не выполнена: "
                      << error.what() << '\n';
        }
    }
}
