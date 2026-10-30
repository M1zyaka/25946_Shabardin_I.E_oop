# 5.V · Шаблонная библиотека

**Задача:** заменить обычные функции уровня IV шаблонными,
сохранив отдельные папки библиотеки и тестов, а также опцию `BUILD_TESTS`.
В эту папку перенесён существовавший итоговый вариант домашней работы.

```text
level_5/
├── CMakeLists.txt
├── main.cpp
├── lib/
│   ├── CMakeLists.txt       # INTERFACE-библиотека average
│   └── average.h           # Определения шаблонов
├── tests/
│   ├── CMakeLists.txt
│   └── average_tests.cpp
└── README.md
```

## Как работают шаблоны

Вызов `average<T1, T2>(a, b)` задаёт `T1` как тип аргументов,
`T2` как тип результата. Пространства имён `first` и `second` сохранены.
Определения шаблонов находятся в заголовке, чтобы компилятор видел их
при подстановке типов. Поэтому отдельный `average.cpp` не нужен,
а CMake-библиотека имеет тип `INTERFACE`.

| Вызов | Обычный результат | Результат с рандомом |
|:--|:--|:--|
| `average<int, double>(2, 5)` | `3.5` | `3.5` плюс целое от `0` до `1000` |
| `average<double, int>(2.5, 6.5)` | `4` | Целое от `4` до `1004` |
| `average<double, double>(2.5, 6.5)` | `4.5` | `4.5` плюс целое от `0` до `1000` |

В `second::average` промежуточное среднее имеет тип результата `T2`.
При `T2=double` дробная часть сохраняется даже для аргументов `int`.
При `T2=int` среднее усекается до случайной прибавки. Прибавка равна нулю
с вероятностью 1/2, иначе выбирается целое от 1 до 1000.

## Сборка и запуск

Команды PowerShell из этой папки. Нужны CMake и MinGW в `PATH`.

```powershell
cmake -S . -B build -G "MinGW Makefiles" -DBUILD_TESTS=ON
cmake --build build --parallel
"2 5 2.5 6.5" | ./build/main.exe
```

Вводятся два `int`, затем два `double`. Выводятся четыре подписанных
результата: обычное и случайное среднее для `int → double` и `double → int`.
Обычные результаты в этом примере — `3.5` и `4`.

## Проверка библиотеки

```powershell
./build/tests/average_tests.exe
ctest --test-dir build --output-on-failure
```

Пять обычных тестов проверяют целые и дробные числа, преобразования типов,
сохранение дробной части при `int → double` для положительного и отрицательного
среднего, усечение при `T2=int` и диапазоны случайного результата.
При первой настройке CMake загружает GoogleTest 1.15.2.
Для локальной копии добавьте к команде настройки
`-DFETCHCONTENT_SOURCE_DIR_GOOGLETEST="C:/path/to/googletest-1.15.2"`.

Отдельная демонстрация провальных проверок:

```powershell
./build/tests/average_tests.exe --gtest_also_run_disabled_tests --gtest_filter="FailureDemo.*"
```

У `EXPECT` будут две ошибки, у `ASSERT` — одна. Код возврата — `1`.
Эти два теста отключены при обычном запуске.

## Без тестов

```powershell
cmake -S . -B build-no-tests -G "MinGW Makefiles" -DBUILD_TESTS=OFF
cmake --build build-no-tests --parallel
"2 5 2.5 6.5" | ./build-no-tests/main.exe
```

GoogleTest не подключается и не загружается. Собирается только программа,
использующая заголовочную библиотеку.

[Все уровни](../README.md)
