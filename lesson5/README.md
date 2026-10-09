Один итоговый вариант после последовательных изменений 5.I–5.V. Номера заданий указаны в комментариях. В 5.I библиотека находилась рядом с main; в 5.II перенесена в lib; в 5.V функции заменены шаблонами из lesson2.

Сборка и запуск из lesson5:
```powershell
$env:Path = 'C:/msys64/ucrt64/bin;C:/Program Files (x86)/Microsoft Visual Studio/18/BuildTools/Common7/IDE/CommonExtensions/Microsoft/CMake/CMake/bin;' + $env:Path
cmake -S . -B build -G "MinGW Makefiles" -DBUILD_TESTS=ON
cmake --build build
"2 6" | ./build/main.exe
```

5.III. Тесты двумя способами и демонстрация провалов:
```powershell
./build/tests/average_tests.exe
ctest --test-dir build --output-on-failure
./build/tests/average_tests.exe --gtest_also_run_disabled_tests --gtest_filter="FailureDemo.*"
```

EXPECT сообщает две ошибки, ASSERT — одну. Для 5.IV выключить тесты: заменить ON на OFF и повторить сборку. При первом включении тестов скачивается GoogleTest.
