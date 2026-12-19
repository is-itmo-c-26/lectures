---
title: "Лекция 12. Введение в шаблоны. Шаблоны классов и функций"
---

::: {.content-visible unless-format="revealjs"}

[Открыть слайды](../slides/lectures/12-templates.html){.btn .btn-outline-primary target="_blank"}

:::

## План лекции

- Шаблоны и статический полиморфизм
- Шаблоны функций: `maximum`, вывод аргументов и `for_each`
- Инстанциация и определения в заголовочных файлах
- Шаблон класса `Pair`, шаблонный метод и CTAD
- Параметры-значения: массив фиксированного размера
- Аргументы по умолчанию и сортировка с компаратором
- Полная специализация и вычисления во время компиляции

## maximum: один алгоритм, разные типы

```{.cpp filename="max-overloads.cpp" code-line-numbers="5-7|9-11|16-17"}
{{< include ../examples/12-templates/max-overloads.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-12-max-overloads]{aria-label="Open in Compiler Explorer"}

Одинаковый алгоритм приходится повторять для каждого типа. Добавление нового типа требует ещё одной перегрузки.

## Попытка обобщения: макрос MAX

```{.cpp filename="max-macro.cpp" code-line-numbers="|3|6-8|3,10-11"}
{{< include ../examples/12-templates/max-macro.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-12-max-macro]{aria-label="Open in Compiler Explorer"}

## Шаблоны функций

```{.cpp filename="function-templates.hpp" code-line-numbers="4-7|9-12"}
{{< include ../examples/12-templates/function-templates.hpp >}}
```

## Что такое шаблон? {#что-задаёт-шаблон}

**Шаблон** — механизм C++, который позволяет одним определением задать **семейство функций, классов или переменных**.

Конкретную функцию, класс или переменную из этого семейства называют **специализацией**.

- `maximum<int>` и `maximum<double>` — две функции, которые реализуют один алгоритм для разных типов.
- `Pair<int, double>` и `Pair<double, int>` — два разных класса. Порядок типов определяет, какое поле хранит целое число.
- `std::numbers::pi_v<float>` и `std::numbers::pi_v<double>` — две константы, представляющие число π с разной точностью.

С помощью `template` также определяют шаблоны псевдонимов типов и концепты.

## Параметры и аргументы шаблона

**Параметр** объявляют в списке `template<...>`. Например, в `template<class T>` параметр `T` обозначает тип.

**Аргумент** подставляют вместо параметра при использовании шаблона. Его можно указать явно, а в ряде случаев компилятор может вывести его сам.

| Вид параметра | Параметр | Примеры аргументов |
|---|---|---|
| Тип | `class T` | `int`, `double`, `Rational` |
| Значение, известное при компиляции | `std::size_t N` | `3`, `10` |
| Другой шаблон | `template<class, class> class P` | `Pair`, `std::pair` |

В вызове `maximum<int>(10, 20)` тип `int` — аргумент **шаблона**, а числа `10` и `20` — аргументы **функции**.

## Шаблоны и статический полиморфизм {#шаблоны}

**Полиморфизм** — возможность использовать одну и ту же операцию или программную конструкцию для значений разных типов.

Вызов `maximum(a, b)` выглядит одинаково для целых чисел и дробей.

| Тип аргументов | Специализация | Что означает `a > b` |
|---|---|---|
| `int` | `maximum<int>` | Встроенное сравнение целых чисел |
| `Rational` | `maximum<Rational>` | Вызов перегруженного `operator>` для дробей |

Здесь полиморфизм **статический**. Компилятор выбирает специализацию и операцию сравнения **при компиляции**, даже если значения `a` и `b` программа получит из ввода.

В [лекции 10](10-polymorphism.html#одна-функция-два-способа-записи) мы видели **динамический полиморфизм**. При вызове виртуального метода `logger.log(...)` через ссылку на `Logger` реализация зависит от фактического типа объекта **во время выполнения**.

## Template argument deduction

```{.cpp filename="max-deduction.cpp" code-line-numbers="6|7|8"}
{{< include ../examples/12-templates/max-deduction.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-12-max-deduction]{aria-label="Open in Compiler Explorer"}

| Вызов | Откуда берётся `T` у `maximum` |
|---|---|
| `maximum<int>(a, b)` | Указан явно: `int` |
| `maximum(a, b)` | Выведен из аргументов: `int` |
| `maximum<double>(a, b)` | Указан явно; аргументы преобразуются в `double` |

Первые два вызова обращаются к одной функции `maximum<int>`. В первом мы указываем `T` явно, во втором компилятор выводит его из типов `a` и `b`.

## Пользовательский тип — тот же шаблон

```{.cpp filename="max-rational.cpp"}
{{< include ../examples/12-templates/max-rational.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-12-max-rational]{aria-label="Open in Compiler Explorer"}

Из [лекции 11](11-operator-overloading.html) берём `Rational` с операторами `>` и `<<`. Специально переписывать `maximum` и `print` для дробей не требуется.

Параметр `T` выводится независимо у каждого шаблона: здесь оба раза получается `Rational`.

## Разные типы аргументов

```{.cpp filename="max-explicit.cpp" code-line-numbers="4|5-6"}
{{< include ../examples/12-templates/max-explicit.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-12-max-explicit]{aria-label="Open in Compiler Explorer"}

При выводе одного `T` оба аргумента должны дать согласованный результат. Компилятор не ищет общий числовой тип, поэтому закомментированный вызов не компилируется.

При явном указании `T = double` компилятор может преобразовать целочисленный аргумент в `double`.

## Несколько параметров: for_each

```{.cpp filename="for-each-use.cpp" code-line-numbers="3-7|11-13"}
{{< include ../examples/12-templates/for-each-use.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-12-for-each-use]{aria-label="Open in Compiler Explorer"}

Алгоритм можно параметризовать действием: один и тот же обход выполняет переданную функцию для каждого элемента диапазона `[first, last)`.

`print<int>` — конкретная специализация функции. Одного имени шаблона `print` для вывода `UnaryFunc` в этом вызове недостаточно.

## Инстанциация

**Инстанциация** — построение определения специализации по шаблону и его аргументам.

![Один шаблон maximum используется для int, double и Rational](../assets/12-templates/instantiation.svg){width="1000"}

В `maximum<int>(a, b)` мы явно задаём **тип** `T`. Компилятор **неявно** инстанцирует `maximum<int>`, потому что для вызова нужно определение функции.

[Явная инстанциация](#явная-инстанциация) позволяет запросить определение специализации отдельным объявлением даже без вызова.

Чтобы увидеть `maximum<int>` и `maximum<double>` в [**C++ Insights**](https://cppinsights.io/){target="_blank"}, скопируйте из Compiler Explorer [пример с выводом аргументов](#template-argument-deduction). В нём уже есть определения из заголовка.

## Как увидеть специализации в Clang

В [модели трансляции из лекции 7](07-compiler-preprocessor.html#translation-phases-cpp20) инстанциация требуемых шаблонов относится к **фазе 8**, перед компоновкой. Clang строит эти специализации уже при **семантическом анализе**, до генерации машинного кода.

Команда из корня репозитория останавливает Clang после анализа (`-fsyntax-only`) и показывает фрагмент синтаксического дерева в виде C++ (`-ast-print`).

```{.bash code-line-numbers="false"}
clang++ -std=c++23 -fsyntax-only -Xclang -ast-print \
    -Xclang -ast-dump-filter=maximum examples/12-templates/max-deduction.cpp
```

```{.cpp filename="maximum-ast.txt" code-line-numbers="1,4"}
{{< include ../examples/12-templates/maximum-ast.txt >}}
```

Для `maximum<int>(a, b)` и `maximum(a, b)` нужна одна функция. Вызов `maximum<double>(a, b)` требует второй.

Обе специализации получены **неявно**. Запись `template<>` здесь добавил Clang при печати дерева.

[**Открыть C++ Insights в браузере**](https://cppinsights.io/){target="_blank"}

## Где размещать определения

```{.cpp filename="function-templates.hpp" code-line-numbers="4-7|9-12"}
{{< include ../examples/12-templates/function-templates.hpp >}}
```

Для неявной инстанциации в единице трансляции должно быть доступно **определение** шаблона.

- Если шаблон нужен **только в одной единице трансляции**, его можно определить прямо в `.cpp`. Так устроен `for_each` в `for-each-use.cpp`.
- Если шаблон используют **в нескольких единицах трансляции**, определение обычно помещают в заголовок и подключают его в каждом `.cpp` с соблюдением [ODR](07-compiler-preprocessor.html#one-definition-rule-odr).

## maximum и строки

```{.cpp filename="max-strings.cpp" code-line-numbers="5-7|9-10|10-11"}
{{< include ../examples/12-templates/max-strings.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-12-max-strings]{aria-label="Open in Compiler Explorer"}

## Шаблон класса: Pair

```{.cpp filename="pair.hpp" code-line-numbers="3|6-8|13-14"}
{{< include ../examples/12-templates/pair.hpp >}}
```

Аргументы шаблона фиксируют типы полей для всей специализации. Инициализаторы `{}` позволяют безопасно создать пару чисел по умолчанию: поля получат нулевые значения.

## Шаблон оператора вывода

```{.cpp filename="pair-output.hpp"}
{{< include ../examples/12-templates/pair-output.hpp >}}
```

Это свободная **шаблонная функция**. Типы `T1` и `T2` выводятся из типа переданной пары.

Методы `first()` и `second()` публичны, поэтому `friend` здесь не нужен.

Вывод требует `operator<<` для обоих элементов. Само создание `Pair` такого требования не добавляет: свободный оператор вывода инстанцируется отдельно, когда нужен.

## Использование Pair

```{.cpp filename="pair-use.cpp"}
{{< include ../examples/12-templates/pair-use.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-12-pair-use]{aria-label="Open in Compiler Explorer"}

Это две специализации одного шаблона и два разных типа.

## Когда инстанцируются методы

```{.cpp filename="box-use.cpp" code-line-numbers="4-9|14-16|18-20"}
{{< include ../examples/12-templates/box-use.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-12-box-use]{aria-label="Open in Compiler Explorer"}

Создание объекта не требует инстанцировать тела всех его обычных невиртуальных методов.

Требование наличия `clear()` возникает при инстанциации `reset()`. Поэтому `Box<int>` можно создать, а закомментированный вызов его `reset()` не компилируется.

## Присваивание одной специализации

```{.cpp filename="pair-assignment.cpp" code-line-numbers="6-7|9"}
{{< include ../examples/12-templates/pair-assignment.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-12-pair-assignment]{aria-label="Open in Compiler Explorer"}

`source` и `copy` — **объекты одного типа** `Pair<int, float>`, одной специализации шаблона. Сгенерированный компилятором копирующий `operator=` этого типа присваивает поля поэлементно. Для этой модели отдельная ручная реализация не нужна.

## Разные специализации — разные типы

```{.cpp filename="pair-assignment-error.cpp" code-line-numbers="5-7"}
{{< include ../examples/12-templates/pair-assignment-error.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-12-pair-assignment-error]{aria-label="Open in Compiler Explorer"}

**Не компилируется:** у `Pair<double, double>` нет подходящего присваивания из `Pair<int, float>`.

Возможность преобразовать каждое поле не создаёт преобразования между объектами разных специализаций автоматически.

## Pair: добавляем шаблонный метод

```{.cpp filename="pair-with-conversion.hpp" code-line-numbers="13-14"}
{{< include ../examples/12-templates/pair-with-conversion.hpp >}}
```

Шаблонный `operator=` **не заменяет обычное копирующее присваивание**: для объектов одной специализации оно по-прежнему генерируется компилятором.

В возвращаемом типе `Pair&` имя `Pair` обозначает текущую специализацию `Pair<T1, T2>`.

## Присваивание с преобразованием

```{.cpp filename="pair-template-assignment.hpp" code-line-numbers="3|4|6-7"}
{{< include ../examples/12-templates/pair-template-assignment.hpp >}}
```

У класса и метода свои параметры шаблона. **Левая** часть присваивания определяет `T1` и `T2`. По **правой** части компилятор выводит `U1` и `U2`.

При определении **вне класса** нужны обе строки `template`. Внутри класса параметры `T1` и `T2` уже видны, поэтому перед методом остаётся только `template<class U1, class U2>`.

У [`std::pair`](https://timsong-cpp.github.io/cppwp/n4950/pairs.pair#26) есть такой же шаблонный оператор. Компилятор рассматривает эту перегрузку стандартной библиотеки, только если допустимы оба присваивания полей.

## Использование шаблонного присваивания

```{.cpp filename="pair-conversion.cpp" code-line-numbers="5-7"}
{{< include ../examples/12-templates/pair-conversion.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-12-pair-conversion]{aria-label="Open in Compiler Explorer"}

В `destination = source` поля присваиваются по отдельности. Здесь `int` и `float` преобразуются в `double`. При обратном присваивании возможна потеря точности.

## Вывод аргументов шаблона класса: CTAD

```{.cpp filename="pair-ctad.cpp" code-line-numbers="6-7"}
{{< include ../examples/12-templates/pair-ctad.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-12-pair-ctad]{aria-label="Open in Compiler Explorer"}

| Объект | Выведенный тип |
|---|---|
| `numbers` | `Pair<int, double>` |
| `record` | `Pair<std::string, int>` |

**Class Template Argument Deduction** доступен с C++17. Здесь аргументы шаблона выводятся по параметрам конструктора.

## CTAD: нужны данные для вывода

```{.cpp filename="ctad-default-error.cpp" code-line-numbers="4"}
{{< include ../examples/12-templates/ctad-default-error.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-12-ctad-default-error]{aria-label="Open in Compiler Explorer"}

**Не компилируется:** у конструктора без аргументов нет информации, из которой можно вывести `T1` и `T2`.

Нужно явно указать, например, `Pair<int, double>`. CTAD не делает тип объекта динамическим: после создания тип уже определён.

## Параметр-значение

Параметром шаблона может быть **значение**, известное во время компиляции. Например, размер массива.

У `Array<T, N>` параметр `T` задаёт тип элемента, а `N` — количество элементов:

| Тип массива | `T` | `N` |
|---|---|---|
| `Array<int, 3>` | `int` | `3` |
| `Array<int, 4>` | `int` | `4` |

Размер входит в тип: `Array<int, 3>` и `Array<int, 4>` — разные типы.

Такой параметр называют **параметром-значением** (*non-type template parameter*).

## Массив фиксированного размера

```{.cpp filename="array.hpp" code-line-numbers="4|6|14"}
{{< include ../examples/12-templates/array.hpp >}}
```

- Размер хранения фиксируется при компиляции и не меняется в течение жизни объекта.
- Встроенному массиву нужен положительный размер. `Array<int, 0>` не компилируется: срабатывает `static_assert`.

## Тип и размер задаются при компиляции

```{.cpp filename="array-use.cpp" code-line-numbers="5-7|8-9"}
{{< include ../examples/12-templates/array-use.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-12-array-use]{aria-label="Open in Compiler Explorer"}

Инициализатор `data_[N]{}` обнуляет числовые элементы. Для `operator[]` требуется `index < N`: проверки границ здесь нет, выход за них приводит к неопределённому поведению.

## Размер из ввода не подходит

```{.cpp filename="array-runtime-size-error.cpp" code-line-numbers="5-7"}
{{< include ../examples/12-templates/array-runtime-size-error.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-12-array-runtime-size-error]{aria-label="Open in Compiler Explorer"}

**Не компилируется:** значение `size` известно только при выполнении программы, поэтому не может быть аргументом шаблона.

Для размера, получаемого во время выполнения, нужен другой интерфейс — например, `std::vector<int>`.

## Готовый массив: std::array

```{.cpp filename="std-array-use.cpp" code-line-numbers="5-6|8-9"}
{{< include ../examples/12-templates/std-array-use.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-12-std-array-use]{aria-label="Open in Compiler Explorer"}

Стандартный `std::array<T, N>` тоже хранит элементы внутри объекта и получает размер при компиляции. В отличие от нашей учебной реализации, он поддерживает `N = 0`.

## Шаблонный функтор {#компараторы-шаблонные-функторы}

```{.cpp filename="comparators.hpp" code-line-numbers="3-8|10-15"}
{{< include ../examples/12-templates/comparators.hpp >}}
```

## Аргументы по умолчанию

```{.cpp filename="bubble-sort.hpp" code-line-numbers="6-7|13-14"}
{{< include ../examples/12-templates/bubble-sort.hpp >}}
```

- `Compare = Less<T>` — тип компаратора по умолчанию.
- `compare = Compare{}` — объект по умолчанию для параметра функции.
- Меняем соседей, только если правый должен идти раньше левого. Эквивалентные по компаратору элементы сохраняют относительный порядок.

## Значение по умолчанию не выводит тип

```{.cpp filename="default-argument-use.cpp" code-line-numbers="3-4|9-10"}
{{< include ../examples/12-templates/default-argument-use.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-12-default-argument-use]{aria-label="Open in Compiler Explorer"}

Значение аргумента функции по умолчанию **не участвует в выводе `T`**. Поэтому закомментированный вызов не компилируется.

Для вызова `bubble_sort(first, last)` нужен аргумент **шаблона** по умолчанию `Compare = Less<T>`. Одного `compare = Compare{}` недостаточно.

## Выбор порядка сортировки

```{.cpp filename="sort-use.cpp" code-line-numbers="6|12"}
{{< include ../examples/12-templates/sort-use.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-12-sort-use]{aria-label="Open in Compiler Explorer"}

Это ещё один пример **статического полиморфизма**. Вызов `compare` в алгоритме один и тот же, а тип компаратора определяет, какую специализацию `bubble_sort` выберет компилятор.

Диапазон `[first, last)` должен быть корректным диапазоном одного массива. На практике для сортировки обычно используют `std::sort`.

## Тип по умолчанию, явный выбор или вывод

Для массива `int`:

| Вызов | Как выбирается `Compare` |
|---|---|
| `bubble_sort(first, last)` | По умолчанию: `Less<int>` |
| `bubble_sort<int, Greater<int>>(first, last)` | Явно: `Greater<int>` |
| `bubble_sort(first, last, Greater<int>{})` | Выводится из третьего аргумента |

Во втором вызове объект создаётся через `Compare{}`. В третьем передаём его сами; так можно передать и компаратор с собственным состоянием.

## Полная специализация шаблона класса

Общий шаблон `Less<T>` сравнивает значения с помощью `<`. Для `const char*` это сравнение указателей. Как задать для C-строк лексикографический порядок?

```{.cpp filename="less-c-strings.cpp" code-line-numbers="5-6|7-9|13-14"}
{{< include ../examples/12-templates/less-c-strings.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-12-less-c-strings]{aria-label="Open in Compiler Explorer"}

**Полная специализация** — отдельное определение для конкретного набора аргументов шаблона. Все аргументы заданы, поэтому список параметров в `template<>` пуст.

Для `Less<const char*>` используем `std::strcmp`. Оба указателя должны указывать на строки с завершающим нулём. Для `Less<int>` по-прежнему действует общее определение.

## Вычисления во время компиляции {#вычисление-факториала}

```{.cpp filename="factorial.hpp" code-line-numbers="4-9|11-14"}
{{< include ../examples/12-templates/factorial.hpp >}}
```

Это пример **шаблонного метапрограммирования**. Вычисление задано через зависимости между специализациями. При `N > 0` значение `Factorial<N>::value` зависит от `Factorial<N - 1>::value`.

Здесь полная специализация `Factorial<0>` задаёт базовый случай `0! = 1`. Без неё компилятор продолжил бы подставлять `N - 1` и при `N = 0`.

Для вычисления факториала во время компиляции можно также использовать `constexpr`-функцию.

## Рекурсия при инстанциации

![Цепочка Factorial от 5 до 0 и вычисленные значения](../assets/12-templates/factorial-instantiation.svg){width="1080"}

:::: {.columns}
::: {.column width="48%"}

```{.cpp filename="factorial-use.cpp" code-line-numbers="5-6"}
{{< include ../examples/12-templates/factorial-use.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-12-factorial-use]{aria-label="Open in Compiler Explorer"}

:::
::: {.column width="52%"}

Для проверки `static_assert` компилятор проходит цепочку от `Factorial<5>` до `Factorial<0>`. Затем он вычисляет значения в обратном порядке.

Каждое звено цепочки — отдельный тип. Увидеть определения этих типов можно в [C++ Insights](https://cppinsights.io/) или с помощью Clang.

:::
::::

```{.bash code-line-numbers="false"}
clang++ -std=c++23 -fsyntax-only -Xclang -ast-print \
    -Xclang -ast-dump-filter=Factorial examples/12-templates/factorial-use.cpp
```

## Числа Фибоначчи

```{.cpp filename="fibonacci.hpp" code-line-numbers="4-9|11-19"}
{{< include ../examples/12-templates/fibonacci.hpp >}}
```

Повторная ссылка на одну специализацию обозначает тот же тип, а не новый узел дерева рекурсивных вызовов.

## Фибоначчи: результат при компиляции

```{.cpp filename="fibonacci-use.cpp" code-line-numbers="5-6"}
{{< include ../examples/12-templates/fibonacci-use.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-12-fibonacci-use]{aria-label="Open in Compiler Explorer"}

Результат можно использовать там, где требуется константное выражение. Рекурсивных вызовов во время выполнения не возникает.

## Границы вычислений

```{.cpp filename="compile-time-limits.cpp" code-line-numbers="6-7|8-9"}
{{< include ../examples/12-templates/compile-time-limits.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-12-compile-time-limits]{aria-label="Open in Compiler Explorer"}

Следующие значения уже не помещаются в `std::uint64_t`. Если раскомментировать соответствующий вызов, сработает `static_assert`.

Вычисления при компиляции тоже ограничены представлением чисел. Без проверки беззнаковая арифметика могла бы дать значение по модулю вместо математического результата.

## Что дают шаблоны

- **Статический полиморфизм** позволяет записать общий алгоритм для разных типов. Компилятор выбирает специализацию по аргументам шаблона.
- Аргументы можно указывать явно, выводить из вызова или брать по умолчанию.
- Разные аргументы шаблона класса задают разные типы.
- Шаблонный метод может иметь собственные параметры поверх параметров класса.
- Параметры-значения и специализации позволяют вычислять константы и настраивать типы при компиляции.

Шаблон не отменяет контракт: время жизни объектов, допустимые преобразования и смысл операций по-прежнему нужно учитывать.

## Омбъявление шаблона

```{.cpp filename="explicit-max.hpp"}
{{< include ../examples/12-templates/explicit-max.hpp >}}
```

Если библиотека поддерживает заранее известный набор типов, в заголовке можно оставить только объявление.

Тело шаблона и явные инстанциации для поддерживаемых типов размещают в `.cpp`. Клиенту доступны только подготовленные определения специализаций.

## Явная инстанциация

```{.cpp filename="explicit-max.cpp" code-line-numbers="3-6|8"}
{{< include ../examples/12-templates/explicit-max.cpp >}}
```

Последнее объявление требует получить определение специализации для `int`, даже если в этом файле её никто не вызывает.

Для поддержки `double` понадобится ещё одна явная инстанциация.

## Вызов из другого файла

```{.cpp filename="explicit-max-use.cpp" code-line-numbers="4-5"}
{{< include ../examples/12-templates/explicit-max-use.cpp >}}
```

`explicit-max.cpp` и `explicit-max-use.cpp` компилируются отдельно и связываются в одну программу.

В вызывающем файле достаточно объявления: определение специализации для `int` уже подготовлено в другом `.cpp`. Вызов с неподготовленным типом не получит такого определения.

## Термины

| Понятие | Что происходит |
|---|---|
| Специализация | Конкретная функция или класс для заданных аргументов: `maximum<int>`, `Pair<int, double>` |
| Инстанциация | Определение специализации получается из определения шаблона |
| Явное указание аргументов | В вызове записаны аргументы шаблона: `maximum<int>(a, b)` |
| Явная инстанциация | Специальное объявление требует инстанцировать указанную специализацию |
| Явная специализация | Для выбранных аргументов написано отдельное определение: `Factorial<0>` |

Вызов `maximum<int>(a, b)` явно задаёт `T`, но необходимая ему инстанциация происходит **неявно**. Явная инстанциация — отдельная конструкция, показанная в `explicit-max.cpp`.

## Параметры-значения

Значения аргументов известны при компиляции. Объекты, на которые указывают ссылки и указатели, могут изменяться при выполнении.

| Вид значения | Параметр | Аргумент |
|---|---|---|
| Целое число | `int N` | `3` |
| Флаг | `bool Strict` | `true` |
| Перечисление | `Order Direction` | `Order::ascending` |
| Указатель на объект | `int* Errors` | `&failures` |
| Ссылка на lvalue | `int& Total` | `requests` |
| Указатель на функцию | `int (*F)(int)` | `&twice` |
| Указатель на поле | `int Score::* Field` | `&Score::exam` |
| Литерал `nullptr` | `std::nullptr_t P` | `nullptr` |
| Вещественное число (C++20) | `double Radius` | `2.5` |
| Структурный класс (C++20) | `Point Center` | `Point{1, 2}` |

Чтобы литеральный класс был структурным, все его базы и нестатические поля должны быть открытыми и иметь структурные типы. Для полей допустимы и массивы таких типов. Поля с `mutable` запрещены.


[godbolt-12-max-overloads]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Climits%3E%0A%23include+%3Cnumeric%3E%0A%23include+%3Cstdexcept%3E%0Astatic_assert(std::numeric_limits%3Cint%3E::digits+%3C+std::numeric_limits%3Clong+long%3E::digits)%3B%0A%0Ainline+void+normalize_rational(int%26+numerator,+int%26+denominator)+%7B%0A++++if+(denominator+%3D%3D+0)+%7B%0A++++++++throw+std::invalid_argument(%22denominator+must+be+nonzero%22)%3B%0A++++%7D%0A++++long+long+n+%3D+numerator,+d+%3D+denominator%3B%0A++++const+auto+divisor+%3D+std::gcd(n,+d)%3B%0A++++n+/%3D+divisor%3B%0A++++d+/%3D+divisor%3B%0A++++if+(d+%3C+0)+%7B%0A++++++++n+%3D+-n%3B%0A++++++++d+%3D+-d%3B%0A++++%7D%0A++++if+(n+%3C+std::numeric_limits%3Cint%3E::min()+%7C%7C+n+%3E+std::numeric_limits%3Cint%3E::max()%0A++++++++%7C%7C+d+%3E+std::numeric_limits%3Cint%3E::max())+%7B%0A++++++++throw+std::overflow_error(%22normalized+rational+does+not+fit+in+int%22)%3B%0A++++%7D%0A++++numerator+%3D+static_cast%3Cint%3E(n)%3B%0A++++denominator+%3D+static_cast%3Cint%3E(d)%3B%0A%7D%0A%0Aclass+Rational+%7B%0Apublic:%0A++++explicit+Rational(int+numerator+%3D+0,+int+denominator+%3D+1)%0A++++++++:+numerator_(numerator),+denominator_(denominator)+%7B%0A++++++++normalize_rational(numerator_,+denominator_)%3B%0A++++%7D%0A++++Rational(const+Rational%26)+%3D+default%3B%0A++++Rational%26+operator%3D(const+Rational%26+other)%3B%0A++++Rational%26+operator%2B%3D(const+Rational%26+rhs)%3B%0A++++Rational%26+operator%2B%2B()%3B%0A++++Rational+operator%2B%2B(int)%3B%0A++++explicit+operator+float()+const+%7B%0A++++++++return+static_cast%3Cfloat%3E(numerator_)+/+denominator_%3B%0A++++%7D%0A%0A++++int+numerator()+const+%7B+return+numerator_%3B+%7D%0A++++int+denominator()+const+%7B+return+denominator_%3B+%7D%0A%0Aprivate:%0A++++int+numerator_%3B%0A++++int+denominator_%3B%0A%7D%3B%0A%0Abool+operator%3D%3D(const+Rational%26+lhs,+const+Rational%26+rhs)%3B%0Abool+operator!!%3D(const+Rational%26+lhs,+const+Rational%26+rhs)%3B%0Abool+operator%3C(const+Rational%26+lhs,+const+Rational%26+rhs)%3B%0Abool+operator%3E(const+Rational%26+lhs,+const+Rational%26+rhs)%3B%0Abool+operator%3C%3D(const+Rational%26+lhs,+const+Rational%26+rhs)%3B%0Abool+operator%3E%3D(const+Rational%26+lhs,+const+Rational%26+rhs)%3B%0A%0A%23include+%3Ciosfwd%3E%0A%0Astd::ostream%26+operator%3C%3C(std::ostream%26+stream,+const+Rational%26+value)%3B%0Astd::istream%26+operator%3E%3E(std::istream%26+stream,+Rational%26+value)%3B%0A%23include+%3Ciostream%3E%0A%0Aint+maximum(int+a,+int+b)+%7B%0A++++return+a+%3E+b+%3F+a+:+b%3B%0A%7D%0A%0Aconst+Rational%26+maximum(const+Rational%26+a,+const+Rational%26+b)+%7B%0A++++return+a+%3E+b+%3F+a+:+b%3B%0A%7D%0A%0Aint+main()+%7B%0A++++const+Rational+half%7B1,+2%7D%3B%0A++++const+Rational+third%7B1,+3%7D%3B%0A++++std::cout+%3C%3C+maximum(10,+20)+%3C%3C+!'%5Cn!'%3B%0A++++std::cout+%3C%3C+maximum(half,+third)+%3C%3C+!'%5Cn!'%3B%0A%7D%0A%0A%0A%23include+%3Climits%3E%0A%0Astatic_assert(std::numeric_limits%3Clong+long%3E::digits%0A++++++++++++++%3E%3D+2+*+std::numeric_limits%3Cint%3E::digits)%3B%0A%0Abool+operator%3C(const+Rational%26+lhs,+const+Rational%26+rhs)+%7B%0A++++return+static_cast%3Clong+long%3E(lhs.numerator())+*+rhs.denominator()%0A+++++++++%3C+static_cast%3Clong+long%3E(rhs.numerator())+*+lhs.denominator()%3B%0A%7D%0A%0A%0A%0Abool+operator%3E(const+Rational%26+lhs,+const+Rational%26+rhs)+%7B%0A++++return+rhs+%3C+lhs%3B%0A%7D%0A%0Abool+operator%3C%3D(const+Rational%26+lhs,+const+Rational%26+rhs)+%7B%0A++++return+!!(rhs+%3C+lhs)%3B%0A%7D%0A%0Abool+operator%3E%3D(const+Rational%26+lhs,+const+Rational%26+rhs)+%7B%0A++++return+!!(lhs+%3C+rhs)%3B%0A%7D%0A%0A%0A%23include+%3Costream%3E%0A%0Astd::ostream%26+operator%3C%3C(std::ostream%26+stream,+const+Rational%26+value)+%7B%0A++++stream+%3C%3C+value.numerator()+%3C%3C+!'/!'+%3C%3C+value.denominator()%3B%0A++++return+stream%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B23+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/max-overloads.cpp" compiler="clang2310" options="-std=c++23 -O0 -Wall -Wextra -pedantic" extra-sources="../examples/11-operator-overloading/rational-less.cpp ../examples/11-operator-overloading/rational-order.cpp ../examples/11-operator-overloading/rational-output.cpp" -->

[godbolt-12-max-deduction]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0Atemplate%3Cclass+T%3E%0Aconst+T%26+maximum(const+T%26+a,+const+T%26+b)+%7B%0A++++return+a+%3E+b+%3F+a+:+b%3B%0A%7D%0A%0Atemplate%3Cclass+T%3E%0Avoid+print(const+T%26+value)+%7B%0A++++std::cout+%3C%3C+value+%3C%3C+!'%5Cn!'%3B%0A%7D%0A%0Aint+main()+%7B%0A++++int+a+%3D+10%3B%0A++++int+b+%3D+20%3B%0A++++print%3Cint%3E(maximum%3Cint%3E(a,+b))%3B%0A++++print(maximum(a,+b))%3B%0A++++print(maximum%3Cdouble%3E(a,+b))%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B23+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/max-deduction.cpp" compiler="clang2310" options="-std=c++23 -O0 -Wall -Wextra -pedantic" -->

[godbolt-12-max-rational]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Climits%3E%0A%23include+%3Cnumeric%3E%0A%23include+%3Cstdexcept%3E%0Astatic_assert(std::numeric_limits%3Cint%3E::digits+%3C+std::numeric_limits%3Clong+long%3E::digits)%3B%0A%0Ainline+void+normalize_rational(int%26+numerator,+int%26+denominator)+%7B%0A++++if+(denominator+%3D%3D+0)+%7B%0A++++++++throw+std::invalid_argument(%22denominator+must+be+nonzero%22)%3B%0A++++%7D%0A++++long+long+n+%3D+numerator,+d+%3D+denominator%3B%0A++++const+auto+divisor+%3D+std::gcd(n,+d)%3B%0A++++n+/%3D+divisor%3B%0A++++d+/%3D+divisor%3B%0A++++if+(d+%3C+0)+%7B%0A++++++++n+%3D+-n%3B%0A++++++++d+%3D+-d%3B%0A++++%7D%0A++++if+(n+%3C+std::numeric_limits%3Cint%3E::min()+%7C%7C+n+%3E+std::numeric_limits%3Cint%3E::max()%0A++++++++%7C%7C+d+%3E+std::numeric_limits%3Cint%3E::max())+%7B%0A++++++++throw+std::overflow_error(%22normalized+rational+does+not+fit+in+int%22)%3B%0A++++%7D%0A++++numerator+%3D+static_cast%3Cint%3E(n)%3B%0A++++denominator+%3D+static_cast%3Cint%3E(d)%3B%0A%7D%0A%0Aclass+Rational+%7B%0Apublic:%0A++++explicit+Rational(int+numerator+%3D+0,+int+denominator+%3D+1)%0A++++++++:+numerator_(numerator),+denominator_(denominator)+%7B%0A++++++++normalize_rational(numerator_,+denominator_)%3B%0A++++%7D%0A++++Rational(const+Rational%26)+%3D+default%3B%0A++++Rational%26+operator%3D(const+Rational%26+other)%3B%0A++++Rational%26+operator%2B%3D(const+Rational%26+rhs)%3B%0A++++Rational%26+operator%2B%2B()%3B%0A++++Rational+operator%2B%2B(int)%3B%0A++++explicit+operator+float()+const+%7B%0A++++++++return+static_cast%3Cfloat%3E(numerator_)+/+denominator_%3B%0A++++%7D%0A%0A++++int+numerator()+const+%7B+return+numerator_%3B+%7D%0A++++int+denominator()+const+%7B+return+denominator_%3B+%7D%0A%0Aprivate:%0A++++int+numerator_%3B%0A++++int+denominator_%3B%0A%7D%3B%0A%0Abool+operator%3D%3D(const+Rational%26+lhs,+const+Rational%26+rhs)%3B%0Abool+operator!!%3D(const+Rational%26+lhs,+const+Rational%26+rhs)%3B%0Abool+operator%3C(const+Rational%26+lhs,+const+Rational%26+rhs)%3B%0Abool+operator%3E(const+Rational%26+lhs,+const+Rational%26+rhs)%3B%0Abool+operator%3C%3D(const+Rational%26+lhs,+const+Rational%26+rhs)%3B%0Abool+operator%3E%3D(const+Rational%26+lhs,+const+Rational%26+rhs)%3B%0A%0A%23include+%3Ciosfwd%3E%0A%0Astd::ostream%26+operator%3C%3C(std::ostream%26+stream,+const+Rational%26+value)%3B%0Astd::istream%26+operator%3E%3E(std::istream%26+stream,+Rational%26+value)%3B%0A%23include+%3Ciostream%3E%0A%0Atemplate%3Cclass+T%3E%0Aconst+T%26+maximum(const+T%26+a,+const+T%26+b)+%7B%0A++++return+a+%3E+b+%3F+a+:+b%3B%0A%7D%0A%0Atemplate%3Cclass+T%3E%0Avoid+print(const+T%26+value)+%7B%0A++++std::cout+%3C%3C+value+%3C%3C+!'%5Cn!'%3B%0A%7D%0A%0Aint+main()+%7B%0A++++const+Rational+half%7B1,+2%7D%3B%0A++++const+Rational+third%7B1,+3%7D%3B%0A++++print(maximum(half,+third))%3B%0A%7D%0A%0A%0A%23include+%3Climits%3E%0A%0Astatic_assert(std::numeric_limits%3Clong+long%3E::digits%0A++++++++++++++%3E%3D+2+*+std::numeric_limits%3Cint%3E::digits)%3B%0A%0Abool+operator%3C(const+Rational%26+lhs,+const+Rational%26+rhs)+%7B%0A++++return+static_cast%3Clong+long%3E(lhs.numerator())+*+rhs.denominator()%0A+++++++++%3C+static_cast%3Clong+long%3E(rhs.numerator())+*+lhs.denominator()%3B%0A%7D%0A%0A%0A%0Abool+operator%3E(const+Rational%26+lhs,+const+Rational%26+rhs)+%7B%0A++++return+rhs+%3C+lhs%3B%0A%7D%0A%0Abool+operator%3C%3D(const+Rational%26+lhs,+const+Rational%26+rhs)+%7B%0A++++return+!!(rhs+%3C+lhs)%3B%0A%7D%0A%0Abool+operator%3E%3D(const+Rational%26+lhs,+const+Rational%26+rhs)+%7B%0A++++return+!!(lhs+%3C+rhs)%3B%0A%7D%0A%0A%0A%23include+%3Costream%3E%0A%0Astd::ostream%26+operator%3C%3C(std::ostream%26+stream,+const+Rational%26+value)+%7B%0A++++stream+%3C%3C+value.numerator()+%3C%3C+!'/!'+%3C%3C+value.denominator()%3B%0A++++return+stream%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B23+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/max-rational.cpp" compiler="clang2310" options="-std=c++23 -O0 -Wall -Wextra -pedantic" extra-sources="../examples/11-operator-overloading/rational-less.cpp ../examples/11-operator-overloading/rational-order.cpp ../examples/11-operator-overloading/rational-output.cpp" -->


[godbolt-12-max-explicit]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0Atemplate%3Cclass+T%3E%0Aconst+T%26+maximum(const+T%26+a,+const+T%26+b)+%7B%0A++++return+a+%3E+b+%3F+a+:+b%3B%0A%7D%0A%0Atemplate%3Cclass+T%3E%0Avoid+print(const+T%26+value)+%7B%0A++++std::cout+%3C%3C+value+%3C%3C+!'%5Cn!'%3B%0A%7D%0A%0Aint+main()+%7B%0A++++//+print(maximum(10,+20.2))%3B+//+%D0%9E%D1%88%D0%B8%D0%B1%D0%BA%D0%B0:+T+%D0%B2%D1%8B%D0%B2%D0%BE%D0%B4%D0%B8%D1%82%D1%81%D1%8F+%D0%BA%D0%B0%D0%BA+int+%D0%B8+double.%0A++++print(maximum%3Cdouble%3E(10,+20.2))%3B%0A++++print(maximum(10.0,+20.2))%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B23+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/max-explicit.cpp" compiler="clang2310" options="-std=c++23 -O0 -Wall -Wextra -pedantic" -->

[godbolt-12-max-strings]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0Atemplate%3Cclass+T%3E%0Aconst+T%26+maximum(const+T%26+a,+const+T%26+b)+%7B%0A++++return+a+%3E+b+%3F+a+:+b%3B%0A%7D%0A%0Atemplate%3Cclass+T%3E%0Avoid+print(const+T%26+value)+%7B%0A++++std::cout+%3C%3C+value+%3C%3C+!'%5Cn!'%3B%0A%7D%0A%23include+%3Cstring%3E%0A%0Aint+main()+%7B%0A++++std::string+first+%3D+%22def%22%3B%0A++++std::string+second+%3D+%22abc%22%3B%0A++++print(maximum(first,+second))%3B%0A%0A++++//+print(maximum(%22def%22,+%22abc%22))%3B+//+%D0%A1%D1%80%D0%B0%D0%B2%D0%BD%D0%B8%D0%B2%D0%B0%D1%8E%D1%82%D1%81%D1%8F+%D0%B0%D0%B4%D1%80%D0%B5%D1%81%D0%B0.%0A++++print(maximum%3Cstd::string%3E(%22def%22,+%22abc%22))%3B%0A++++//+const+auto%26+ref+%3D+maximum%3Cstd::string%3E(%22def%22,+%22abc%22)%3B+//+%D0%92%D0%B8%D1%81%D1%8F%D1%87%D0%B0%D1%8F+%D1%81%D1%81%D1%8B%D0%BB%D0%BA%D0%B0.%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/max-strings.cpp" compiler="clang2310" options="-std=c++20 -O0" -->

[godbolt-12-max-lifetime]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0Atemplate%3Cclass+T%3E%0Aconst+T%26+maximum(const+T%26+a,+const+T%26+b)+%7B%0A++++return+a+%3E+b+%3F+a+:+b%3B%0A%7D%0A%0Atemplate%3Cclass+T%3E%0Avoid+print(const+T%26+value)+%7B%0A++++std::cout+%3C%3C+value+%3C%3C+!'%5Cn!'%3B%0A%7D%0A%0Aint+main()+%7B%0A++++int+a+%3D+10%3B%0A++++int+b+%3D+20%3B%0A++++const+int%26+reference+%3D+maximum(a,+b)%3B%0A++++b+%3D+30%3B%0A++++print(reference)%3B%0A%0A++++int+value+%3D+maximum(10,+20)%3B%0A++++print(value)%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B23+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/max-lifetime.cpp" compiler="clang2310" options="-std=c++23 -O0 -Wall -Wextra -pedantic" -->

[godbolt-12-for-each-use]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0Atemplate%3Cclass+T%3E%0Aconst+T%26+maximum(const+T%26+a,+const+T%26+b)+%7B%0A++++return+a+%3E+b+%3F+a+:+b%3B%0A%7D%0A%0Atemplate%3Cclass+T%3E%0Avoid+print(const+T%26+value)+%7B%0A++++std::cout+%3C%3C+value+%3C%3C+!'%5Cn!'%3B%0A%7D%0A%0Atemplate%3Cclass+InputIt,+class+UnaryFunc%3E%0Avoid+for_each(InputIt+first,+InputIt+last,+UnaryFunc+function)+%7B%0A++++for+(%3B+first+!!%3D+last%3B+%2B%2Bfirst)+%7B%0A++++++++function(*first)%3B%0A++++%7D%0A%7D%0A%0Aint+main()+%7B%0A++++int+values%5B%5D%7B1,+2,+3,+4,+5%7D%3B%0A++++for_each(values,+values+%2B+5,+print%3Cint%3E)%3B%0A++++for_each(values,+values,+print%3Cint%3E)%3B+//+%D0%9F%D1%83%D1%81%D1%82%D0%BE%D0%B9+%D0%B4%D0%B8%D0%B0%D0%BF%D0%B0%D0%B7%D0%BE%D0%BD.%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B23+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/for-each-use.cpp" compiler="clang2310" options="-std=c++23 -O0 -Wall -Wextra -pedantic" -->

[godbolt-12-pair-use]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%0Atemplate%3Ctypename+T1,+typename+T2%3E%0Aclass+Pair+%7B%0Apublic:%0A++++Pair()+%3D+default%3B%0A++++Pair(const+T1%26+first,+const+T2%26+second)%0A++++++++:+first_(first),+second_(second)+%7B%7D%0A%0A++++const+T1%26+first()+const+%7B+return+first_%3B+%7D%0A++++const+T2%26+second()+const+%7B+return+second_%3B+%7D%0A%0Aprivate:%0A++++T1+first_%7B%7D%3B%0A++++T2+second_%7B%7D%3B%0A%7D%3B%0A%23include+%3Costream%3E%0A%0Atemplate%3Ctypename+T1,+typename+T2%3E%0Astd::ostream%26+operator%3C%3C(std::ostream%26+stream,+const+Pair%3CT1,+T2%3E%26+pair)+%7B%0A++++return+stream+%3C%3C+%22Pair(%22+%3C%3C+pair.first()+%3C%3C+%22,+%22+%3C%3C+pair.second()+%3C%3C+!')!'%3B%0A%7D%0A%23include+%3Ciostream%3E%0A%23include+%3Cstring%3E%0A%0Aint+main()+%7B%0A++++Pair%3Cint,+float%3E+numbers%7B10,+11.2f%7D%3B%0A++++Pair%3Cstd::string,+int%3E+record%7B%22qwerty%22,+23%7D%3B%0A++++std::cout+%3C%3C+numbers+%3C%3C+!'%5Cn!'+%3C%3C+record+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B23+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/pair-use.cpp" compiler="clang2310" options="-std=c++23 -O0 -Wall -Wextra -pedantic" -->

[godbolt-12-pair-assignment]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%0Atemplate%3Ctypename+T1,+typename+T2%3E%0Aclass+Pair+%7B%0Apublic:%0A++++Pair()+%3D+default%3B%0A++++Pair(const+T1%26+first,+const+T2%26+second)%0A++++++++:+first_(first),+second_(second)+%7B%7D%0A%0A++++const+T1%26+first()+const+%7B+return+first_%3B+%7D%0A++++const+T2%26+second()+const+%7B+return+second_%3B+%7D%0A%0Aprivate:%0A++++T1+first_%7B%7D%3B%0A++++T2+second_%7B%7D%3B%0A%7D%3B%0A%23include+%3Costream%3E%0A%0Atemplate%3Ctypename+T1,+typename+T2%3E%0Astd::ostream%26+operator%3C%3C(std::ostream%26+stream,+const+Pair%3CT1,+T2%3E%26+pair)+%7B%0A++++return+stream+%3C%3C+%22Pair(%22+%3C%3C+pair.first()+%3C%3C+%22,+%22+%3C%3C+pair.second()+%3C%3C+!')!'%3B%0A%7D%0A%23include+%3Ciostream%3E%0A%0Aint+main()+%7B%0A++++Pair%3Cint,+float%3E+source%7B10,+11.2f%7D%3B%0A++++Pair%3Cint,+float%3E+copy%3B%0A++++std::cout+%3C%3C+copy+%3C%3C+!'%5Cn!'%3B%0A++++copy+%3D+source%3B%0A++++std::cout+%3C%3C+copy+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B23+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/pair-assignment.cpp" compiler="clang2310" options="-std=c++23 -O0 -Wall -Wextra -pedantic" -->

[godbolt-12-pair-assignment-error]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%0Atemplate%3Ctypename+T1,+typename+T2%3E%0Aclass+Pair+%7B%0Apublic:%0A++++Pair()+%3D+default%3B%0A++++Pair(const+T1%26+first,+const+T2%26+second)%0A++++++++:+first_(first),+second_(second)+%7B%7D%0A%0A++++const+T1%26+first()+const+%7B+return+first_%3B+%7D%0A++++const+T2%26+second()+const+%7B+return+second_%3B+%7D%0A%0Aprivate:%0A++++T1+first_%7B%7D%3B%0A++++T2+second_%7B%7D%3B%0A%7D%3B%0A%0Aint+main()+%7B%0A++++Pair%3Cint,+float%3E+source%7B10,+11.2f%7D%3B%0A++++Pair%3Cdouble,+double%3E+destination%3B%0A++++destination+%3D+source%3B%0A%7D%0A'),l:'5'),(h:compiler,i:(compiler:clang2310,filters:(binary:'1',binaryObject:'1',execute:'1'),j:1,lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B23+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/pair-assignment-error.cpp" compiler="clang2310" options="-std=c++23 -O0 -Wall -Wextra -pedantic" mode="compiler" -->

[godbolt-12-pair-conversion]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%0Atemplate%3Cclass+T1,+class+T2%3E%0Aclass+Pair+%7B%0Apublic:%0A++++Pair()+%3D+default%3B%0A++++Pair(const+T1%26+first,+const+T2%26+second)%0A++++++++:+first_(first),+second_(second)+%7B%7D%0A%0A++++const+T1%26+first()+const+%7B+return+first_%3B+%7D%0A++++const+T2%26+second()+const+%7B+return+second_%3B+%7D%0A%0A++++template%3Cclass+U1,+class+U2%3E%0A++++Pair%26+operator%3D(const+Pair%3CU1,+U2%3E%26+other)%3B%0A%0Aprivate:%0A++++T1+first_%7B%7D%3B%0A++++T2+second_%7B%7D%3B%0A%7D%3B%0A%0A%0Atemplate%3Cclass+T1,+class+T2%3E%0Atemplate%3Cclass+U1,+class+U2%3E%0APair%3CT1,+T2%3E%26+Pair%3CT1,+T2%3E::operator%3D(const+Pair%3CU1,+U2%3E%26+other)+%7B%0A++++first_+%3D+other.first()%3B%0A++++second_+%3D+other.second()%3B%0A++++return+*this%3B%0A%7D%0A%23include+%3Ciostream%3E%0A%0Aint+main()+%7B%0A++++Pair%3Cint,+float%3E+source%7B10,+11.25f%7D%3B%0A++++Pair%3Cdouble,+double%3E+destination%3B%0A++++destination+%3D+source%3B%0A++++std::cout+%3C%3C+destination.first()+%3C%3C+!'+!'+%3C%3C+destination.second()+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B23+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/pair-conversion.cpp" compiler="clang2310" options="-std=c++23 -O0 -Wall -Wextra -pedantic" -->

[godbolt-12-pair-ctad]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%0Atemplate%3Ctypename+T1,+typename+T2%3E%0Aclass+Pair+%7B%0Apublic:%0A++++Pair()+%3D+default%3B%0A++++Pair(const+T1%26+first,+const+T2%26+second)%0A++++++++:+first_(first),+second_(second)+%7B%7D%0A%0A++++const+T1%26+first()+const+%7B+return+first_%3B+%7D%0A++++const+T2%26+second()+const+%7B+return+second_%3B+%7D%0A%0Aprivate:%0A++++T1+first_%7B%7D%3B%0A++++T2+second_%7B%7D%3B%0A%7D%3B%0A%23include+%3Costream%3E%0A%0Atemplate%3Ctypename+T1,+typename+T2%3E%0Astd::ostream%26+operator%3C%3C(std::ostream%26+stream,+const+Pair%3CT1,+T2%3E%26+pair)+%7B%0A++++return+stream+%3C%3C+%22Pair(%22+%3C%3C+pair.first()+%3C%3C+%22,+%22+%3C%3C+pair.second()+%3C%3C+!')!'%3B%0A%7D%0A%23include+%3Ciostream%3E%0A%23include+%3Cstring%3E%0A%0Aint+main()+%7B%0A++++Pair+numbers%7B10,+11.2%7D%3B%0A++++Pair+record%7Bstd::string%7B%22qwerty%22%7D,+23%7D%3B%0A++++std::cout+%3C%3C+numbers+%3C%3C+!'%5Cn!'+%3C%3C+record+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B23+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/pair-ctad.cpp" compiler="clang2310" options="-std=c++23 -O0 -Wall -Wextra -pedantic" -->

[godbolt-12-ctad-default-error]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%0Atemplate%3Ctypename+T1,+typename+T2%3E%0Aclass+Pair+%7B%0Apublic:%0A++++Pair()+%3D+default%3B%0A++++Pair(const+T1%26+first,+const+T2%26+second)%0A++++++++:+first_(first),+second_(second)+%7B%7D%0A%0A++++const+T1%26+first()+const+%7B+return+first_%3B+%7D%0A++++const+T2%26+second()+const+%7B+return+second_%3B+%7D%0A%0Aprivate:%0A++++T1+first_%7B%7D%3B%0A++++T2+second_%7B%7D%3B%0A%7D%3B%0A%0Aint+main()+%7B%0A++++Pair+pair%3B%0A++++(void)pair%3B%0A%7D%0A'),l:'5'),(h:compiler,i:(compiler:clang2310,filters:(binary:'1',binaryObject:'1',execute:'1'),j:1,lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B23+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/ctad-default-error.cpp" compiler="clang2310" options="-std=c++23 -O0 -Wall -Wextra -pedantic" mode="compiler" -->

[godbolt-12-array-use]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ccstddef%3E%0A%0Atemplate%3Ctypename+T,+std::size_t+N%3E%0Aclass+Array+%7B%0A++++static_assert(N+%3E+0,+%22Array+requires+a+positive+size%22)%3B%0A%0Apublic:%0A++++T%26+operator%5B%5D(std::size_t+index)+%7B+return+data_%5Bindex%5D%3B+%7D%0A++++const+T%26+operator%5B%5D(std::size_t+index)+const+%7B+return+data_%5Bindex%5D%3B+%7D%0A++++constexpr+std::size_t+size()+const+%7B+return+N%3B+%7D%0A%0Aprivate:%0A++++T+data_%5BN%5D%7B%7D%3B%0A%7D%3B%0A%23include+%3Ciostream%3E%0A%0Aint+main()+%7B%0A++++Array%3Cint,+3%3E+values%3B%0A++++values%5B0%5D+%3D+10%3B%0A++++const+Array%3Cint,+3%3E%26+view+%3D+values%3B%0A++++std::cout+%3C%3C+view%5B0%5D+%3C%3C+!'+!'+%3C%3C+view%5B1%5D+%3C%3C+!'%5Cn!'%3B%0A++++std::cout+%3C%3C+values.size()+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B23+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/array-use.cpp" compiler="clang2310" options="-std=c++23 -O0 -Wall -Wextra -pedantic" -->

[godbolt-12-array-runtime-size-error]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ccstddef%3E%0A%0Atemplate%3Ctypename+T,+std::size_t+N%3E%0Aclass+Array+%7B%0A++++static_assert(N+%3E+0,+%22Array+requires+a+positive+size%22)%3B%0A%0Apublic:%0A++++T%26+operator%5B%5D(std::size_t+index)+%7B+return+data_%5Bindex%5D%3B+%7D%0A++++const+T%26+operator%5B%5D(std::size_t+index)+const+%7B+return+data_%5Bindex%5D%3B+%7D%0A++++constexpr+std::size_t+size()+const+%7B+return+N%3B+%7D%0A%0Aprivate:%0A++++T+data_%5BN%5D%7B%7D%3B%0A%7D%3B%0A%23include+%3Ciostream%3E%0A%0Aint+main()+%7B%0A++++std::size_t+size+%3D+0%3B%0A++++std::cin+%3E%3E+size%3B%0A++++Array%3Cint,+size%3E+values%3B%0A++++(void)values%3B%0A%7D%0A'),l:'5'),(h:compiler,i:(compiler:clang2310,filters:(binary:'1',binaryObject:'1',execute:'1'),j:1,lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B23+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/array-runtime-size-error.cpp" compiler="clang2310" options="-std=c++23 -O0 -Wall -Wextra -pedantic" mode="compiler" -->

[godbolt-12-sort-use]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%0Atemplate%3Cclass+T%3E%0Astruct+Less+%7B%0A++++bool+operator()(const+T%26+a,+const+T%26+b)+const+%7B%0A++++++++return+a+%3C+b%3B%0A++++%7D%0A%7D%3B%0A%0Atemplate%3Cclass+T%3E%0Astruct+Greater+%7B%0A++++bool+operator()(const+T%26+a,+const+T%26+b)+const+%7B%0A++++++++return+a+%3E+b%3B%0A++++%7D%0A%7D%3B%0A%23include+%3Ccstddef%3E%0A%23include+%3Cutility%3E%0A%0Atemplate%3Cclass+T,+class+Compare+%3D+Less%3CT%3E%3E%0Avoid+bubble_sort(T*+first,+T*+last,+Compare+compare+%3D+Compare%7B%7D)+%7B%0A++++if+(first+%3D%3D+last)+%7B%0A++++++++return%3B%0A++++%7D%0A++++for+(std::ptrdiff_t+count+%3D+last+-+first%3B+count+%3E+1%3B+--count)+%7B%0A++++++++for+(std::ptrdiff_t+i+%3D+0%3B+i+%2B+1+%3C+count%3B+%2B%2Bi)+%7B%0A++++++++++++if+(compare(first%5Bi+%2B+1%5D,+first%5Bi%5D))+%7B%0A++++++++++++++++std::swap(first%5Bi%5D,+first%5Bi+%2B+1%5D)%3B%0A++++++++++++%7D%0A++++++++%7D%0A++++%7D%0A%7D%0A%23include+%3Ciostream%3E%0A%0Aint+main()+%7B%0A++++int+values%5B%5D%7B3,+1,+2,+1%7D%3B%0A++++bubble_sort(values,+values+%2B+4)%3B%0A++++for+(int+value+:+values)+%7B%0A++++++++std::cout+%3C%3C+value+%3C%3C+!'+!'%3B%0A++++%7D%0A++++std::cout+%3C%3C+!'%5Cn!'%3B%0A%0A++++bubble_sort(values,+values+%2B+4,+Greater%3Cint%3E%7B%7D)%3B%0A++++for+(int+value+:+values)+%7B%0A++++++++std::cout+%3C%3C+value+%3C%3C+!'+!'%3B%0A++++%7D%0A++++std::cout+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B23+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/sort-use.cpp" compiler="clang2310" options="-std=c++23 -O0 -Wall -Wextra -pedantic" -->

[godbolt-12-factorial-use]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ccstdint%3E%0A%0Atemplate%3Cunsigned+N%3E%0Astruct+Factorial+%7B%0A++++static_assert(N+%3C%3D+20,+%22Factorial+does+not+fit+in+uint64_t%22)%3B%0A++++static+constexpr+std::uint64_t+value+%3D%0A++++++++N+*+Factorial%3CN+-+1%3E::value%3B%0A%7D%3B%0A%0Atemplate%3C%3E%0Astruct+Factorial%3C0%3E+%7B%0A++++static+constexpr+std::uint64_t+value+%3D+1%3B%0A%7D%3B%0A%23include+%3Ciostream%3E%0A%0Aint+main()+%7B%0A++++static_assert(Factorial%3C5%3E::value+%3D%3D+120)%3B%0A++++std::cout+%3C%3C+Factorial%3C5%3E::value+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B23+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/factorial-use.cpp" compiler="clang2310" options="-std=c++23 -O0 -Wall -Wextra -pedantic" -->

[godbolt-12-fibonacci-use]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ccstdint%3E%0A%0Atemplate%3Cunsigned+N%3E%0Astruct+Fibonacci+%7B%0A++++static_assert(N+%3C%3D+93,+%22Fibonacci+number+does+not+fit+in+uint64_t%22)%3B%0A++++static+constexpr+std::uint64_t+value+%3D%0A++++++++Fibonacci%3CN+-+1%3E::value+%2B+Fibonacci%3CN+-+2%3E::value%3B%0A%7D%3B%0A%0Atemplate%3C%3E%0Astruct+Fibonacci%3C0%3E+%7B%0A++++static+constexpr+std::uint64_t+value+%3D+0%3B%0A%7D%3B%0A%0Atemplate%3C%3E%0Astruct+Fibonacci%3C1%3E+%7B%0A++++static+constexpr+std::uint64_t+value+%3D+1%3B%0A%7D%3B%0A%23include+%3Ciostream%3E%0A%0Aint+main()+%7B%0A++++static_assert(Fibonacci%3C10%3E::value+%3D%3D+55)%3B%0A++++std::cout+%3C%3C+Fibonacci%3C10%3E::value+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B23+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/fibonacci-use.cpp" compiler="clang2310" options="-std=c++23 -O0 -Wall -Wextra -pedantic" -->



[godbolt-12-std-array-use]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Carray%3E%0A%23include+%3Ciostream%3E%0A%0Aint+main()+%7B%0A++++std::array%3Cint,+3%3E+values%7B10,+20,+30%7D%3B%0A++++std::cout+%3C%3C+values%5B0%5D+%3C%3C+!'+!'+%3C%3C+values.size()+%3C%3C+!'%5Cn!'%3B%0A%0A++++std::array%3Cint,+0%3E+empty%3B%0A++++std::cout+%3C%3C+std::boolalpha+%3C%3C+empty.empty()+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B23+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/std-array-use.cpp" compiler="clang2310" options="-std=c++23 -O0 -Wall -Wextra -pedantic" -->

[godbolt-12-box-use]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%23include+%3Cstring%3E%0A%0Atemplate%3Cclass+T%3E%0Astruct+Box+%7B%0A++++T+value%7B%7D%3B%0A%0A++++void+reset()+%7B%0A++++++++value.clear()%3B%0A++++%7D%0A%7D%3B%0A%0Aint+main()+%7B%0A++++Box%3Cint%3E+number%7B42%7D%3B%0A++++std::cout+%3C%3C+number.value+%3C%3C+!'%5Cn!'%3B%0A++++//+number.reset()%3B+//+%D0%9E%D1%88%D0%B8%D0%B1%D0%BA%D0%B0:+%D1%83+int+%D0%BD%D0%B5%D1%82+clear().%0A%0A++++Box%3Cstd::string%3E+text%7B%22hello%22%7D%3B%0A++++text.reset()%3B%0A++++std::cout+%3C%3C+std::boolalpha+%3C%3C+text.value.empty()+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B23+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/box-use.cpp" compiler="clang2310" options="-std=c++23 -O0 -Wall -Wextra -pedantic" -->

[godbolt-12-default-argument-use]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0Atemplate%3Cclass+T%3E%0Avoid+print_value(T+value+%3D+0)+%7B%0A++++std::cout+%3C%3C+value+%3C%3C+!'%5Cn!'%3B%0A%7D%0A%0Aint+main()+%7B%0A++++print_value%3Cint%3E()%3B%0A++++//+print_value()%3B+//+%D0%9E%D1%88%D0%B8%D0%B1%D0%BA%D0%B0:+%D0%BD%D0%B5%D0%BB%D1%8C%D0%B7%D1%8F+%D0%B2%D1%8B%D0%B2%D0%B5%D1%81%D1%82%D0%B8+T+%D0%B8%D0%B7+%D0%B7%D0%BD%D0%B0%D1%87%D0%B5%D0%BD%D0%B8%D1%8F+%D0%BF%D0%BE+%D1%83%D0%BC%D0%BE%D0%BB%D1%87%D0%B0%D0%BD%D0%B8%D1%8E.%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B23+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/default-argument-use.cpp" compiler="clang2310" options="-std=c++23 -O0 -Wall -Wextra -pedantic" -->


[godbolt-12-max-macro]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0A%23define+MAX(a,+b)+((a)+%3E+(b)+%3F+(a)+:+(b))%0A%0Aint+main()+%7B%0A++++const+char*+first+%3D+%22def%22%3B%0A++++const+char*+second+%3D+%22abc%22%3B%0A++++std::cout+%3C%3C+MAX(first,+second)+%3C%3C+!'%5Cn!'%3B%0A%0A++++int+x+%3D+1%3B%0A++++int+result+%3D+MAX(%2B%2Bx,+0)%3B%0A++++std::cout+%3C%3C+result+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/max-macro.cpp" compiler="clang2310" options="-std=c++20 -O0" -->

[godbolt-12-compile-time-limits]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ccstdint%3E%0A%0Atemplate%3Cunsigned+N%3E%0Astruct+Factorial+%7B%0A++++static_assert(N+%3C%3D+20,+%22Factorial+does+not+fit+in+uint64_t%22)%3B%0A++++static+constexpr+std::uint64_t+value+%3D%0A++++++++N+*+Factorial%3CN+-+1%3E::value%3B%0A%7D%3B%0A%0Atemplate%3C%3E%0Astruct+Factorial%3C0%3E+%7B%0A++++static+constexpr+std::uint64_t+value+%3D+1%3B%0A%7D%3B%0A%23include+%3Ccstdint%3E%0A%0Atemplate%3Cunsigned+N%3E%0Astruct+Fibonacci+%7B%0A++++static_assert(N+%3C%3D+93,+%22Fibonacci+number+does+not+fit+in+uint64_t%22)%3B%0A++++static+constexpr+std::uint64_t+value+%3D%0A++++++++Fibonacci%3CN+-+1%3E::value+%2B+Fibonacci%3CN+-+2%3E::value%3B%0A%7D%3B%0A%0Atemplate%3C%3E%0Astruct+Fibonacci%3C0%3E+%7B%0A++++static+constexpr+std::uint64_t+value+%3D+0%3B%0A%7D%3B%0A%0Atemplate%3C%3E%0Astruct+Fibonacci%3C1%3E+%7B%0A++++static+constexpr+std::uint64_t+value+%3D+1%3B%0A%7D%3B%0A%23include+%3Ciostream%3E%0A%0Aint+main()+%7B%0A++++std::cout+%3C%3C+Factorial%3C20%3E::value+%3C%3C+!'%5Cn!'%3B%0A++++std::cout+%3C%3C+Fibonacci%3C93%3E::value+%3C%3C+!'%5Cn!'%3B%0A++++//+(void)Factorial%3C21%3E::value%3B+//+%D0%9E%D1%88%D0%B8%D0%B1%D0%BA%D0%B0:+21!!+%D0%BD%D0%B5+%D0%BF%D0%BE%D0%BC%D0%B5%D1%89%D0%B0%D0%B5%D1%82%D1%81%D1%8F+%D0%B2+uint64_t.%0A++++//+(void)Fibonacci%3C94%3E::value%3B+//+%D0%9E%D1%88%D0%B8%D0%B1%D0%BA%D0%B0:+F(94)+%D0%BD%D0%B5+%D0%BF%D0%BE%D0%BC%D0%B5%D1%89%D0%B0%D0%B5%D1%82%D1%81%D1%8F+%D0%B2+uint64_t.%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B23+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/compile-time-limits.cpp" compiler="clang2310" options="-std=c++23 -O0 -Wall -Wextra -pedantic" -->

[godbolt-12-less-c-strings]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%0Atemplate%3Cclass+T%3E%0Astruct+Less+%7B%0A++++bool+operator()(const+T%26+a,+const+T%26+b)+const+%7B%0A++++++++return+a+%3C+b%3B%0A++++%7D%0A%7D%3B%0A%0Atemplate%3Cclass+T%3E%0Astruct+Greater+%7B%0A++++bool+operator()(const+T%26+a,+const+T%26+b)+const+%7B%0A++++++++return+a+%3E+b%3B%0A++++%7D%0A%7D%3B%0A%23include+%3Ccstring%3E%0A%23include+%3Ciostream%3E%0A%0Atemplate%3C%3E%0Astruct+Less%3Cconst+char*%3E+%7B%0A++++bool+operator()(const+char*+a,+const+char*+b)+const+%7B%0A++++++++return+std::strcmp(a,+b)+%3C+0%3B%0A++++%7D%0A%7D%3B%0A%0Aint+main()+%7B%0A++++Less%3Cconst+char*%3E+before%3B%0A++++std::cout+%3C%3C+std::boolalpha+%3C%3C+before(%22abc%22,+%22def%22)+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/less-c-strings.cpp" compiler="clang2310" options="-std=c++20 -O0" -->

[godbolt-12-order-options]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'enum+class+Order+%7B+ascending,+descending+%7D%3B%0A%0Atemplate%3COrder+Direction,+bool+Strict%3E%0Aconstexpr+bool+in_order(int+a,+int+b)+%7B%0A++++if+(a+%3D%3D+b)+%7B%0A++++++++return+!!Strict%3B%0A++++%7D%0A++++return+Direction+%3D%3D+Order::ascending+%3F+a+%3C+b+:+a+%3E+b%3B%0A%7D%0A%0Aint+main()+%7B%0A++++static_assert(in_order%3COrder::descending,+true%3E(5,+3))%3B%0A++++static_assert(in_order%3COrder::ascending,+false%3E(3,+3))%3B%0A++++static_assert(!!in_order%3COrder::ascending,+true%3E(3,+3))%3B%0A%7D%0A'),l:'5'),(h:compiler,i:(compiler:clang2310,filters:(binary:'1',binaryObject:'1',execute:'1'),j:1,lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/order-options.cpp" compiler="clang2310" options="-std=c++20 -O0" mode="compiler" -->

[godbolt-12-request-counters]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0Aint+requests+%3D+0%3B%0Aint+failures+%3D+0%3B%0A%0Atemplate%3Cint%26+Total,+int*+Errors+%3D+nullptr%3E%0Avoid+record(bool+success)+%7B%0A++++%2B%2BTotal%3B%0A++++if+constexpr+(Errors+!!%3D+nullptr)+%7B%0A++++++++if+(!!success)+%7B%0A++++++++++++%2B%2B*Errors%3B%0A++++++++%7D%0A++++%7D%0A%7D%0A%0Aint+main()+%7B%0A++++record%3Crequests%3E(true)%3B%0A++++record%3Crequests,+%26failures%3E(false)%3B%0A++++std::cout+%3C%3C+requests+%3C%3C+!'+!'+%3C%3C+failures+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/request-counters.cpp" compiler="clang2310" options="-std=c++20 -O0" -->

[godbolt-12-optional-transform]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'constexpr+int+twice(int+value)+%7B%0A++++return+2+*+value%3B%0A%7D%0A%0Atemplate%3Cauto+Transform%3E%0Aconstexpr+int+apply(int+value)+%7B%0A++++if+constexpr+(Transform+%3D%3D+nullptr)+%7B%0A++++++++return+value%3B%0A++++%7D+else+%7B%0A++++++++return+Transform(value)%3B%0A++++%7D%0A%7D%0A%0Aint+main()+%7B%0A++++static_assert(apply%3C%26twice%3E(3)+%3D%3D+6)%3B%0A++++static_assert(apply%3Cnullptr%3E(3)+%3D%3D+3)%3B%0A%7D%0A'),l:'5'),(h:compiler,i:(compiler:clang2310,filters:(binary:'1',binaryObject:'1',execute:'1'),j:1,lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/optional-transform.cpp" compiler="clang2310" options="-std=c++20 -O0" mode="compiler" -->

[godbolt-12-score-field]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'struct+Score+%7B%0A++++int+exam%3B%0A++++int+project%3B%0A%7D%3B%0A%0Atemplate%3Cint+Score::*+Field%3E%0Aconstexpr+bool+passed(const+Score%26+score)+%7B%0A++++return+score.*Field+%3E%3D+60%3B%0A%7D%0A%0Aint+main()+%7B%0A++++constexpr+Score+score%7B75,+50%7D%3B%0A++++static_assert(passed%3C%26Score::exam%3E(score))%3B%0A++++static_assert(!!passed%3C%26Score::project%3E(score))%3B%0A%7D%0A'),l:'5'),(h:compiler,i:(compiler:clang2310,filters:(binary:'1',binaryObject:'1',execute:'1'),j:1,lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/score-field.cpp" compiler="clang2310" options="-std=c++20 -O0" mode="compiler" -->

[godbolt-12-circle]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'struct+Point+%7B%0A++++int+x%3B%0A++++int+y%3B%0A%7D%3B%0A%0Atemplate%3CPoint+Center,+double+Radius%3E%0Aconstexpr+bool+contains(Point+point)+%7B%0A++++static_assert(Radius+%3E%3D+0)%3B%0A++++const+double+dx+%3D+static_cast%3Cdouble%3E(point.x)+-+Center.x%3B%0A++++const+double+dy+%3D+static_cast%3Cdouble%3E(point.y)+-+Center.y%3B%0A++++return+dx+*+dx+%2B+dy+*+dy+%3C%3D+Radius+*+Radius%3B%0A%7D%0A%0Aint+main()+%7B%0A++++static_assert(contains%3CPoint%7B1,+2%7D,+2.5%3E(%7B3,+3%7D))%3B%0A++++static_assert(!!contains%3CPoint%7B1,+2%7D,+2.5%3E(%7B4,+2%7D))%3B%0A%7D%0A'),l:'5'),(h:compiler,i:(compiler:clang2310,filters:(binary:'1',binaryObject:'1',execute:'1'),j:1,lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/circle.cpp" compiler="clang2310" options="-std=c++20 -O0" mode="compiler" -->

[godbolt-12-ordered-pair]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%0Atemplate%3Ctypename+T1,+typename+T2%3E%0Aclass+Pair+%7B%0Apublic:%0A++++Pair()+%3D+default%3B%0A++++Pair(const+T1%26+first,+const+T2%26+second)%0A++++++++:+first_(first),+second_(second)+%7B%7D%0A%0A++++const+T1%26+first()+const+%7B+return+first_%3B+%7D%0A++++const+T2%26+second()+const+%7B+return+second_%3B+%7D%0A%0Aprivate:%0A++++T1+first_%7B%7D%3B%0A++++T2+second_%7B%7D%3B%0A%7D%3B%0A%23include+%3Ciostream%3E%0A%23include+%3Cutility%3E%0A%0Atemplate%3Ctemplate%3Cclass,+class%3E+class+P,+class+T%3E%0AP%3CT,+T%3E+ordered_pair(T+a,+T+b)+%7B%0A++++if+(b+%3C+a)+%7B%0A++++++++return+%7Bb,+a%7D%3B%0A++++%7D%0A++++return+%7Ba,+b%7D%3B%0A%7D%0A%0Aint+main()+%7B%0A++++auto+custom+%3D+ordered_pair%3CPair%3E(7,+3)%3B%0A++++auto+standard+%3D+ordered_pair%3Cstd::pair%3E(7,+3)%3B%0A++++std::cout+%3C%3C+custom.first()+%3C%3C+!'+!'+%3C%3C+standard.first+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/ordered-pair.cpp" compiler="clang2310" options="-std=c++20 -O0" -->

[godbolt-12-type-pack]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ccstddef%3E%0A%0Atemplate%3Cclass...+Types%3E%0Aconstexpr+std::size_t+total_bytes+%3D+(0+%2B+...+%2B+sizeof(Types))%3B%0A%0Aint+main()+%7B%0A++++static_assert(total_bytes%3C%3E+%3D%3D+0)%3B%0A++++static_assert(total_bytes%3Cint,+char%3E+%3D%3D+sizeof(int)+%2B+sizeof(char))%3B%0A%7D%0A'),l:'5'),(h:compiler,i:(compiler:clang2310,filters:(binary:'1',binaryObject:'1',execute:'1'),j:1,lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/12-templates/type-pack.cpp" compiler="clang2310" options="-std=c++20 -O0" mode="compiler" -->
