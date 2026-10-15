# Домашнее задание 5 — уровень V

Один итоговый проект: шаги I–V последовательно дополняют друг друга.
Шаблонные функции взяты из lesson2, пространства имён first и second сохранены.

## Структура

```text
lesson5/
├── main.cpp                 # Основная программа
├── CMakeLists.txt           # Сборка и опция BUILD_TESTS
├── lib/
│   ├── average.h            # Обычная функция и функция с рандомом
│   └── CMakeLists.txt       # Подключение шаблонной библиотеки
└── tests/
    ├── average_tests.cpp    # Тесты и демонстрация EXPECT / ASSERT
    └── CMakeLists.txt       # Подключение GoogleTest и сборка тестов
```

5.I — сборка CMake; 5.II — библиотека в lib; 5.III — GoogleTest;
5.IV — отключаемые тесты; 5.V — шаблонные функции в заголовке.
Для шаблонной библиотеки используется INTERFACE.

## Сборка и запуск

Команды PowerShell из lesson5. Нужны CMake и MinGW в PATH.
На этом компьютере их можно подключить для текущего терминала:

```powershell
$cmakeBin = 'C:/Program Files (x86)/Microsoft Visual Studio/18/BuildTools/Common7/IDE/CommonExtensions/Microsoft/CMake/CMake/bin'
$env:Path = "C:/msys64/ucrt64/bin;$cmakeBin;$env:Path"
cmake -S . -B build -G "MinGW Makefiles" -DBUILD_TESTS=ON
cmake --build build
"2 5 2.5 6.5" | ./build/main.exe
```

Ввод: два int, затем два double. Программа выводит четыре подписанных результата:
обычное среднее и среднее с рандомом для int → double и double → int.
В функции с рандомом промежуточное среднее имеет тип T1, как в lesson2:
для int → double среднее 2 и 5 равно 3 до случайной прибавки.

## Тесты — два способа запуска

При первой сборке с BUILD_TESTS=ON CMake скачивает GoogleTest 1.15.2.
При наличии локальной копии к команде настройки можно добавить
`-DFETCHCONTENT_SOURCE_DIR_GOOGLETEST="путь/к/googletest"`.

```powershell
./build/tests/average_tests.exe
ctest --test-dir build --output-on-failure
```

Проверяются целые и дробные числа, преобразования типов и диапазоны случайного результата.
Два намеренно провальных теста отключены при обычном запуске. Запуск демонстрации:

```powershell
./build/tests/average_tests.exe --gtest_also_run_disabled_tests --gtest_filter="FailureDemo.*"
```

ExpectContinues сообщает две ошибки: EXPECT продолжает текущий тест.
AssertStops сообщает одну ошибку: ASSERT завершает текущий тест.
Оба демонстрационных теста проваливаются, код возврата — 1.

## Сборка без тестов

```powershell
cmake -S . -B build-no-tests -G "MinGW Makefiles" -DBUILD_TESTS=OFF
cmake --build build-no-tests
```

При OFF GoogleTest не скачивается и тесты не собираются. Папки сборки содержат
только автоматически созданные файлы и не входят в исходники.

Проверено с локальной копией GoogleTest 1.15.2: пять тестов проходят напрямую
и через ctest; в демонстрации EXPECT выдаёт две ошибки, ASSERT — одну.
Сборка с BUILD_TESTS=OFF и вывод основной программы также проверены.
