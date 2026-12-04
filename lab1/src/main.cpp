#include <iostream>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif
#include "Set.h"

using namespace std;

const int MAX_STREAM_IGNORE = 10000;

void printMenu() {
    cout << "\n=== Меню работы с множествами ===\n"
         << "1. Задать множество A\n2. Задать множество B\n"
         << "3. Показать множества A и B\n4. Добавить элемент в A\n"
         << "5. Удалить элемент из A\n6. Проверить принадлежность элемента A\n"
         << "7. Объединение (A + B)\n8. Пересечение (A * B)\n"
         << "9. Разность (A - B)\n10. Сравнить A и B (==)\n"
         << "11. Построить булеан множества A\n0. Выход\n"
         << "Выберите действие: ";
}

void editSetMenu(int choice, Set& setA) {
    string item;
    if (choice == 4) {
        cout << "Введите элемент для добавления в A: ";
        getline(cin, item);
        setA.add(item);
        cout << "Обновлённое A = " << setA << "\n";
    } else if (choice == 5) {
        cout << "Введите элемент для удаления из A: ";
        getline(cin, item);
        cout << (setA.remove(item) ? "Удалено. A = " + setA.toString() + "\n" : "Не найдено.\n");
    } else if (choice == 6) {
        cout << "Введите элемент для проверки: ";
        getline(cin, item);
        cout << (setA[item] ? "Принадлежит A\n" : "НЕ принадлежит A\n");
    }
}

void operationsMenu(int choice, const Set& setA, const Set& setB) {
    if (choice == 7) cout << "A + B = " << (setA + setB) << "\n";
    else if (choice == 8) cout << "A * B = " << (setA * setB) << "\n";
    else if (choice == 9) cout << "A - B = " << (setA - setB) << "\n";
    else if (choice == 10) cout << (setA == setB ? "Равны\n" : "НЕ равны\n");
    else if (choice == 11) cout << "Булеан A: " << setA.boolean() << "\n";
}

void handleChoice(int choice, Set& setA, Set& setB) {
    if (choice == 1) {
        cout << "Введите множество A: ";
        cin >> setA;
    } else if (choice == 2) {
        cout << "Введите множество B: ";
        cin >> setB;
    } else if (choice == 3) {
        cout << "A = " << setA << " (мощность: " << setA.cardinality() << ")\n";
        cout << "B = " << setB << " (мощность: " << setB.cardinality() << ")\n";
    } else if (choice >= 4 && choice <= 6) {
        editSetMenu(choice, setA);
    } else if (choice >= 7 && choice <= 11) {
        operationsMenu(choice, setA, setB);
    } else if (choice != 0) {
        cout << "Неизвестный пункт меню.\n";
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    Set setA, setB;
    int choice = -1;

    while (choice != 0) {
        printMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(MAX_STREAM_IGNORE, '\n');
            cout << "Некорректный ввод. Введите число.\n";
            continue;
        }
        cin.ignore();
        try {
            handleChoice(choice, setA, setB);
        } catch (const exception& e) {
            cout << "Ошибка: " << e.what() << "\n";
        }
    }
    return 0;
}
