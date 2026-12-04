#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif
#include <string>
#include "Set.h"

using namespace std;

void printMenu() {
    cout << "\n=== Меню работы с множествами ===\n";
    cout << "1. Задать множество A\n";
    cout << "2. Задать множество B\n";
    cout << "3. Показать множества A и B\n";
    cout << "4. Добавить элемент в A\n";
    cout << "5. Удалить элемент из A\n";
    cout << "6. Проверить принадлежность элемента множеству A\n";
    cout << "7. Объединение (A + B)\n";
    cout << "8. Пересечение (A * B)\n";
    cout << "9. Разность (A - B)\n";
    cout << "10. Сравнить A и B (==)\n";
    cout << "11. Построить булеан множества A\n";
    cout << "0. Выход\n";
    cout << "Выберите действие: ";
}

int main() {
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    #endif
    Set setA;
    Set setB;
    int choice = -1;

    while (choice != 0) {
        printMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Некорректный ввод. Введите число.\n";
            continue;
        }
        cin.ignore();

        try {
            if (choice == 1) {
                cout << "Введите множество A (например, {a, b, {c}}): ";
                cin >> setA;
                cout << "Множество A сохранено: " << setA << "\n";
            } else if (choice == 2) {
                cout << "Введите множество B: ";
                cin >> setB;
                cout << "Множество B сохранено: " << setB << "\n";
            } else if (choice == 3) {
                cout << "A = " << setA << " (мощность: " << setA.cardinality() << ")\n";
                cout << "B = " << setB << " (мощность: " << setB.cardinality() << ")\n";
            } else if (choice == 4) {
                string item;
                cout << "Введите элемент для добавления в A: ";
                getline(cin, item);
                setA.add(item);
                cout << "Обновлённое A = " << setA << "\n";
            } else if (choice == 5) {
                string item;
                cout << "Введите элемент для удаления из A: ";
                getline(cin, item);
                if (setA.remove(item)) {
                    cout << "Элемент удалён. A = " << setA << "\n";
                } else {
                    cout << "Элемент не найден.\n";
                }
            } else if (choice == 6) {
                string item;
                cout << "Введите элемент для проверки: ";
                getline(cin, item);
                cout << (setA[item] ? "Элемент принадлежит A\n" : "Элемент НЕ принадлежит A\n");
            } else if (choice == 7) {
                cout << "A + B = " << (setA + setB) << "\n";
            } else if (choice == 8) {
                cout << "A * B = " << (setA * setB) << "\n";
            } else if (choice == 9) {
                cout << "A - B = " << (setA - setB) << "\n";
            } else if (choice == 10) {
                cout << (setA == setB ? "Множества A и B равны\n" : "Множества A и B НЕ равны\n");
            } else if (choice == 11) {
                cout << "Булеан множества A: " << setA.boolean() << "\n";
            } else if (choice == 0) {
                cout << "Выход из программы.\n";
            } else {
                cout << "Неизвестный пункт меню.\n";
            }
        } catch (const exception& e) {
            cout << "Ошибка: " << e.what() << "\n";
        }
    }

    return 0;
}
