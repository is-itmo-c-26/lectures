# Примеры к лекции 11: перегрузка операторов

Все примеры используют C++20. Из корня репозитория собрать программы без намеренных ошибок можно так:

```sh
cmake -S examples/11-operator-overloading -B /tmp/itmo-lecture-11-build -DCMAKE_CXX_COMPILER=clang++
cmake --build /tmp/itmo-lecture-11-build
/tmp/itmo-lecture-11-build/rational-addition-use
```

В сборке включены `-Wall -Wextra -pedantic`. Каждая программа — отдельная цель CMake с именем исходного файла без `.cpp`.

Код следует стилю из лекции 1: функции, методы и типы — `PascalCase`, переменные — `snake_case`, поля класса — с `_` на конце. Форматирование — `clang-format --style="{BasedOnStyle: Google, IndentWidth: 4, AccessModifierOffset: -4}"`.

## Метод или свободная функция

`member-operator.cpp` и `free-operator.cpp` — один и тот же `operator+` для `Point`: методом класса и свободной функцией. В них нет `main`, CMake их только компилирует.

## Rational

`rational.hpp` продолжает `Rational` из лекции 8: тот же `explicit`-конструктор, `NormalizeRational` из `normalize-rational.hpp` и методы `Numerator()` и `Denominator()`. Инвариант: дробь сокращена, знаменатель положителен, ноль — `0/1`. В классе объявлены операторы-методы: `+=` и `++` меняют саму дробь, а преобразование в `double` бывает только методом. Свободные операторы `+`, `==`, `<=>`, `<<` и `>>` объявлены в `rational-operators.hpp`.

Каждый оператор реализован в своём файле, их собирает библиотека CMake `rational`. Ссылки Godbolt собирают клиент вместе с нужными реализациями через `extra-sources`.

- `rational-add.cpp` и `rational-addition-use` — `+=` и `+`, выраженный через `+=`.
- `member-plus-error.cpp` **намеренно не компилируется**: при неявном конструкторе метод `operator+` принимает `number + 1`, но не `1 + number`.
- `rational-output.cpp` и `rational-output-use` — вывод и цепочки `=` и `<<`. Копирующее присваивание генерирует компилятор, его писали вручную в лекции 8.
- `rational-input.cpp` и `rational-input-use` — ввод в формате `числитель/знаменатель`. При неверном формате или нулевом знаменателе выставляется `failbit`, дробь не меняется.
- `rational-equality.cpp`, `rational-three-way.cpp` и `rational-comparison-use` — `==` и `<=>`. Остальные сравнения компилятор C++20 выражает через них. В `<=>` произведения считаются в `long long`.
- `default-order` — `operator<=> = default` для дроби сравнивает поля и ошибочно считает `1/2 < 1/3`. `==` по умолчанию для `Rational` подошёл бы: из-за инварианта равные дроби имеют равные поля.
- `rational-increment.cpp` и `rational-increment-use` — префиксный `++` через `+= Rational{1}` и постфиксный через префиксный.
- `rational-conversion.cpp` и `rational-conversion-use` — `explicit operator double`. `implicit-double-error.cpp` **намеренно не компилируется**: неявное преобразование запрещено.

Переполнение `int` в `+=` и `++` не проверяется: числа в примерах маленькие. Например, `Rational{1, 65536} += Rational{1, 65536}` переполнит `65536 * 65536`. Ввод `-2147483648/-1` проходит проверки `>>`, и исключение `NormalizeRational` вылетает из оператора. `NormalizeRational` бросает исключение, если знаменатель нулевой или сокращённая дробь не помещается в `int`.

## friend

`friend-function.cpp` — минимальный пример: класс `Wallet` объявляет функцию `PrintMoney` другом, и ей доступно закрытое поле.

`friend-output.cpp` — самостоятельный вариант `Rational` без `Numerator()` и `Denominator()`: `operator<<` объявлен другом и определён прямо в классе, но остаётся свободной функцией. Не собирайте его вместе с `rational.hpp`.

## Индексирование, функторы и RAII

- `int-array.hpp` и `int-array-use` — `IntArray` из лекции 8 на `std::vector`, метод `At` заменён двумя `operator[]`: обычным и `const`.
- `multiplier.hpp` и `functor-use` — функтор с `operator()`. `std::transform` применяет его к каждому элементу вектора.
- `point.hpp`, `point-ptr.hpp`, `point-ptr-access.cpp` и `point-ptr-use` — RAII-обёртка `PointPtr` над точкой из `new` с операторами `*` и `->`. Копирование запрещено, иначе две копии удалили бы точку дважды. В прикладном коде для этого есть `std::unique_ptr`.

## Источники

Лекция основана на версии из ветки `main` («Перегрузка операторов»), которая переносит исходную [презентацию](https://docs.google.com/presentation/d/14JylCkORlmfPvXOP9rV8Qtup1Js-lVg6ijmNCRoNCPo/edit). Справочные разделы C++20 N4861: [перегрузка операторов](https://timsong-cpp.github.io/cppwp/n4861/over.oper), [преобразования типа](https://timsong-cpp.github.io/cppwp/n4861/class.conv.fct), [сравнения по умолчанию](https://timsong-cpp.github.io/cppwp/n4861/class.compare), [переписывание сравнений](https://timsong-cpp.github.io/cppwp/n4861/over.match.oper).
