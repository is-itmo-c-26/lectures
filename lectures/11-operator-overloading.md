---
title: "Лекция 11. Перегрузка операторов"
---

::: {.content-visible unless-format="revealjs"}

[Открыть слайды](../slides/lectures/11-operator-overloading.html){.btn .btn-outline-primary target="_blank"}

:::

## План лекции

- Перегрузка операторов: метод или свободная функция
- Сложение и присваивание: `+=`, `+`, `=`
- Ввод и вывод: `<<` и `>>`
- Сравнения: `==` и `<=>`
- Инкремент и преобразование типа
- `friend`
- Индексирование и функторы
- RAII и операторы `*` и `->`

## Операторы

- Арифметические:
  - унарные: `+ - ++ --` (префиксные), `++ --` (постфиксные)
  - бинарные: `+ - * / % += -= *= /= %=`
- Битовые: `~ & | ^ << >> &= |= ^= <<= >>=`
- Логические: `! && ||`
- Сравнения: `== != < > <= >= <=>`

## Операторы

- Присваивание: `=`
- Специальные: `* & -> ->* .* , . ::`
- Скобки: `[] ()`
- Приведение типа: `(type)`
- Тернарный оператор: `x ? y : z`
- Работа с памятью: `new new[] delete delete[]`

## Перегрузка операторов

Зачем: `a + b + c` читается лучше, чем `Add(Add(a, b), c)`.

**Перегрузка не должна противоречить здравому смыслу:** `+` складывает, `==` сравнивает.

- Оператор — функция, имя которой состоит из слова `operator` и знака: `operator+`, `operator==`, `operator<<`.
- Его объявляют методом класса или **свободной функцией** — обычной функцией вне класса.
- Хотя бы один операнд — класс или перечисление: `int + int` перегрузить нельзя.
- `=`, `[]`, `()`, `->` — только методы класса.
- `::`, `.`, `.*`, `?:` перегружать нельзя, новые операторы создавать нельзя.
- Приоритет, ассоциативность и число операндов не меняются.
- Перегружать можно, но крайне не рекомендуется:
  - `&&` и `||` — вычисляются оба операнда, короткого вычисления больше нет;
  - `,` и унарный `&` (взятие адреса) — код, который на них рассчитывает, ведёт себя неожиданно;
  - `operator new` и `operator delete` — меняют выделение памяти для класса или всей программы, это нужно лишь при особом управлении памятью.

## Вызов перегруженного оператора {.compact-code .compact-table}

| Выражение | Метод класса | Свободная функция |
|---|---|---|
| `-a` | `a.operator-()` | `operator-(a)` |
| `a + b` | `a.operator+(b)` | `operator+(a, b)` |
| `a = b` | `a.operator=(b)` | — |
| `a(b)` | `a.operator()(b)` | — |
| `a[b]` | `a.operator[](b)` | — |
| `a++` | `a.operator++(0)` | `operator++(a, 0)` |

У метода левый операнд — `*this`. У свободной функции все операнды — параметры.

:::: {.columns}

::: {.column width="50%"}

**Метод класса:** `a + b` — это `a.operator+(b)`

```{.cpp filename="member-operator.cpp"}
{{< include ../examples/11-operator-overloading/member-operator.cpp >}}
```

:::

::: {.column width="50%"}

**Свободная функция:** `a + b` — это `operator+(a, b)`

```{.cpp filename="free-operator.cpp"}
{{< include ../examples/11-operator-overloading/free-operator.cpp >}}
```

:::

::::

## `Rational` {.compact-code}

```{.cpp filename="rational.hpp"}
{{< include ../examples/11-operator-overloading/rational.hpp >}}
```

Тот же `Rational`, что в лекции 8, плюс операторы-методы. `+=` и `++` меняют саму дробь, а оператор преобразования типа бывает только методом.

## Свободные операторы

```{.cpp filename="rational-operators.hpp"}
{{< include ../examples/11-operator-overloading/rational-operators.hpp >}}
```

`+`, `==` и `<=>` не меняют операнды и обращаются с левым и правым одинаково, поэтому это свободные функции. У `<<` и `>>` левый операнд — поток, а метод в класс потока не добавить. Реализуем их по очереди.

## Сложение: `+=` и `+`

```{.cpp filename="rational-add.cpp"}
{{< include ../examples/11-operator-overloading/rational-add.cpp >}}
```

`+=` меняет левый операнд, поэтому это метод. `+` создаёт новую дробь и выражается через `+=`: `lhs` уже копия, её и меняем. `-`, `*`, `/` и их составные версии пишут по той же схеме. Переполнение `int` здесь не проверяем.

::: {.notes}
Переполнение `int` в `+=` и `++` не проверяется: числа в примерах маленькие. Например, `Rational{1, 65536} += Rational{1, 65536}` переполнит `65536 * 65536`, хотя ответ `1/32768` помещается в `int`. В `<=>` произведения считаются в `long long`, в сложении — нет, чтобы не загромождать пример. Нормализацию и проверку нулевого знаменателя делает конструктор через `NormalizeRational` из лекции 8.
:::

## Сложение дробей {.compact-code}

:::: {.columns}

::: {.column width="64%"}

```{.cpp filename="rational-addition-use.cpp"}
{{< include ../examples/11-operator-overloading/rational-addition-use.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-11-addition]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="36%" .fragment}

```
5/6
1/1
```

`half + third` вызывает свободную функцию `operator+`, а `sum += ...` — метод `operator+=`.

:::

::::

## Почему `+` — свободная функция {.compact-code}

:::: {.columns}

::: {.column width="64%"}

```{.cpp filename="member-plus-error.cpp"}
{{< include ../examples/11-operator-overloading/member-plus-error.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-11-member-plus-error]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="36%" .fragment}

**Не компилируется:** `invalid operands to binary expression ('int' and 'const Rational')`.

У метода левый операнд — сам объект, его компилятор не преобразует. Свободная функция преобразует оба операнда одинаково.

:::

::::

::: {.fragment}

У нашего `Rational` конструктор `explicit`, и `1 + half` не скомпилируется в любом случае. Но `+` всё равно свободная функция: операнды равноправны, ей хватает открытого `+=`, а перегрузку `Rational + int` можно добавить, не меняя класс.

:::

## Вывод: `operator<<`

```{.cpp filename="rational-output.cpp"}
{{< include ../examples/11-operator-overloading/rational-output.cpp >}}
```

- В лекции 8 был `PrintRational`, он печатал только в `std::cout`. `<<` работает с любым потоком и встраивается в цепочку.
- Левый операнд — поток, метод в `std::ostream` не добавить, поэтому `<<` — свободная функция. Поток передают по неконстантной ссылке: вывод его меняет.
- `<<` возвращает поток, чтобы цепочка `std::cout << first << ' ' << second` продолжилась.

## Цепочки `=` и `<<` {.compact-code}

:::: {.columns}

::: {.column width="64%"}

```{.cpp filename="rational-output-use.cpp"}
{{< include ../examples/11-operator-overloading/rational-output-use.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-11-output]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="36%" .fragment}

```
1/2 1/2 1/2
```

`operator=` из лекции 8 тоже возвращает ссылку — `Rational&`, поэтому работает `third = second = first`. Для `Rational` его генерирует компилятор.

:::

::::

## Ввод: `operator>>` {.compact-code}

```{.cpp filename="rational-input.cpp"}
{{< include ../examples/11-operator-overloading/rational-input.cpp >}}
```

Если формат неверный или знаменатель нулевой, `>>` выставляет `failbit`: поток сообщает об ошибке, а дробь остаётся прежней. `if (in >> ...)` проверяет поток: после ошибки чтения он даёт `false`. Как это устроено — на слайде про `explicit`.

::: {.notes}
`>> separator` пропускает пробелы, поэтому `1 / 2` тоже читается. Ввод `-2147483648/-1` проходит проверки, и исключение из `NormalizeRational` вылетит из `>>`: исключения ещё впереди.
:::

## Чтение дроби {.compact-code}

:::: {.columns}

::: {.column width="64%"}

```{.cpp filename="rational-input-use.cpp"}
{{< include ../examples/11-operator-overloading/rational-input-use.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-11-input]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="36%" .fragment}

