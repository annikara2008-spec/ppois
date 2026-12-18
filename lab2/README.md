# Лабораторная работа 2 — «Книжный склад»

Объектная модель склада книжного магазина на C++17: 41 класс предметной области,
13 классов исключений, сервис `WarehouseService` и консольное приложение-меню.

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
