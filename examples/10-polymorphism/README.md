# Примеры к лекции 10: полиморфизм

Все примеры используют C++20. Из корня репозитория собрать программы без намеренных ошибок можно так:

```sh
cmake -S examples/10-polymorphism -B /tmp/itmo-lecture-10-build -DCMAKE_CXX_COMPILER=clang++
cmake --build /tmp/itmo-lecture-10-build
/tmp/itmo-lecture-10-build/dynamic-binding
```

В сборке включены `-Wall -Wextra -pedantic`. Каждая программа — отдельная цель CMake с именем исходного файла без `.cpp`.

Код следует стилю из лекции 1: функции, методы и типы — `PascalCase`, переменные — `snake_case`, поля класса — с `_` на конце. Форматирование — `clang-format --style="{BasedOnStyle: Google, IndentWidth: 4, AccessModifierOffset: -4}"`.

## Примеры

- `static-binding` и `dynamic-binding` — один и тот же код без `virtual` и с ним.
- `named-shapes.hpp` и `runtime-choice` — объект выбирается случайно при запуске, поэтому функцию можно выбрать только во время выполнения.
- `slicing-virtual` — срезка теряет виртуальное поведение.
- `logger.hpp`, `file-logger.hpp` и `report` — логгеры с виртуальными функциями `Log` и `Flush` и виртуальным деструктором. Деструктор объявлен последним, поэтому слоты `Log` и `Flush` в таблице первые, как на схемах. `ConsoleLogger` замещает только `Log`, `FileLogger` — обе. `report` создаёт файл `log.txt` в текущем каталоге.
- `vptr-size` — размер объекта с vptr и без него.
- `default-arguments` — функция выбирается по объекту, а аргумент по умолчанию — по типу выражения при компиляции.
- `non-virtual-destructor` **намеренно содержит неопределённое поведение**: объект удаляется через указатель на базу с невиртуальным деструктором. `virtual-destructor` — исправленная версия.
- `virtual-in-constructor` — виртуальный вызов в конструкторе и деструкторе базы идёт в версию базы.
- `shape.hpp`, `circle.hpp`, `rectangle.hpp`, `square.hpp` и `shapes-collection` — абстрактный класс и коллекция полиморфных объектов.
- `logger-nvi` — идиома Non-Virtual Interface, `shape-print` — идиома virtual friend (`operator<<`).

## Примеры с намеренными ошибками

Не компилируются и в сборку не входят:

- `override-error.cpp` — `override` у функции, которая ничего не замещает;
- `final-error.cpp` — замещение `final`-функции и наследование от `final`-класса;
- `abstract-error.cpp` — создание объекта абстрактного класса.