```
1/2
invalid input, number = 1/2
```

`std::istringstream` читает из строки так же, как `std::cin` — из консоли. `3/0` — не дробь: знаменатель нулевой, поэтому `number` не изменился.

:::

::::

## Равенство

```{.cpp filename="rational-equality.cpp"}
{{< include ../examples/11-operator-overloading/rational-equality.cpp >}}
```

- Дроби сокращены, поэтому `2/4` хранится как `1/2`, и достаточно сравнить поля.
- `!=` писать не нужно: в C++20 компилятор переписывает `a != b` в `!(a == b)`.

## Трёхстороннее сравнение `<=>`

```{.cpp filename="rational-three-way.cpp"}
{{< include ../examples/11-operator-overloading/rational-three-way.cpp >}}
```

`<=>` возвращает `std::strong_ordering`: `less`, `equal` или `greater`.

## Сравнение дробей {.compact-code}

:::: {.columns}

::: {.column width="64%"}

```{.cpp filename="rational-comparison-use.cpp"}
{{< include ../examples/11-operator-overloading/rational-comparison-use.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-11-comparison]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="36%" .fragment}

```
true true
true true
true
```

`!=`, `<` и `>=` мы не писали — их вывел компилятор. Результат `<=>` сравнивают с нулём.

:::

::::

## Сравнения в C++20

- `a != b` компилятор переписывает в `!(a == b)`.
- `a < b` — в `(a <=> b) < 0`, так же `<=`, `>` и `>=`.
- До C++20 приходилось писать все шесть операторов вручную.
- `operator<=> = default` сравнивает поля по порядку и сам добавляет `==`. Если `<=>` написан вручную, `==` нужно определить отдельно.

## Почему не всегда `= default` {.compact-code}

:::: {.columns}

::: {.column width="66%"}

```{.cpp filename="default-order.cpp"}
{{< include ../examples/11-operator-overloading/default-order.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-11-default-order]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="34%" .fragment}

```
true
```

Поля сравниваются по порядку: числители равны, а знаменатели `2 < 3`. Получается `1/2 < 1/3` — неверно.

А `==` по умолчанию для `Rational` подошёл бы: из-за инварианта равные дроби имеют равные поля.

:::

::::

## Инкремент

```{.cpp filename="rational-increment.cpp"}
{{< include ../examples/11-operator-overloading/rational-increment.cpp >}}
```

- `++number` меняет дробь и возвращает ссылку на неё. Прибавить единицу — то же, что `+= Rational{1}`.
- `number++` возвращает копию прежнего значения. Параметр `int` нужен только для того, чтобы различить формы.
- Постфиксный `++` выражают через префиксный. `--` устроен так же.

## `++number` и `number++` {.compact-code}

:::: {.columns}

::: {.column width="64%"}

```{.cpp filename="rational-increment-use.cpp"}
{{< include ../examples/11-operator-overloading/rational-increment-use.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-11-increment]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="36%" .fragment}

```
1/2 3/2
5/2 true
```

`number++` вернул `1/2`, хотя дробь уже `3/2`. `++number` вернул ссылку на сам `number`.

:::

::::

## Оператор преобразования типа {.compact-code}

```{.cpp filename="rational-conversion.cpp"}
{{< include ../examples/11-operator-overloading/rational-conversion.cpp >}}
```

:::: {.columns}

::: {.column width="64%"}

```{.cpp filename="rational-conversion-use.cpp"}
{{< include ../examples/11-operator-overloading/rational-conversion-use.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-11-conversion]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="36%" .fragment}

```
0.333333
```

Возвращаемый тип перед `operator double` не пишут: он уже указан в имени.

:::

::::

## `explicit`: только явное преобразование

```{.cpp filename="implicit-double-error.cpp"}
{{< include ../examples/11-operator-overloading/implicit-double-error.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-11-implicit-double-error]{aria-label="Open in Compiler Explorer"}

::: {.fragment}

**Не компилируется:** `no viable conversion from returned value of type 'const Rational' to function return type 'double'`.

`explicit` работает как у конструктора в лекции 8: нужно явно написать `static_cast<double>(number)`. Без `explicit` дробь молча превращалась бы в число: `int whole = half;` дало бы `0`.

Поток превращается в `bool` через `explicit operator bool`. В условии `if` явное преобразование разрешено, поэтому работает `if (input >> number)`.

:::

## `friend` {.compact-code}

**Друг класса** (`friend`) — функция или класс, которым класс открывает доступ к своим закрытым членам.

:::: {.columns}

::: {.column width="62%"}

```{.cpp filename="friend-function.cpp"}
{{< include ../examples/11-operator-overloading/friend-function.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-11-friend-function]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="38%"}

- Друга объявляют внутри класса: класс сам решает, кому доверять.
- Друг — не метод: у него нет `this`, его вызывают как обычную функцию.
- Другом может быть и целый класс: `friend class Bank;`.

::: {.fragment}

```
100
```

Без строки `friend` — ошибка: `'money_' is a private member of 'Wallet'`.

:::

:::

::::

## `friend` для оператора вывода {.compact-code .tall-code .tight-code}

:::: {.columns}

::: {.column width="75%"}

```{.cpp filename="friend-output.cpp"}
{{< include ../examples/11-operator-overloading/friend-output.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-11-friend]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="25%"}

Вариант `Rational` без `Numerator()` и `Denominator()`: `operator<<` читает закрытые поля как друг.

::: {.fragment}

```
1/2
```

Друг определён прямо в классе, но это не метод: у него нет `this`, оба операнда — параметры. Так был устроен virtual friend в лекции 10.

:::

:::

::::

## Оператор индексирования — квадратные скобки {.compact-code .tall-code}

```{.cpp filename="int-array.hpp"}
{{< include ../examples/11-operator-overloading/int-array.hpp >}}
```

Вместо метода `At` из лекции 8 — `operator[]` в двух версиях: для изменения и для чтения.

## Чтение и изменение элемента {.compact-code}

:::: {.columns}

::: {.column width="64%"}

```{.cpp filename="int-array-use.cpp"}
{{< include ../examples/11-operator-overloading/int-array-use.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-11-int-array]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="36%" .fragment}

```
42 3
```

`values[1] = 42` вызывает версию с `int&`: элемент можно менять. `view` — константная ссылка, поэтому `view[1]` вызывает `const`-версию.

:::

::::

## Функтор

```{.cpp filename="multiplier.hpp"}
{{< include ../examples/11-operator-overloading/multiplier.hpp >}}
```

**Функтор** (функциональный объект) — объект с `operator()`. Его вызывают как функцию, но он хранит состояние — множитель `factor_`. В лекции 3 `FindByOrder` получал указатель на функцию; функтор так же передают туда, где нужна функция.

## Вызов функтора {.compact-code}

:::: {.columns}

::: {.column width="64%"}

