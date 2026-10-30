# 5.IV · Включение и отключение тестов

**Задача:** добавить в проект уровня III опцию управления сборкой тестов.
В корневом `CMakeLists.txt` этого уровня объявлена опция `BUILD_TESTS`,
по умолчанию `ON`. Подключение `tests/` находится внутри `if(BUILD_TESTS)`.

```text
level_4/
├── CMakeLists.txt          # Опция BUILD_TESTS
├── main.cpp
├── lib/
│   ├── CMakeLists.txt      # Статическая библиотека
│   ├── average.h          # Обычные функции для int
│   └── average.cpp
├── tests/
│   ├── CMakeLists.txt      # GoogleTest 1.15.2
│   └── average_tests.cpp
└── README.md
```

## С тестами

Команды PowerShell из этой папки. Нужны CMake и MinGW в `PATH`.

```powershell
cmake -S . -B build -G "MinGW Makefiles" -DBUILD_TESTS=ON
cmake --build build --parallel
"2 5" | ./build/main.exe
./build/tests/average_tests.exe
ctest --test-dir build --output-on-failure
```

Четыре обычных теста должны пройти. GoogleTest загружается при настройке.
Чтобы использовать локальные исходники, добавьте к первой команде
`-DFETCHCONTENT_SOURCE_DIR_GOOGLETEST="C:/path/to/googletest-1.15.2"`.

## Без тестов

```powershell
cmake -S . -B build-no-tests -G "MinGW Makefiles" -DBUILD_TESTS=OFF
cmake --build build-no-tests --parallel
"2 5" | ./build-no-tests/main.exe
```

В новой папке `build-no-tests` создаются только библиотека и программа:
GoogleTest не подключается и не загружается, `average_tests.exe` отсутствует.
Разные папки сборки позволяют сравнить оба режима без старых артефактов.

## Провальные проверки

```powershell
./build/tests/average_tests.exe --gtest_also_run_disabled_tests --gtest_filter="FailureDemo.*"
```

`EXPECT` сообщает две ошибки и продолжает тест. `ASSERT` сообщает одну
и завершает текущий тест. Код возврата этой демонстрации — `1`.
При обычном запуске обе демонстрации отключены.

[Все уровни](../README.md) · [Следующий: шаблонная библиотека](../level_5/README.md)
