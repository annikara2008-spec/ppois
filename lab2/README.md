# Лабораторная работа 2 — «Книжный склад»

Объектная модель склада книжного магазина на C++17: 41 класс предметной области,
13 классов исключений, сервис `WarehouseService` и консольное приложение-меню.

## Состав объектной модели

Формат таблицы: `Класс | число полей | число методов | связанные классы`.
В подсчёте методов учитываются объявленные публичные и закрытые методы, включая
конструкторы. Ассоциациями считаются связи с другими классами предметной области,
представленные полями класса. Статистика в таблице не включает классы исключений.

| Класс | Поля | Методы | Ассоциации (связанные классы) |
|---|---:|---:|---|
| Address | 4 | 4 | — |
| AuditRecord | 6 | 4 | Employee |
| Author | 4 | 4 | — |
| Barcode | 4 | 4 | — |
| Book | 7 | 4 | IsbnCode, Author, Publisher, Genre |
| BookCopy | 5 | 5 | BookEdition, Barcode |
| BookEdition | 6 | 5 | Book |
| Customer | 6 | 4 | Address |
| DiscountPolicy | 6 | 4 | — |
| Employee | 6 | 4 | — |
| Genre | 4 | 4 | — |
| GoodsReceipt | 6 | 4 | PurchaseOrder, ReceiptLine |
| Inventory | 5 | 5 | BookCopy |
| Invoice | 6 | 4 | SalesOrder |
| InvoiceLine | 6 | 4 | SalesLine |
| IsbnCode | 4 | 4 | — |
| Package | 6 | 4 | BookCopy |
| Payment | 6 | 4 | Invoice |
| PickingItem | 5 | 4 | BookCopy |
| PickingList | 5 | 4 | SalesOrder, PickingItem |
| Publisher | 4 | 4 | Address |
| PurchaseLine | 5 | 4 | BookEdition |
| PurchaseOrder | 6 | 4 | Supplier, PurchaseLine |
| Rack | 5 | 4 | Shelf |
| ReceiptLine | 5 | 4 | BookCopy |
| ReorderRule | 5 | 4 | BookEdition |
| Reservation | 6 | 4 | Customer, BookEdition |
| ReturnItem | 5 | 4 | BookCopy |
| ReturnRequest | 6 | 4 | Customer |
| SalesLine | 5 | 4 | BookCopy |
| SalesOrder | 6 | 4 | Customer, SalesLine |
| Shelf | 5 | 4 | BookCopy |
| Shipment | 7 | 4 | Customer, Package |
| StockMovement | 6 | 4 | BookCopy |
| Supplier | 6 | 4 | Address |
| TaxPolicy | 5 | 4 | — |
| Warehouse | 5 | 4 | Address, Zone |
| WarehouseReport | 6 | 4 | Inventory |
| WarehouseService | 4 | 15 | BookEdition, BookCopy |
| WorkShift | 6 | 4 | Employee |
| Zone | 5 | 4 | Rack |

### Исключения (13)

- WarehouseException
- InvalidIsbnException
- InvalidBarcodeException
- InvalidAddressException
- BookUnavailableException
- CapacityExceededException
- InvalidOrderStateException
- InsufficientStockException
- PaymentDeclinedException
- InvalidReturnException
- SupplierInactiveException
- EmployeeUnavailableException
- InvalidPriceException

### Итоговая статистика модели

Показатель | Значение
---|---:
Классы предметной области | 41
Поля | 220
Методы | 178
Ассоциации | 45
Классы исключений | 13

## Сборка и тесты из консоли

Требуется CMake ≥ 3.16 и компилятор C++17 (GCC, Clang или MSVC).

```sh
cd lab2
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure   # или напрямую: ./build/warehouse_tests
./build/warehouse                            # консольное меню
```

Опции CMake:

| Опция | По умолчанию | Назначение |
|---|---|---|
| `-DWAREHOUSE_COVERAGE=ON` | OFF | Инструментирование покрытия (`--coverage`, только GCC). |
| `-DWAREHOUSE_STATIC=ON` | OFF | Статическая линковка `warehouse` для автономного релиза. |

Покрытие локально (GCC + lcov или gcovr):

```sh
cmake -S . -B build -DWAREHOUSE_COVERAGE=ON && cmake --build build && ctest --test-dir build
gcovr --root . --filter src/ --filter include/ build
```

Статический анализ:

```sh
cppcheck --enable=warning,style,performance,portability --std=c++17 \
         --suppress=missingIncludeSystem --suppress=useStlAlgorithm \
         --error-exitcode=1 -I include/warehouse src app
```

## CI/CD

Workflow [`.github/workflows/lab2-ci.yml`](../.github/workflows/lab2-ci.yml) на каждый push
в `feature2`/`main` и на pull request в `main`:

1. **lint** — `cppcheck` по `src/` и `app/`; любое предупреждение валит сборку.
2. **test** — сборка с покрытием, `ctest`, `lcov`; покрытие строк ниже 90 % валит сборку.
   Отчёт `coverage.info` прикладывается как артефакт workflow.
3. **release** (только push, после успешных lint и test) — собирает автономные бинарники
   `warehouse-windows-x64.exe` (MinGW, `-static`) и `warehouse-linux-x64` (`-static`),
   проверяет запуск и публикует их в **Releases** с тегом `lab2-v1.0.<номер сборки>`.

Артефакт из Releases запускается без установленных компиляторов и библиотек:
скачать файл → запустить в терминале → управлять через цифровое меню.