```{.cpp filename="functor-use.cpp"}
{{< include ../examples/11-operator-overloading/functor-use.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-11-functor]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="36%" .fragment}

```
42
10 20 30
```

`twice(21)` — это `twice.operator()(21)`. `std::transform` применяет функтор к каждому элементу. [Итераторы]{.not-yet} `begin()`, `end()` и [алгоритмы]{.not-yet} разберём позже.

:::

::::

## RAII

**Resource Acquisition Is Initialization** — получение ресурса есть инициализация.

- Конструктор получает ресурс: память, файл, блокировку.
- Деструктор освобождает его при любом выходе из блока: в конце блока, по `return` или [при исключении]{.not-yet}.
- Отдельно решаем, что делать при копировании владельца: правило трёх или запрет копирования.

## RAII для динамического объекта {.compact-code}

:::: {.columns}

::: {.column width="45%"}

```{.cpp filename="point.hpp"}
{{< include ../examples/11-operator-overloading/point.hpp >}}
```

:::

::: {.column width="55%"}

```{.cpp filename="point-ptr.hpp"}
{{< include ../examples/11-operator-overloading/point-ptr.hpp >}}
```

:::

::::

`PointPtr` единолично владеет точкой из `new` и удаляет её в деструкторе. Копирование запрещено: две копии удалили бы точку дважды.

## `operator*` и `operator->` {.compact-code}

:::: {.columns}

::: {.column width="40%"}

```{.cpp filename="point-ptr-access.cpp"}
{{< include ../examples/11-operator-overloading/point-ptr-access.cpp >}}
```

:::

::: {.column width="60%"}

```{.cpp filename="point-ptr-use.cpp"}
{{< include ../examples/11-operator-overloading/point-ptr-use.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-11-point-ptr]{aria-label="Open in Compiler Explorer"}

::: {.fragment}

```
10 2
```

:::

:::

::::

- `pointer->x` — это `pointer.operator->()->x`: к возвращённому указателю компилятор ещё раз применяет `->`.
- `*` и `->` — `const`-методы, но возвращают неконстантные `Point&` и `Point*`: как у `Point* const`, постоянен сам указатель, а не точка. Поэтому `pointer->x = 10` работает.
- Такая обёртка — **умный указатель**. В стандартной библиотеке есть готовый [`std::unique_ptr`]{.not-yet}.

## Типичные сигнатуры {.compact-table}

| Оператор | Как объявить | Сигнатура |
|----|--------|--------------------|
| `+=` | метод класса | `T& operator+=(const T&)` |
| `+` | свободная функция | `T operator+(T, const T&)` |
| `==` | свободная функция | `bool operator==(const T&, const T&)` |
| `<=>` | свободная функция | `std::strong_ordering operator<=>(const T&, const T&)` |
| `++x`, `x++` | метод класса | `T& operator++()`, `T operator++(int)` |
| `<<` | свободная функция | `std::ostream& operator<<(std::ostream&, const T&)` |
| `>>` | свободная функция | `std::istream& operator>>(std::istream&, T&)` |
| `[]` | метод класса | `U& operator[](std::size_t)` и `const`-версия |
| `()` | метод класса | любые параметры |
| `T` → `U` | метод класса | `explicit operator U() const` |

Метод объявляют в классе: левый операнд — `*this`, поэтому параметров на один меньше. Свободную функцию — вне класса, все операнды — параметры.

## Новые термины и ключевые слова

:::: {.columns}

::: {.column width="55%"}

**Понятия**

- перегрузка операторов
- метод класса и свободная функция
- трёхстороннее сравнение
- префиксный и постфиксный инкремент
- оператор преобразования типа
- дружественная функция
- функтор
- RAII, умный указатель

:::

::: {.column width="45%"}

**Синтаксис**

- `operator+`, `operator==` и т. д.
- `operator<=>`, `std::strong_ordering`
- `operator++(int)`
- `explicit operator double()`
- `friend`
- `operator[]`, `operator()`
- `operator*`, `operator->`

:::

::::

Встретили, но разберём позже: [`std::unique_ptr`]{.not-yet} [итераторы]{.not-yet} [алгоритмы]{.not-yet} [исключения]{.not-yet}

```{=html}
<style>
.not-yet, .not-yet code { background: #fde2ea; color: #c2185b; border-radius: 3px; font-weight: 700; }
/* Dense code slides: tighter lines keep the code and the Godbolt button on one screen. */
.reveal .slides section.tight-code pre,
.reveal .slides section.tight-code pre code,
.reveal .slides section.tight-code pre code > span { line-height: 1.12; }
/* Tables that share a slide with code or have many rows. */
.reveal .slides section.compact-table table { font-size: 0.85em; }
.reveal .slides section.compact-table table td, .reveal .slides section.compact-table table th { padding: 0.25em 0.5em; }
</style>
```

[godbolt-11-addition]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0A%23include+%3Ccompare%3E%0A%23include+%3Ciosfwd%3E%0A%0A%23include+%3Climits%3E%0A%23include+%3Cnumeric%3E%0A%23include+%3Cstdexcept%3E%0Astatic_assert(std::numeric_limits%3Cint%3E::digits+%3C%0A++++++++++++++std::numeric_limits%3Clong+long%3E::digits)%3B%0A%0Ainline+void+NormalizeRational(int%26+numerator,+int%26+denominator)+%7B%0A++++if+(denominator+%3D%3D+0)+%7B%0A++++++++throw+std::invalid_argument(%22denominator+must+be+nonzero%22)%3B%0A++++%7D%0A++++long+long+n+%3D+numerator,+d+%3D+denominator%3B%0A++++const+auto+divisor+%3D+std::gcd(n,+d)%3B%0A++++n+/%3D+divisor%3B%0A++++d+/%3D+divisor%3B%0A++++if+(d+%3C+0)+%7B%0A++++++++n+%3D+-n%3B%0A++++++++d+%3D+-d%3B%0A++++%7D%0A++++if+(n+%3C+std::numeric_limits%3Cint%3E::min()+%7C%7C%0A++++++++n+%3E+std::numeric_limits%3Cint%3E::max()+%7C%7C%0A++++++++d+%3E+std::numeric_limits%3Cint%3E::max())+%7B%0A++++++++throw+std::overflow_error(%22normalized+rational+does+not+fit+in+int%22)%3B%0A++++%7D%0A++++numerator+%3D+static_cast%3Cint%3E(n)%3B%0A++++denominator+%3D+static_cast%3Cint%3E(d)%3B%0A%7D%0A%0Aclass+Rational+%7B%0Apublic:%0A++++explicit+Rational(int+numerator+%3D+0,+int+denominator+%3D+1)%0A++++++++:+numerator_(numerator),+denominator_(denominator)+%7B%0A++++++++NormalizeRational(numerator_,+denominator_)%3B%0A++++%7D%0A%0A++++int+Numerator()+const+%7B+return+numerator_%3B+%7D%0A++++int+Denominator()+const+%7B+return+denominator_%3B+%7D%0A%0A++++Rational%26+operator%2B%3D(const+Rational%26+other)%3B%0A++++Rational%26+operator%2B%2B()%3B++++//+%2B%2Bnumber%0A++++Rational+operator%2B%2B(int)%3B++//+number%2B%2B%0A++++explicit+operator+double()+const%3B%0A%0Aprivate:%0A++++int+numerator_%3B%0A++++int+denominator_%3B%0A%7D%3B%0A%0ARational+operator%2B(Rational+lhs,+const+Rational%26+rhs)%3B%0Abool+operator%3D%3D(const+Rational%26+lhs,+const+Rational%26+rhs)%3B%0Astd::strong_ordering+operator%3C%3D%3E(const+Rational%26+lhs,+const+Rational%26+rhs)%3B%0Astd::ostream%26+operator%3C%3C(std::ostream%26+out,+const+Rational%26+number)%3B%0Astd::istream%26+operator%3E%3E(std::istream%26+in,+Rational%26+number)%3B%0A%0Aint+main()+%7B%0A++++const+Rational+half%7B1,+2%7D%3B%0A++++const+Rational+third%7B1,+3%7D%3B%0A++++Rational+sum+%3D+half+%2B+third%3B%0A++++std::cout+%3C%3C+sum+%3C%3C+!'%5Cn!'%3B%0A++++sum+%2B%3D+Rational%7B1,+6%7D%3B%0A++++std::cout+%3C%3C+sum+%3C%3C+!'%5Cn!'%3B%0A%7D%0A%0A%0A%0ARational%26+Rational::operator%2B%3D(const+Rational%26+other)+%7B%0A++++//+a/b+%2B+c/d+%3D+(a*d+%2B+c*b)+/+(b*d),+%D1%81%D0%BE%D0%BA%D1%80%D0%B0%D1%89%D0%B0%D0%B5%D1%82+%D0%BA%D0%BE%D0%BD%D1%81%D1%82%D1%80%D1%83%D0%BA%D1%82%D0%BE%D1%80%0A++++const+int+numerator+%3D%0A++++++++numerator_+*+other.denominator_+%2B+other.numerator_+*+denominator_%3B%0A++++*this+%3D+Rational%7Bnumerator,+denominator_+*+other.denominator_%7D%3B%0A++++return+*this%3B%0A%7D%0A%0ARational+operator%2B(Rational+lhs,+const+Rational%26+rhs)+%7B%0A++++lhs+%2B%3D+rhs%3B++//+lhs+%E2%80%94+%D0%BA%D0%BE%D0%BF%D0%B8%D1%8F+%D0%BB%D0%B5%D0%B2%D0%BE%D0%B3%D0%BE+%D0%BE%D0%BF%D0%B5%D1%80%D0%B0%D0%BD%D0%B4%D0%B0%0A++++return+lhs%3B%0A%7D%0A%0A%23include+%3Costream%3E%0A%0A%0A%0Astd::ostream%26+operator%3C%3C(std::ostream%26+out,+const+Rational%26+number)+%7B%0A++++out+%3C%3C+number.Numerator()+%3C%3C+!'/!'+%3C%3C+number.Denominator()%3B%0A++++return+out%3B++//+%D0%B4%D0%BB%D1%8F+%D1%86%D0%B5%D0%BF%D0%BE%D1%87%D0%BA%D0%B8:+std::cout+%3C%3C+first+%3C%3C+second%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/11-operator-overloading/rational-addition-use.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" extra-sources="../examples/11-operator-overloading/rational-add.cpp ../examples/11-operator-overloading/rational-output.cpp" -->

[godbolt-11-member-plus-error]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'class+Rational+%7B%0Apublic:%0A++++Rational(int+numerator+%3D+0,+int+denominator+%3D+1)++//+%D0%BD%D0%B5+explicit%0A++++++++:+numerator_(numerator),+denominator_(denominator)+%7B%7D%0A%0A++++Rational+operator%2B(const+Rational%26+other)+const%3B++//+%D0%BC%D0%B5%D1%82%D0%BE%D0%B4%0A%0Aprivate:%0A++++int+numerator_%3B%0A++++int+denominator_%3B%0A%7D%3B%0A%0ARational+AddRight(const+Rational%26+number)+%7B%0A++++return+number+%2B+1%3B++//+number.operator%2B(Rational%7B1%7D)%0A%7D%0A%0ARational+AddLeft(const+Rational%26+number)+%7B%0A++++return+1+%2B+number%3B++//+%D0%BE%D1%88%D0%B8%D0%B1%D0%BA%D0%B0:+%D1%83+int+%D0%BD%D0%B5%D1%82+%D0%BC%D0%B5%D1%82%D0%BE%D0%B4%D0%B0+operator%2B%0A%7D%0A'),l:'5'),(h:compiler,i:(compiler:clang2310,filters:(binary:'1',binaryObject:'1',execute:'1'),j:1,lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/11-operator-overloading/member-plus-error.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" mode="compiler" -->

[godbolt-11-output]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0A%23include+%3Ccompare%3E%0A%23include+%3Ciosfwd%3E%0A%0A%23include+%3Climits%3E%0A%23include+%3Cnumeric%3E%0A%23include+%3Cstdexcept%3E%0Astatic_assert(std::numeric_limits%3Cint%3E::digits+%3C%0A++++++++++++++std::numeric_limits%3Clong+long%3E::digits)%3B%0A%0Ainline+void+NormalizeRational(int%26+numerator,+int%26+denominator)+%7B%0A++++if+(denominator+%3D%3D+0)+%7B%0A++++++++throw+std::invalid_argument(%22denominator+must+be+nonzero%22)%3B%0A++++%7D%0A++++long+long+n+%3D+numerator,+d+%3D+denominator%3B%0A++++const+auto+divisor+%3D+std::gcd(n,+d)%3B%0A++++n+/%3D+divisor%3B%0A++++d+/%3D+divisor%3B%0A++++if+(d+%3C+0)+%7B%0A++++++++n+%3D+-n%3B%0A++++++++d+%3D+-d%3B%0A++++%7D%0A++++if+(n+%3C+std::numeric_limits%3Cint%3E::min()+%7C%7C%0A++++++++n+%3E+std::numeric_limits%3Cint%3E::max()+%7C%7C%0A++++++++d+%3E+std::numeric_limits%3Cint%3E::max())+%7B%0A++++++++throw+std::overflow_error(%22normalized+rational+does+not+fit+in+int%22)%3B%0A++++%7D%0A++++numerator+%3D+static_cast%3Cint%3E(n)%3B%0A++++denominator+%3D+static_cast%3Cint%3E(d)%3B%0A%7D%0A%0Aclass+Rational+%7B%0Apublic:%0A++++explicit+Rational(int+numerator+%3D+0,+int+denominator+%3D+1)%0A++++++++:+numerator_(numerator),+denominator_(denominator)+%7B%0A++++++++NormalizeRational(numerator_,+denominator_)%3B%0A++++%7D%0A%0A++++int+Numerator()+const+%7B+return+numerator_%3B+%7D%0A++++int+Denominator()+const+%7B+return+denominator_%3B+%7D%0A%0A++++Rational%26+operator%2B%3D(const+Rational%26+other)%3B%0A++++Rational%26+operator%2B%2B()%3B++++//+%2B%2Bnumber%0A++++Rational+operator%2B%2B(int)%3B++//+number%2B%2B%0A++++explicit+operator+double()+const%3B%0A%0Aprivate:%0A++++int+numerator_%3B%0A++++int+denominator_%3B%0A%7D%3B%0A%0ARational+operator%2B(Rational+lhs,+const+Rational%26+rhs)%3B%0Abool+operator%3D%3D(const+Rational%26+lhs,+const+Rational%26+rhs)%3B%0Astd::strong_ordering+operator%3C%3D%3E(const+Rational%26+lhs,+const+Rational%26+rhs)%3B%0Astd::ostream%26+operator%3C%3C(std::ostream%26+out,+const+Rational%26+number)%3B%0Astd::istream%26+operator%3E%3E(std::istream%26+in,+Rational%26+number)%3B%0A%0Aint+main()+%7B%0A++++const+Rational+first%7B1,+2%7D%3B%0A++++Rational+second%3B%0A++++Rational+third%3B%0A++++third+%3D+second+%3D+first%3B%0A++++std::cout+%3C%3C+first+%3C%3C+!'+!'+%3C%3C+second+%3C%3C+!'+!'+%3C%3C+third+%3C%3C+!'%5Cn!'%3B%0A%7D%0A%0A%23include+%3Costream%3E%0A%0A%0A%0Astd::ostream%26+operator%3C%3C(std::ostream%26+out,+const+Rational%26+number)+%7B%0A++++out+%3C%3C+number.Numerator()+%3C%3C+!'/!'+%3C%3C+number.Denominator()%3B%0A++++return+out%3B++//+%D0%B4%D0%BB%D1%8F+%D1%86%D0%B5%D0%BF%D0%BE%D1%87%D0%BA%D0%B8:+std::cout+%3C%3C+first+%3C%3C+second%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/11-operator-overloading/rational-output-use.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" extra-sources="../examples/11-operator-overloading/rational-output.cpp" -->

[godbolt-11-input]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%23include+%3Csstream%3E%0A%0A%23include+%3Ccompare%3E%0A%23include+%3Ciosfwd%3E%0A%0A%23include+%3Climits%3E%0A%23include+%3Cnumeric%3E%0A%23include+%3Cstdexcept%3E%0Astatic_assert(std::numeric_limits%3Cint%3E::digits+%3C%0A++++++++++++++std::numeric_limits%3Clong+long%3E::digits)%3B%0A%0Ainline+void+NormalizeRational(int%26+numerator,+int%26+denominator)+%7B%0A++++if+(denominator+%3D%3D+0)+%7B%0A++++++++throw+std::invalid_argument(%22denominator+must+be+nonzero%22)%3B%0A++++%7D%0A++++long+long+n+%3D+numerator,+d+%3D+denominator%3B%0A++++const+auto+divisor+%3D+std::gcd(n,+d)%3B%0A++++n+/%3D+divisor%3B%0A++++d+/%3D+divisor%3B%0A++++if+(d+%3C+0)+%7B%0A++++++++n+%3D+-n%3B%0A++++++++d+%3D+-d%3B%0A++++%7D%0A++++if+(n+%3C+std::numeric_limits%3Cint%3E::min()+%7C%7C%0A++++++++n+%3E+std::numeric_limits%3Cint%3E::max()+%7C%7C%0A++++++++d+%3E+std::numeric_limits%3Cint%3E::max())+%7B%0A++++++++throw+std::overflow_error(%22normalized+rational+does+not+fit+in+int%22)%3B%0A++++%7D%0A++++numerator+%3D+static_cast%3Cint%3E(n)%3B%0A++++denominator+%3D+static_cast%3Cint%3E(d)%3B%0A%7D%0A%0Aclass+Rational+%7B%0Apublic:%0A++++explicit+Rational(int+numerator+%3D+0,+int+denominator+%3D+1)%0A++++++++:+numerator_(numerator),+denominator_(denominator)+%7B%0A++++++++NormalizeRational(numerator_,+denominator_)%3B%0A++++%7D%0A%0A++++int+Numerator()+const+%7B+return+numerator_%3B+%7D%0A++++int+Denominator()+const+%7B+return+denominator_%3B+%7D%0A%0A++++Rational%26+operator%2B%3D(const+Rational%26+other)%3B%0A++++Rational%26+operator%2B%2B()%3B++++//+%2B%2Bnumber%0A++++Rational+operator%2B%2B(int)%3B++//+number%2B%2B%0A++++explicit+operator+double()+const%3B%0A%0Aprivate:%0A++++int+numerator_%3B%0A++++int+denominator_%3B%0A%7D%3B%0A%0ARational+operator%2B(Rational+lhs,+const+Rational%26+rhs)%3B%0Abool+operator%3D%3D(const+Rational%26+lhs,+const+Rational%26+rhs)%3B%0Astd::strong_ordering+operator%3C%3D%3E(const+Rational%26+lhs,+const+Rational%26+rhs)%3B%0Astd::ostream%26+operator%3C%3C(std::ostream%26+out,+const+Rational%26+number)%3B%0Astd::istream%26+operator%3E%3E(std::istream%26+in,+Rational%26+number)%3B%0A%0Aint+main()+%7B%0A++++std::istringstream+input%7B%222/4+3/0%22%7D%3B%0A++++Rational+number%7B7,+8%7D%3B%0A++++if+(input+%3E%3E+number)+%7B%0A++++++++std::cout+%3C%3C+number+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A++++if+(!!(input+%3E%3E+number))+%7B%0A++++++++std::cout+%3C%3C+%22invalid+input,+number+%3D+%22+%3C%3C+number+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A%7D%0A%0A%23include+%3Cistream%3E%0A%0A%0A%0Astd::istream%26+operator%3E%3E(std::istream%26+in,+Rational%26+number)+%7B%0A++++int+numerator+%3D+0%3B%0A++++int+denominator+%3D+0%3B%0A++++char+separator+%3D+!'%5C0!'%3B%0A++++if+(in+%3E%3E+numerator+%3E%3E+separator+%3E%3E+denominator)+%7B%0A++++++++if+(separator+%3D%3D+!'/!'+%26%26+denominator+!!%3D+0)+%7B%0A++++++++++++number+%3D+Rational%7Bnumerator,+denominator%7D%3B%0A++++++++%7D+else+%7B%0A++++++++++++in.setstate(std::ios::failbit)%3B++//+%D1%84%D0%BE%D1%80%D0%BC%D0%B0%D1%82+%D0%BD%D0%B5%D0%B2%D0%B5%D1%80%D0%BD%D1%8B%D0%B9%0A++++++++%7D%0A++++%7D%0A++++return+in%3B%0A%7D%0A%0A%23include+%3Costream%3E%0A%0A%0A%0Astd::ostream%26+operator%3C%3C(std::ostream%26+out,+const+Rational%26+number)+%7B%0A++++out+%3C%3C+number.Numerator()+%3C%3C+!'/!'+%3C%3C+number.Denominator()%3B%0A++++return+out%3B++//+%D0%B4%D0%BB%D1%8F+%D1%86%D0%B5%D0%BF%D0%BE%D1%87%D0%BA%D0%B8:+std::cout+%3C%3C+first+%3C%3C+second%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/11-operator-overloading/rational-input-use.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" extra-sources="../examples/11-operator-overloading/rational-input.cpp ../examples/11-operator-overloading/rational-output.cpp" -->

[godbolt-11-comparison]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0A%23include+%3Ccompare%3E%0A%23include+%3Ciosfwd%3E%0A%0A%23include+%3Climits%3E%0A%23include+%3Cnumeric%3E%0A%23include+%3Cstdexcept%3E%0Astatic_assert(std::numeric_limits%3Cint%3E::digits+%3C%0A++++++++++++++std::numeric_limits%3Clong+long%3E::digits)%3B%0A%0Ainline+void+NormalizeRational(int%26+numerator,+int%26+denominator)+%7B%0A++++if+(denominator+%3D%3D+0)+%7B%0A++++++++throw+std::invalid_argument(%22denominator+must+be+nonzero%22)%3B%0A++++%7D%0A++++long+long+n+%3D+numerator,+d+%3D+denominator%3B%0A++++const+auto+divisor+%3D+std::gcd(n,+d)%3B%0A++++n+/%3D+divisor%3B%0A++++d+/%3D+divisor%3B%0A++++if+(d+%3C+0)+%7B%0A++++++++n+%3D+-n%3B%0A++++++++d+%3D+-d%3B%0A++++%7D%0A++++if+(n+%3C+std::numeric_limits%3Cint%3E::min()+%7C%7C%0A++++++++n+%3E+std::numeric_limits%3Cint%3E::max()+%7C%7C%0A++++++++d+%3E+std::numeric_limits%3Cint%3E::max())+%7B%0A++++++++throw+std::overflow_error(%22normalized+rational+does+not+fit+in+int%22)%3B%0A++++%7D%0A++++numerator+%3D+static_cast%3Cint%3E(n)%3B%0A++++denominator+%3D+static_cast%3Cint%3E(d)%3B%0A%7D%0A%0Aclass+Rational+%7B%0Apublic:%0A++++explicit+Rational(int+numerator+%3D+0,+int+denominator+%3D+1)%0A++++++++:+numerator_(numerator),+denominator_(denominator)+%7B%0A++++++++NormalizeRational(numerator_,+denominator_)%3B%0A++++%7D%0A%0A++++int+Numerator()+const+%7B+return+numerator_%3B+%7D%0A++++int+Denominator()+const+%7B+return+denominator_%3B+%7D%0A%0A++++Rational%26+operator%2B%3D(const+Rational%26+other)%3B%0A++++Rational%26+operator%2B%2B()%3B++++//+%2B%2Bnumber%0A++++Rational+operator%2B%2B(int)%3B++//+number%2B%2B%0A++++explicit+operator+double()+const%3B%0A%0Aprivate:%0A++++int+numerator_%3B%0A++++int+denominator_%3B%0A%7D%3B%0A%0ARational+operator%2B(Rational+lhs,+const+Rational%26+rhs)%3B%0Abool+operator%3D%3D(const+Rational%26+lhs,+const+Rational%26+rhs)%3B%0Astd::strong_ordering+operator%3C%3D%3E(const+Rational%26+lhs,+const+Rational%26+rhs)%3B%0Astd::ostream%26+operator%3C%3C(std::ostream%26+out,+const+Rational%26+number)%3B%0Astd::istream%26+operator%3E%3E(std::istream%26+in,+Rational%26+number)%3B%0A%0Aint+main()+%7B%0A++++const+Rational+half%7B1,+2%7D%3B%0A++++const+Rational+same%7B2,+4%7D%3B%0A++++const+Rational+third%7B1,+3%7D%3B%0A++++std::cout+%3C%3C+std::boolalpha%3B%0A++++std::cout+%3C%3C+(half+%3D%3D+same)+%3C%3C+!'+!'+%3C%3C+(half+!!%3D+third)+%3C%3C+!'%5Cn!'%3B%0A++++std::cout+%3C%3C+(third+%3C+half)+%3C%3C+!'+!'+%3C%3C+(half+%3E%3D+same)+%3C%3C+!'%5Cn!'%3B%0A++++std::cout+%3C%3C+((half+%3C%3D%3E+third)+%3E+0)+%3C%3C+!'%5Cn!'%3B%0A%7D%0A%0A%0A%0Abool+operator%3D%3D(const+Rational%26+lhs,+const+Rational%26+rhs)+%7B%0A++++//+%D0%94%D1%80%D0%BE%D0%B1%D0%B8+%D1%81%D0%BE%D0%BA%D1%80%D0%B0%D1%89%D0%B5%D0%BD%D1%8B,+%D0%BF%D0%BE%D1%8D%D1%82%D0%BE%D0%BC%D1%83+%D0%B4%D0%BE%D1%81%D1%82%D0%B0%D1%82%D0%BE%D1%87%D0%BD%D0%BE+%D1%81%D1%80%D0%B0%D0%B2%D0%BD%D0%B8%D1%82%D1%8C+%D0%BF%D0%BE%D0%BB%D1%8F%0A++++return+lhs.Numerator()+%3D%3D+rhs.Numerator()+%26%26%0A+++++++++++lhs.Denominator()+%3D%3D+rhs.Denominator()%3B%0A%7D%0A%0A%23include+%3Ccompare%3E%0A%0A%0A%0Astd::strong_ordering+operator%3C%3D%3E(const+Rational%26+lhs,+const+Rational%26+rhs)+%7B%0A++++//+a/b+%3C+c/d,+%D0%B5%D1%81%D0%BB%D0%B8+a*d+%3C+c*b:+%D0%B7%D0%BD%D0%B0%D0%BC%D0%B5%D0%BD%D0%B0%D1%82%D0%B5%D0%BB%D0%B8+%D0%BF%D0%BE%D0%BB%D0%BE%D0%B6%D0%B8%D1%82%D0%B5%D0%BB%D1%8C%D0%BD%D1%8B.%0A++++//+long+long+%E2%80%94+%D1%87%D1%82%D0%BE%D0%B1%D1%8B+%D0%BF%D1%80%D0%BE%D0%B8%D0%B7%D0%B2%D0%B5%D0%B4%D0%B5%D0%BD%D0%B8%D0%B5+%D0%B4%D0%B2%D1%83%D1%85+int+%D0%BD%D0%B5+%D0%BF%D0%B5%D1%80%D0%B5%D0%BF%D0%BE%D0%BB%D0%BD%D0%B8%D0%BB%D0%BE%D1%81%D1%8C%0A++++const+long+long+left+%3D%0A++++++++static_cast%3Clong+long%3E(lhs.Numerator())+*+rhs.Denominator()%3B%0A++++const+long+long+right+%3D%0A++++++++static_cast%3Clong+long%3E(rhs.Numerator())+*+lhs.Denominator()%3B%0A++++return+left+%3C%3D%3E+right%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/11-operator-overloading/rational-comparison-use.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" extra-sources="../examples/11-operator-overloading/rational-equality.cpp ../examples/11-operator-overloading/rational-three-way.cpp" -->

[godbolt-11-default-order]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ccompare%3E%0A%23include+%3Ciostream%3E%0A%0Astruct+Fraction+%7B%0A++++int+numerator%3B%0A++++int+denominator%3B%0A++++std::strong_ordering+operator%3C%3D%3E(const+Fraction%26)+const+%3D+default%3B%0A%7D%3B%0A%0Aint+main()+%7B%0A++++const+Fraction+half%7B1,+2%7D%3B%0A++++const+Fraction+third%7B1,+3%7D%3B%0A++++std::cout+%3C%3C+std::boolalpha+%3C%3C+(half+%3C+third)+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/11-operator-overloading/default-order.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-11-increment]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0A%23include+%3Ccompare%3E%0A%23include+%3Ciosfwd%3E%0A%0A%23include+%3Climits%3E%0A%23include+%3Cnumeric%3E%0A%23include+%3Cstdexcept%3E%0Astatic_assert(std::numeric_limits%3Cint%3E::digits+%3C%0A++++++++++++++std::numeric_limits%3Clong+long%3E::digits)%3B%0A%0Ainline+void+NormalizeRational(int%26+numerator,+int%26+denominator)+%7B%0A++++if+(denominator+%3D%3D+0)+%7B%0A++++++++throw+std::invalid_argument(%22denominator+must+be+nonzero%22)%3B%0A++++%7D%0A++++long+long+n+%3D+numerator,+d+%3D+denominator%3B%0A++++const+auto+divisor+%3D+std::gcd(n,+d)%3B%0A++++n+/%3D+divisor%3B%0A++++d+/%3D+divisor%3B%0A++++if+(d+%3C+0)+%7B%0A++++++++n+%3D+-n%3B%0A++++++++d+%3D+-d%3B%0A++++%7D%0A++++if+(n+%3C+std::numeric_limits%3Cint%3E::min()+%7C%7C%0A++++++++n+%3E+std::numeric_limits%3Cint%3E::max()+%7C%7C%0A++++++++d+%3E+std::numeric_limits%3Cint%3E::max())+%7B%0A++++++++throw+std::overflow_error(%22normalized+rational+does+not+fit+in+int%22)%3B%0A++++%7D%0A++++numerator+%3D+static_cast%3Cint%3E(n)%3B%0A++++denominator+%3D+static_cast%3Cint%3E(d)%3B%0A%7D%0A%0Aclass+Rational+%7B%0Apublic:%0A++++explicit+Rational(int+numerator+%3D+0,+int+denominator+%3D+1)%0A++++++++:+numerator_(numerator),+denominator_(denominator)+%7B%0A++++++++NormalizeRational(numerator_,+denominator_)%3B%0A++++%7D%0A%0A++++int+Numerator()+const+%7B+return+numerator_%3B+%7D%0A++++int+Denominator()+const+%7B+return+denominator_%3B+%7D%0A%0A++++Rational%26+operator%2B%3D(const+Rational%26+other)%3B%0A++++Rational%26+operator%2B%2B()%3B++++//+%2B%2Bnumber%0A++++Rational+operator%2B%2B(int)%3B++//+number%2B%2B%0A++++explicit+operator+double()+const%3B%0A%0Aprivate:%0A++++int+numerator_%3B%0A++++int+denominator_%3B%0A%7D%3B%0A%0ARational+operator%2B(Rational+lhs,+const+Rational%26+rhs)%3B%0Abool+operator%3D%3D(const+Rational%26+lhs,+const+Rational%26+rhs)%3B%0Astd::strong_ordering+operator%3C%3D%3E(const+Rational%26+lhs,+const+Rational%26+rhs)%3B%0Astd::ostream%26+operator%3C%3C(std::ostream%26+out,+const+Rational%26+number)%3B%0Astd::istream%26+operator%3E%3E(std::istream%26+in,+Rational%26+number)%3B%0A%0Aint+main()+%7B%0A++++Rational+number%7B1,+2%7D%3B%0A++++const+Rational+previous+%3D+number%2B%2B%3B%0A++++std::cout+%3C%3C+previous+%3C%3C+!'+!'+%3C%3C+number+%3C%3C+!'%5Cn!'%3B%0A%0A++++const+Rational%26+current+%3D+%2B%2Bnumber%3B%0A++++std::cout+%3C%3C+std::boolalpha%3B%0A++++std::cout+%3C%3C+current+%3C%3C+!'+!'+%3C%3C+(%26current+%3D%3D+%26number)+%3C%3C+!'%5Cn!'%3B%0A%7D%0A%0A%0A%0ARational%26+Rational::operator%2B%2B()+%7B%0A++++*this+%2B%3D+Rational%7B1%7D%3B%0A++++return+*this%3B%0A%7D%0A%0ARational+Rational::operator%2B%2B(int)+%7B%0A++++const+Rational+previous+%3D+*this%3B%0A++++%2B%2B*this%3B%0A++++return+previous%3B%0A%7D%0A%0A%0A%0ARational%26+Rational::operator%2B%3D(const+Rational%26+other)+%7B%0A++++//+a/b+%2B+c/d+%3D+(a*d+%2B+c*b)+/+(b*d),+%D1%81%D0%BE%D0%BA%D1%80%D0%B0%D1%89%D0%B0%D0%B5%D1%82+%D0%BA%D0%BE%D0%BD%D1%81%D1%82%D1%80%D1%83%D0%BA%D1%82%D0%BE%D1%80%0A++++const+int+numerator+%3D%0A++++++++numerator_+*+other.denominator_+%2B+other.numerator_+*+denominator_%3B%0A++++*this+%3D+Rational%7Bnumerator,+denominator_+*+other.denominator_%7D%3B%0A++++return+*this%3B%0A%7D%0A%0ARational+operator%2B(Rational+lhs,+const+Rational%26+rhs)+%7B%0A++++lhs+%2B%3D+rhs%3B++//+lhs+%E2%80%94+%D0%BA%D0%BE%D0%BF%D0%B8%D1%8F+%D0%BB%D0%B5%D0%B2%D0%BE%D0%B3%D0%BE+%D0%BE%D0%BF%D0%B5%D1%80%D0%B0%D0%BD%D0%B4%D0%B0%0A++++return+lhs%3B%0A%7D%0A%0A%23include+%3Costream%3E%0A%0A%0A%0Astd::ostream%26+operator%3C%3C(std::ostream%26+out,+const+Rational%26+number)+%7B%0A++++out+%3C%3C+number.Numerator()+%3C%3C+!'/!'+%3C%3C+number.Denominator()%3B%0A++++return+out%3B++//+%D0%B4%D0%BB%D1%8F+%D1%86%D0%B5%D0%BF%D0%BE%D1%87%D0%BA%D0%B8:+std::cout+%3C%3C+first+%3C%3C+second%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/11-operator-overloading/rational-increment-use.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" extra-sources="../examples/11-operator-overloading/rational-increment.cpp ../examples/11-operator-overloading/rational-add.cpp ../examples/11-operator-overloading/rational-output.cpp" -->

[godbolt-11-implicit-double-error]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Climits%3E%0A%23include+%3Cnumeric%3E%0A%23include+%3Cstdexcept%3E%0Astatic_assert(std::numeric_limits%3Cint%3E::digits+%3C%0A++++++++++++++std::numeric_limits%3Clong+long%3E::digits)%3B%0A%0Ainline+void+NormalizeRational(int%26+numerator,+int%26+denominator)+%7B%0A++++if+(denominator+%3D%3D+0)+%7B%0A++++++++throw+std::invalid_argument(%22denominator+must+be+nonzero%22)%3B%0A++++%7D%0A++++long+long+n+%3D+numerator,+d+%3D+denominator%3B%0A++++const+auto+divisor+%3D+std::gcd(n,+d)%3B%0A++++n+/%3D+divisor%3B%0A++++d+/%3D+divisor%3B%0A++++if+(d+%3C+0)+%7B%0A++++++++n+%3D+-n%3B%0A++++++++d+%3D+-d%3B%0A++++%7D%0A++++if+(n+%3C+std::numeric_limits%3Cint%3E::min()+%7C%7C%0A++++++++n+%3E+std::numeric_limits%3Cint%3E::max()+%7C%7C%0A++++++++d+%3E+std::numeric_limits%3Cint%3E::max())+%7B%0A++++++++throw+std::overflow_error(%22normalized+rational+does+not+fit+in+int%22)%3B%0A++++%7D%0A++++numerator+%3D+static_cast%3Cint%3E(n)%3B%0A++++denominator+%3D+static_cast%3Cint%3E(d)%3B%0A%7D%0A%0Aclass+Rational+%7B%0Apublic:%0A++++explicit+Rational(int+numerator+%3D+0,+int+denominator+%3D+1)%0A++++++++:+numerator_(numerator),+denominator_(denominator)+%7B%0A++++++++NormalizeRational(numerator_,+denominator_)%3B%0A++++%7D%0A%0A++++int+Numerator()+const+%7B+return+numerator_%3B+%7D%0A++++int+Denominator()+const+%7B+return+denominator_%3B+%7D%0A%0A++++Rational%26+operator%2B%3D(const+Rational%26+other)%3B%0A++++Rational%26+operator%2B%2B()%3B++++//+%2B%2Bnumber%0A++++Rational+operator%2B%2B(int)%3B++//+number%2B%2B%0A++++explicit+operator+double()+const%3B%0A%0Aprivate:%0A++++int+numerator_%3B%0A++++int+denominator_%3B%0A%7D%3B%0A%0Adouble+ToDouble(const+Rational%26+number)+%7B%0A++++return+number%3B++//+%D0%BE%D1%88%D0%B8%D0%B1%D0%BA%D0%B0:+%D0%BF%D1%80%D0%B5%D0%BE%D0%B1%D1%80%D0%B0%D0%B7%D0%BE%D0%B2%D0%B0%D0%BD%D0%B8%D0%B5+%D1%82%D0%BE%D0%BB%D1%8C%D0%BA%D0%BE+%D1%8F%D0%B2%D0%BD%D0%BE%D0%B5%0A%7D%0A'),l:'5'),(h:compiler,i:(compiler:clang2310,filters:(binary:'1',binaryObject:'1',execute:'1'),j:1,lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/11-operator-overloading/implicit-double-error.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" mode="compiler" -->

[godbolt-11-conversion]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0A%23include+%3Climits%3E%0A%23include+%3Cnumeric%3E%0A%23include+%3Cstdexcept%3E%0Astatic_assert(std::numeric_limits%3Cint%3E::digits+%3C%0A++++++++++++++std::numeric_limits%3Clong+long%3E::digits)%3B%0A%0Ainline+void+NormalizeRational(int%26+numerator,+int%26+denominator)+%7B%0A++++if+(denominator+%3D%3D+0)+%7B%0A++++++++throw+std::invalid_argument(%22denominator+must+be+nonzero%22)%3B%0A++++%7D%0A++++long+long+n+%3D+numerator,+d+%3D+denominator%3B%0A++++const+auto+divisor+%3D+std::gcd(n,+d)%3B%0A++++n+/%3D+divisor%3B%0A++++d+/%3D+divisor%3B%0A++++if+(d+%3C+0)+%7B%0A++++++++n+%3D+-n%3B%0A++++++++d+%3D+-d%3B%0A++++%7D%0A++++if+(n+%3C+std::numeric_limits%3Cint%3E::min()+%7C%7C%0A++++++++n+%3E+std::numeric_limits%3Cint%3E::max()+%7C%7C%0A++++++++d+%3E+std::numeric_limits%3Cint%3E::max())+%7B%0A++++++++throw+std::overflow_error(%22normalized+rational+does+not+fit+in+int%22)%3B%0A++++%7D%0A++++numerator+%3D+static_cast%3Cint%3E(n)%3B%0A++++denominator+%3D+static_cast%3Cint%3E(d)%3B%0A%7D%0A%0Aclass+Rational+%7B%0Apublic:%0A++++explicit+Rational(int+numerator+%3D+0,+int+denominator+%3D+1)%0A++++++++:+numerator_(numerator),+denominator_(denominator)+%7B%0A++++++++NormalizeRational(numerator_,+denominator_)%3B%0A++++%7D%0A%0A++++int+Numerator()+const+%7B+return+numerator_%3B+%7D%0A++++int+Denominator()+const+%7B+return+denominator_%3B+%7D%0A%0A++++Rational%26+operator%2B%3D(const+Rational%26+other)%3B%0A++++Rational%26+operator%2B%2B()%3B++++//+%2B%2Bnumber%0A++++Rational+operator%2B%2B(int)%3B++//+number%2B%2B%0A++++explicit+operator+double()+const%3B%0A%0Aprivate:%0A++++int+numerator_%3B%0A++++int+denominator_%3B%0A%7D%3B%0A%0Aint+main()+%7B%0A++++const+Rational+third%7B1,+3%7D%3B%0A++++const+double+value+%3D+static_cast%3Cdouble%3E(third)%3B%0A++++std::cout+%3C%3C+value+%3C%3C+!'%5Cn!'%3B%0A%7D%0A%0A%0A%0ARational::operator+double()+const+%7B%0A++++return+static_cast%3Cdouble%3E(numerator_)+/+denominator_%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/11-operator-overloading/rational-conversion-use.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" extra-sources="../examples/11-operator-overloading/rational-conversion.cpp" -->

[godbolt-11-friend-function]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0Aclass+Wallet+%7B%0Apublic:%0A++++explicit+Wallet(int+money)+:+money_(money)+%7B%7D%0A%0A++++friend+void+PrintMoney(const+Wallet%26+wallet)%3B++//+%D0%B4%D1%80%D1%83%D0%B3+%D0%BA%D0%BB%D0%B0%D1%81%D1%81%D0%B0%0A%0Aprivate:%0A++++int+money_%3B%0A%7D%3B%0A%0Avoid+PrintMoney(const+Wallet%26+wallet)+%7B%0A++++std::cout+%3C%3C+wallet.money_+%3C%3C+!'%5Cn!'%3B++//+%D0%B7%D0%B0%D0%BA%D1%80%D1%8B%D1%82%D0%BE%D0%B5+%D0%BF%D0%BE%D0%BB%D0%B5%0A%7D%0A%0Aint+main()+%7B%0A++++const+Wallet+wallet%7B100%7D%3B%0A++++PrintMoney(wallet)%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/11-operator-overloading/friend-function.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-11-friend]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0A%23include+%3Climits%3E%0A%23include+%3Cnumeric%3E%0A%23include+%3Cstdexcept%3E%0Astatic_assert(std::numeric_limits%3Cint%3E::digits+%3C%0A++++++++++++++std::numeric_limits%3Clong+long%3E::digits)%3B%0A%0Ainline+void+NormalizeRational(int%26+numerator,+int%26+denominator)+%7B%0A++++if+(denominator+%3D%3D+0)+%7B%0A++++++++throw+std::invalid_argument(%22denominator+must+be+nonzero%22)%3B%0A++++%7D%0A++++long+long+n+%3D+numerator,+d+%3D+denominator%3B%0A++++const+auto+divisor+%3D+std::gcd(n,+d)%3B%0A++++n+/%3D+divisor%3B%0A++++d+/%3D+divisor%3B%0A++++if+(d+%3C+0)+%7B%0A++++++++n+%3D+-n%3B%0A++++++++d+%3D+-d%3B%0A++++%7D%0A++++if+(n+%3C+std::numeric_limits%3Cint%3E::min()+%7C%7C%0A++++++++n+%3E+std::numeric_limits%3Cint%3E::max()+%7C%7C%0A++++++++d+%3E+std::numeric_limits%3Cint%3E::max())+%7B%0A++++++++throw+std::overflow_error(%22normalized+rational+does+not+fit+in+int%22)%3B%0A++++%7D%0A++++numerator+%3D+static_cast%3Cint%3E(n)%3B%0A++++denominator+%3D+static_cast%3Cint%3E(d)%3B%0A%7D%0A%0Aclass+Rational+%7B%0Apublic:%0A++++explicit+Rational(int+numerator+%3D+0,+int+denominator+%3D+1)%0A++++++++:+numerator_(numerator),+denominator_(denominator)+%7B%0A++++++++NormalizeRational(numerator_,+denominator_)%3B%0A++++%7D%0A%0A++++friend+std::ostream%26+operator%3C%3C(std::ostream%26+out,+const+Rational%26+number)+%7B%0A++++++++out+%3C%3C+number.numerator_+%3C%3C+!'/!'+%3C%3C+number.denominator_%3B%0A++++++++return+out%3B%0A++++%7D%0A%0Aprivate:%0A++++int+numerator_%3B%0A++++int+denominator_%3B%0A%7D%3B%0A%0Aint+main()+%7B%0A++++const+Rational+half%7B2,+4%7D%3B%0A++++std::cout+%3C%3C+half+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/11-operator-overloading/friend-output.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-11-int-array]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0A%23include+%3Ccassert%3E%0A%23include+%3Ccstddef%3E%0A%23include+%3Cvector%3E%0A%0Aclass+IntArray+%7B%0Apublic:%0A++++explicit+IntArray(std::size_t+size)+:+data_(size)+%7B%7D%0A++++std::size_t+Size()+const+%7B+return+data_.size()%3B+%7D%0A%0A++++int%26+operator%5B%5D(std::size_t+index)+%7B%0A++++++++assert(index+%3C+Size())%3B%0A++++++++return+data_%5Bindex%5D%3B%0A++++%7D%0A++++const+int%26+operator%5B%5D(std::size_t+index)+const+%7B%0A++++++++assert(index+%3C+Size())%3B%0A++++++++return+data_%5Bindex%5D%3B%0A++++%7D%0A%0Aprivate:%0A++++std::vector%3Cint%3E+data_%3B%0A%7D%3B%0A%0Aint+main()+%7B%0A++++IntArray+values(3)%3B%0A++++values%5B1%5D+%3D+42%3B%0A++++const+IntArray%26+view+%3D+values%3B%0A++++std::cout+%3C%3C+view%5B1%5D+%3C%3C+!'+!'+%3C%3C+view.Size()+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/11-operator-overloading/int-array-use.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-11-functor]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Calgorithm%3E%0A%23include+%3Ciostream%3E%0A%23include+%3Cvector%3E%0A%0A%0Aclass+Multiplier+%7B%0Apublic:%0A++++explicit+Multiplier(int+factor)+:+factor_(factor)+%7B%7D%0A%0A++++int+operator()(int+value)+const+%7B+return+factor_+*+value%3B+%7D%0A%0Aprivate:%0A++++int+factor_%3B%0A%7D%3B%0A%0Aint+main()+%7B%0A++++const+Multiplier+twice%7B2%7D%3B%0A++++std::cout+%3C%3C+twice(21)+%3C%3C+!'%5Cn!'%3B%0A%0A++++std::vector%3Cint%3E+values%7B1,+2,+3%7D%3B%0A++++std::transform(values.begin(),+values.end(),+values.begin(),%0A+++++++++++++++++++Multiplier%7B10%7D)%3B%0A++++for+(int+value+:+values)+%7B%0A++++++++std::cout+%3C%3C+value+%3C%3C+!'+!'%3B%0A++++%7D%0A++++std::cout+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/11-operator-overloading/functor-use.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-11-point-ptr]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0A%0Astruct+Point+%7B%0A++++int+x%3B%0A++++int+y%3B%0A%7D%3B%0A%0Aclass+PointPtr+%7B%0Apublic:%0A++++explicit+PointPtr(Point*+ptr+%3D+nullptr)+:+ptr_(ptr)+%7B%7D%0A++++~PointPtr()+%7B+delete+ptr_%3B+%7D%0A++++PointPtr(const+PointPtr%26)+%3D+delete%3B%0A++++PointPtr%26+operator%3D(const+PointPtr%26)+%3D+delete%3B%0A%0A++++Point%26+operator*()+const%3B%0A++++Point*+operator-%3E()+const%3B%0A%0Aprivate:%0A++++Point*+ptr_%3B%0A%7D%3B%0A%0Aint+main()+%7B%0A++++const+PointPtr+pointer%7Bnew+Point%7B1,+2%7D%7D%3B%0A++++pointer-%3Ex+%3D+10%3B%0A++++std::cout+%3C%3C+pointer-%3Ex+%3C%3C+!'+!'+%3C%3C+(*pointer).y+%3C%3C+!'%5Cn!'%3B%0A%7D%0A%0A%23include+%3Ccassert%3E%0A%0A%0A%0APoint%26+PointPtr::operator*()+const+%7B%0A++++assert(ptr_+!!%3D+nullptr)%3B%0A++++return+*ptr_%3B%0A%7D%0A%0APoint*+PointPtr::operator-%3E()+const+%7B%0A++++assert(ptr_+!!%3D+nullptr)%3B%0A++++return+ptr_%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/11-operator-overloading/point-ptr-use.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" extra-sources="../examples/11-operator-overloading/point-ptr-access.cpp" -->
