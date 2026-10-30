# Домашняя работа 5 · CMake и GoogleTest

Пять самостоятельных проектов по уровням I–V. Каждый следующий уровень
показывает отдельный шаг развития программы, а все необходимые ему файлы
находятся в его папке. Для сборки одного уровня соседние папки не нужны.

Условия взяты из презентации «Задания OOP_05 (1).pptx», слайды 1–5.
Функции среднего арифметического сохранены из предыдущих работ:
`first::average` вычисляет обычное среднее, `second::average` с вероятностью
1/2 прибавляет к нему случайное целое число от 1 до 1000.

## Навигация

| Уровень | Папка и инструкция | Что реализовано |
|:--|:--|:--|
| 5.I | [level_1](level_1/README.md) | Обычные функции для `int`, статическая библиотека рядом с `main.cpp` |
| 5.II | [level_2](level_2/README.md) | Статическая библиотека вынесена в `lib/` со своим CMake |
| 5.III | [level_3](level_3/README.md) | GoogleTest в `tests/`, два способа запуска, провальные тесты и сравнение `EXPECT` / `ASSERT` |
| 5.IV | [level_4](level_4/README.md) | Опция `BUILD_TESTS` включает и отключает тесты |
| 5.V | [level_5](level_5/README.md) | Шаблонная библиотека, разные типы аргументов и результата |

## Структура

```text
lesson5/
├── README.md                   # Общая инструкция
├── level_1/
│   ├── CMakeLists.txt
│   ├── README.md
│   ├── main.cpp
│   ├── average.h
│   └── average.cpp
├── level_2/
│   ├── CMakeLists.txt
│   ├── README.md
│   ├── main.cpp
│   └── lib/                    # CMakeLists.txt, average.h, average.cpp
├── level_3/
│   ├── CMakeLists.txt
│   ├── README.md
│   ├── main.cpp
│   ├── lib/                    # Статическая библиотека для int
│   └── tests/                  # CMakeLists.txt, average_tests.cpp
├── level_4/                    # Структура как в III, добавлена BUILD_TESTS
└── level_5/
    ├── CMakeLists.txt
    ├── README.md
    ├── main.cpp
    ├── lib/                    # CMakeLists.txt, average.h с шаблонами
    └── tests/                  # CMakeLists.txt, average_tests.cpp
```

## Быстрый запуск

Все команды ниже выполняются в PowerShell из папки `lesson5`.
Нужны компилятор C++17, CMake и средство сборки. Для приведённых команд
используется MinGW (`g++`, `mingw32-make`) и CMake в `PATH`.
Для команды `ctest --test-dir` нужен CMake 3.20 или новее.

Если инструменты не найдены, на этом компьютере их можно подключить так:

```powershell
$cmakeBin = 'C:/Program Files (x86)/Microsoft Visual Studio/18/BuildTools/Common7/IDE/CommonExtensions/Microsoft/CMake/CMake/bin'
$env:Path = "C:/msys64/ucrt64/bin;$cmakeBin;$env:Path"
```

Сборка каждого уровня в собственную папку:

```powershell
foreach ($level in 1..5) {
    cmake -S "level_$level" -B "build/level_$level" -G "MinGW Makefiles"
    if ($LASTEXITCODE -ne 0) { throw "Configure failed: level $level" }
    cmake --build "build/level_$level" --parallel
    if ($LASTEXITCODE -ne 0) { throw "Build failed: level $level" }
}
```

Примеры запуска:

```powershell
"2 5" | ./build/level_1/main.exe
"2 5" | ./build/level_2/main.exe
"2 5" | ./build/level_3/main.exe
"2 5" | ./build/level_4/main.exe
"2 5 2.5 6.5" | ./build/level_5/main.exe
```

На уровнях I–IV вводятся два `int`, обычное среднее для `2 5` равно `3`.
На уровне V вводятся два `int`, затем два `double`.
Промежуточное среднее случайной функции на уровне V имеет тип результата `T2`:
для `int → double` сохраняется дробная часть, например `3.5` для чисел `2 5`.
Значения со случайной прибавкой могут отличаться при каждом запуске.

## Тесты

На уровне III тесты подключены всегда. На уровнях IV–V они включены
по умолчанию и управляются опцией `BUILD_TESTS`.
При первой настройке GoogleTest 1.15.2 загружается через CMake.
Для работы без загрузки укажите путь к его распакованным исходникам:

```powershell
cmake -S level_3 -B build/level_3 -G "MinGW Makefiles" -DFETCHCONTENT_SOURCE_DIR_GOOGLETEST="C:/path/to/googletest-1.15.2"
```

Два способа запуска на примере уровня III:

```powershell
./build/level_3/tests/average_tests.exe
ctest --test-dir build/level_3 --output-on-failure
```

Аналогично запускаются тесты уровней IV и V: замените `level_3` на нужный.
Случайные результаты проверяются по допустимому диапазону, без требования
получить конкретное случайное число или точную частоту выпадений.

Намеренно провальные тесты запускаются отдельно:

```powershell
./build/level_3/tests/average_tests.exe --gtest_also_run_disabled_tests --gtest_filter="FailureDemo.*"
```

`ExpectContinues` выдаёт две ошибки: после первой проверки тест продолжается.
`AssertStops` выдаёт одну: `ASSERT` завершает текущий тест при первой ошибке.
Ожидаемый код возврата демонстрации — `1`. В обычном запуске эти два теста
отключены префиксом `DISABLED_` и не мешают проверке библиотеки.

## Сборка без тестов

```powershell
cmake -S level_4 -B build/level_4-no-tests -G "MinGW Makefiles" -DBUILD_TESTS=OFF
cmake --build build/level_4-no-tests --parallel

cmake -S level_5 -B build/level_5-no-tests -G "MinGW Makefiles" -DBUILD_TESTS=OFF
cmake --build build/level_5-no-tests --parallel
```

При `OFF` GoogleTest не подключается и не загружается, исполняемый файл
тестов не создаётся. Для проверки этого режима используйте новую папку
сборки, чтобы в ней не оставались файлы от предыдущего запуска с тестами.

Каждый уровень собирается через собственный `CMakeLists.txt`.
Если терминал открыт внутри уровня, например `lesson5/level_5`, используйте
`cmake -S . -B build` и `ctest --test-dir build --output-on-failure`.
При запуске из общей папки `lesson5` используйте пути из примеров выше.
Исходники и результаты сборки хранятся раздельно; `build*/` исключены из Git.

## Результат проверки

Все пять уровней собраны и запущены из терминала с MinGW и C++17.
На уровнях III и IV проходят по четыре теста, на V — пять,
как напрямую, так и через CTest. Провальные демонстрации проверены отдельно:
две ошибки у `EXPECT`, одна у `ASSERT`, код возврата `1`.

Для IV и V проверены чистые сборки с `BUILD_TESTS=OFF`: GoogleTest
и исполняемый файл тестов отсутствуют.
Для тестирования использованы локальные исходники GoogleTest 1.15.2,
переданные через `FETCHCONTENT_SOURCE_DIR_GOOGLETEST`.
