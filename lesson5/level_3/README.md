# 5.III · GoogleTest и проверка библиотеки

**Задача:** добавить GoogleTest к проекту уровня II, вынести тесты
в отдельную папку, запустить их двумя способами и показать провальные проверки.

```text
level_3/
├── CMakeLists.txt
├── main.cpp
├── lib/
│   ├── CMakeLists.txt
│   ├── average.h
│   └── average.cpp
├── tests/
│   ├── CMakeLists.txt       # Загрузка GoogleTest, цель average_tests, CTest
│   └── average_tests.cpp
└── README.md
```

Библиотека по-прежнему содержит обычные функции для `int`.
Тесты проверяют среднее для положительных и отрицательных чисел,
ноль, усечение дробной части и диапазоны случайного результата.
Тесты подключены всегда: опция отключения появится на уровне IV.

## Сборка и запуск

Команды PowerShell из этой папки. Нужны CMake и MinGW в `PATH`.
Первичная настройка загружает GoogleTest 1.15.2.

```powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build --parallel
"2 5" | ./build/main.exe
```

Если исходники GoogleTest уже скачаны, добавьте к команде настройки
`-DFETCHCONTENT_SOURCE_DIR_GOOGLETEST="C:/path/to/googletest-1.15.2"`.

## Два способа запуска тестов

Напрямую:

```powershell
./build/tests/average_tests.exe
```

Через CTest (CMake 3.20+):

```powershell
ctest --test-dir build --output-on-failure
```

В обычном режиме должны пройти четыре теста. Ещё два намеренно провальных
теста отключены с помощью префикса `DISABLED_`.

## Демонстрация EXPECT и ASSERT

```powershell
./build/tests/average_tests.exe --gtest_also_run_disabled_tests --gtest_filter="FailureDemo.*"
```

| Тест | Первая проверка | Вторая проверка | Результат |
|:--|:--|:--|:--|
| `ExpectContinues` | `EXPECT_EQ(4, 0)` | `EXPECT_EQ(4, 1)` выполняется | Две ошибки |
| `AssertStops` | `ASSERT_EQ(4, 0)` | Следующий `EXPECT_EQ` не выполняется | Одна ошибка |

Оба теста завершаются неуспешно, программа возвращает `1`.
`EXPECT` позволяет продолжить текущий тест после ошибки.
`ASSERT` завершает текущую тестовую функцию после ошибки;
следующий тест в наборе всё равно запускается.

[Все уровни](../README.md) · [Следующий: опция BUILD_TESTS](../level_4/README.md)
