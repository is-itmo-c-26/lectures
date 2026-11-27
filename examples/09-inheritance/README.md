# Примеры к лекции 9: наследование

Все примеры используют C++20. Из корня репозитория собрать программы без намеренных ошибок можно так:

```sh
cmake -S examples/09-inheritance -B /tmp/itmo-lecture-09-build -DCMAKE_CXX_COMPILER=clang++
cmake --build /tmp/itmo-lecture-09-build
/tmp/itmo-lecture-09-build/student-use
```

В сборке включены `-Wall -Wextra -pedantic`. Каждая программа — отдельная цель CMake с именем исходного файла без `.cpp`.

Код следует стилю из лекции 1: функции, методы и типы — `PascalCase`, переменные — `snake_case`, поля класса — с `_` на конце. Форматирование — `clang-format --style="{BasedOnStyle: Google, IndentWidth: 4, AccessModifierOffset: -4}"`.

## Примеры

- `person.hpp`, `student.hpp`, `budget-student.hpp`, `employee.hpp`, `intern.hpp` — иерархия `Person` → `Student` → `BudgetStudent`, `Person` → `Employee` и `Intern` с базами `Employee` и `Student`. `student-use`, `is-a` и `slicing` используют эти заголовки.
- `slicing` печатает размеры объектов. Они зависят от стандартной библиотеки: в libstdc++ (Godbolt, GCC) `std::string` занимает 32 байта, в libc++ (Clang на macOS) — 24.
- `construction-order` показывает порядок конструкторов и деструкторов базы, поля и наследника.
- `protected-access` — доступ наследника к `protected`-полям.
- `rectangle-square` и `square-rectangle` — два неудачных варианта иерархии квадрата и прямоугольника (нарушение принципа подстановки Лисков).
- `intern-qualified` и `intern-name` — два способа снять неоднозначность `Name` при множественном наследовании: явно указать базу или объявить свой метод.
- `virtual-bases.hpp` и `virtual-intern` — виртуальное наследование: `Employee` и `Student` делят один подобъект `Person`, и его создаёт сам `Intern`. Эти `Employee` и `Student` — отдельные версии классов, не смешивайте их с `employee.hpp` и `student.hpp`.

## Пример с намеренной ошибкой

`intern-ambiguity-error.cpp` — неоднозначный `Name` у `Intern`. Не компилируется и в сборку не входит.
