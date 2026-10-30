# 5.II · Библиотека в отдельной папке

**Задача:** вынести библиотеку уровня I в поддиректорию проекта.

```text
level_2/
├── CMakeLists.txt     # add_subdirectory(lib), программа main и её зависимости
├── main.cpp
├── lib/
│   ├── CMakeLists.txt # Статическая библиотека average и путь к заголовку
│   ├── average.h
│   └── average.cpp
└── README.md
```

Функции для `int` сохранены: `first::average` вычисляет целое среднее,
`second::average` с вероятностью 1/2 добавляет к нему целое от 1 до 1000.
`main.cpp` подключает `average.h` через путь, который библиотека передаёт
потребителям с помощью `target_include_directories(... PUBLIC ...)`.

## Сборка и запуск

Команды PowerShell из этой папки. Нужны CMake и MinGW в `PATH`.

```powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build --parallel
"2 5" | ./build/main.exe
```

Для `2 5` обычный результат — `3`, случайный — от `3` до `1003`.
GoogleTest пока не подключается. Все исходники находятся в этой папке,
уровень I для сборки не требуется.

[Все уровни](../README.md) · [Следующий: GoogleTest](../level_3/README.md)
