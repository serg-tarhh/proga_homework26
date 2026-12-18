# Библиотека сортировок

[Условие и шаблон](https://github.com/BuskoIlya/kmms_prog_2026/tree/master/2026_11_16_sort_cmake) · [Замеры](Results.md)

Проверено на Windows с MinGW GCC 16.2, CMake 4.4.1 и Ninja 1.13.2. Нужны Git и компилятор C++17 в PATH. Первый запуск скачивает GoogleTest v1.17.0 в lib/googletest. Папки lib и build исключены из Git.

Из этой папки в PowerShell выполните ` .\build.bat ` для сборки и тестов. Команда ` .\build.bat bench ` также запускает замеры и перезаписывает Results.md. Каждый размер измеряется один раз в Release. На время влияет нагрузка компьютера.

Для отдельного запуска после сборки:

```powershell
.\build\bin\test_quick.exe
ctest --test-dir build -R '^lsd\.' --output-on-failure
.\build\bin\benchmark.exe
```

Все функции объявлены в [sort.hpp](src/sort/sort.hpp). Передайте указатель на изменяемый массив int и число элементов n ≥ 0. При n = 0 допустим nullptr. Результат остаётся в массиве в порядке неубывания. В Windows DLL и программы находятся вместе в build/bin.
