#include <iostream>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif
#include "Set.h"
#include "Multiset.h"

using namespace std;

const int MAX_STREAM_IGNORE = 10000;

void printOperationsMenu(const string& title) {
    cout << "\n=== " << title << " ===\n"
         << "1. Задать A\n2. Задать B\n3. Показать A и B\n"
         << "4. Добавить элемент в A\n5. Удалить элемент из A\n"
         << "6. Проверить принадлежность A\n7. Объединение (A + B)\n"
         << "8. Пересечение (A * B)\n9. Разность (A - B)\n"
         << "10. Сравнить A и B (==)\n11. Построить булеан A\n"
         << "0. Назад к выбору типа\nВыберите действие: ";
}

template <typename T>
void handleEdit(int choice, T& a) {
    string item;
    if (choice == 4) {
        cout << "Элемент для добавления в A: ";
        getline(cin, item);
        a.add(item);
        cout << "A = " << a << "\n";
    } else if (choice == 5) {
        cout << "Элемент для удаления из A: ";
        getline(cin, item);
        cout << (a.remove(item) ? "Удалено. A = " + a.toString() + "\n" : "Не найдено.\n");
    } else if (choice == 6) {
        cout << "Элемент для проверки: ";
        getline(cin, item);
        cout << (a[item] ? "Принадлежит A\n" : "НЕ принадлежит A\n");
    }
}

template <typename T>
void handleMath(int choice, const T& a, const T& b) {
    if (choice == 7) cout << "A + B = " << (a + b) << "\n";
    else if (choice == 8) cout << "A * B = " << (a * b) << "\n";
    else if (choice == 9) cout << "A - B = " << (a - b) << "\n";
    else if (choice == 10) cout << (a == b ? "Равны\n" : "НЕ равны\n");
    else if (choice == 11) cout << "Булеан A: " << a.boolean() << "\n";
}

template <typename T>
void runMode(const string& title) {
    T a, b;
    int choice = -1;
    while (choice != 0) {
        printOperationsMenu(title);
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(MAX_STREAM_IGNORE, '\n');
            continue;
        }
        cin.ignore();
        try {
            if (choice == 1) { cout << "Введите A: "; cin >> a; }
            else if (choice == 2) { cout << "Введите B: "; cin >> b; }
            else if (choice == 3) {
             cout << "A = " << a << " (мощность: " << a.cardinality() << ")\n";
             cout << "B = " << b << " (мощность: " << b.cardinality() << ")\n";}
            else if (choice >= 4 && choice <= 6) handleEdit(choice, a);
            else if (choice >= 7 && choice <= 11) handleMath(choice, a, b);
        } catch (const exception& e) {
            cout << "Ошибка: " << e.what() << "\n";
        }
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    int mode = -1;
    while (mode != 0) {
        cout << "\nВыберите тип структуры:\n1. Канторовское множество (Set)\n"
             << "2. Мультимножество (Multiset)\n0. Выход\nВаш выбор: ";
        if (!(cin >> mode)) {
            cin.clear();
            cin.ignore(MAX_STREAM_IGNORE, '\n');
            continue;
        }
        if (mode == 1) runMode<Set>("Канторовское множество");
        else if (mode == 2) runMode<Multiset>("Мультимножество");
    }
    return 0;
}
