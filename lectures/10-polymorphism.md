---
title: "Лекция 10. Полиморфизм"
---

::: {.content-visible unless-format="revealjs"}

[Открыть слайды](../slides/lectures/10-polymorphism.html){.btn .btn-outline-primary target="_blank"}

:::

## Задача: менять способ записи сообщений

:::: {.columns}
::: {.column width="50%"}

```{.cpp filename="logging-task-console.cpp" code-line-numbers="11-14"}
{{< include ../examples/10-polymorphism/logging-task-console.cpp >}}
```

:::
::: {.column width="50%"}

```{.cpp filename="logging-task-file.cpp" code-line-numbers="14-17"}
{{< include ../examples/10-polymorphism/logging-task-file.cpp >}}
```

:::
::::

## Полиморфизм

**Полиморфизм** — возможность использовать одну и ту же операцию или программную конструкцию для значений разных типов.

В C++ встречаются разные формы полиморфизма:

- **Ad hoc:** одно имя объединяет разные реализации — перегрузка функций и операторов.
- **Параметрический:** алгоритм или тип задаётся через параметры типов — шаблоны.
- **Подтипов:** значения производных типов используются через интерфейс базового типа.

Далее рассматриваем **полиморфизм подтипов**: виртуальный вызов через общий базовый тип позволяет выбрать реализацию конкретного логгера.

## Раннее и позднее связывание

**Связывание вызова** — выбор конкретной реализации функции, которая будет выполнена.

### Раннее (статическое) связывание

- Вызываемая функция определяется **при компиляции**, по объявлениям, доступным в месте вызова.
- Во время выполнения этот выбор не меняется: одноимённый метод наследника сам по себе не перенаправляет вызов.
- Так работают прямые вызовы обычных функций и невиртуальных методов.

### Позднее (динамическое) связывание

- Конкретная реализация выбирается **во время выполнения**, в зависимости от объекта, для которого вызван метод.
- В C++ это обеспечивает `virtual`: вызов через ссылку или указатель на базовый класс может обратиться к переопределению в производном классе.
- Один и тот же код вызова может выполнять разные реализации — например, записывать сообщение в консоль или в файл.

## Без virtual: раннее связывание

```{.cpp filename="static-binding.cpp" code-line-numbers="4|8|11-13"}
{{< include ../examples/10-polymorphism/static-binding.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-static-binding]{aria-label="Open in Compiler Explorer"}

Одноимённый метод наследника скрывает метод базового класса; динамического выбора здесь нет.

## С virtual: позднее связывание

```{.cpp filename="virtual-dispatch.cpp" code-line-numbers="4|8|11-13"}
{{< include ../examples/10-polymorphism/virtual-dispatch.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-virtual-dispatch]{aria-label="Open in Compiler Explorer"}

Изменились только `virtual` и `override`. Теперь оба вызова выводят `ConsoleLogger`: `report` использует реализацию динамического типа.


## Базовая реализация Logger

:::: {.columns}
::: {.column width="54%"}

```{.cpp filename="logger.hpp" code-line-numbers="7-10"}
{{< include ../examples/10-polymorphism/logger.hpp >}}
```

:::
::: {.column width="46%"}

```{.cpp filename="virtual-console-logger.hpp" code-line-numbers="6-8"}
{{< include ../examples/10-polymorphism/virtual-console-logger.hpp >}}
```

:::
::::

Теперь `log(message)` принимает сообщение. `std::string_view` — представление строки без владения; логгер использует его только во время вызова.

`Logger` — конкретный класс с реализациями по умолчанию. `ConsoleLogger` переопределяет только `log`, а `flush` наследует без изменений. Назначение виртуального деструктора разберём далее.

## Виртуальная функция: запись в файл

:::: {.columns}
::: {.column width="55%"}

```{.cpp filename="virtual-file-logger.hpp" code-line-numbers="7|8-11|14"}
{{< include ../examples/10-polymorphism/virtual-file-logger.hpp >}}
```

:::
::: {.column width="45%"}

```{.cpp filename="virtual-file-logger.cpp" code-line-numbers="4-8"}
{{< include ../examples/10-polymorphism/virtual-file-logger.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-virtual-file-logger]{aria-label="Open in Compiler Explorer"}

:::
::::

`FileLogger` переопределяет оба метода: `log` записывает сообщение, `flush` сбрасывает буфер потока. Файл открывается один раз и закрывается деструктором `stream_`.

`mutable` разрешает менять состояние потока в методах с `const`.

## Одна функция — два способа записи

:::: {.columns}
::: {.column width="48%"}

```{.cpp filename="virtual-logging-process.hpp" code-line-numbers="4-7"}
{{< include ../examples/10-polymorphism/virtual-logging-process.hpp >}}
```

:::
::: {.column width="52%"}

```{.cpp filename="virtual-logging-client.cpp" code-line-numbers="6-9"}
{{< include ../examples/10-polymorphism/virtual-logging-client.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-virtual-logging-client]{aria-label="Open in Compiler Explorer"}

:::
::::

![](../assets/10-polymorphism/logger-interface.svg){width="950" fig-alt="process вызывает методы через Logger; ConsoleLogger пишет в консоль, FileLogger — в process.log"}

`process` знает только `Logger`. Новый логгер можно добавить, не меняя эту функцию.

## Таблица виртуальных функций

![](../assets/10-polymorphism/virtual-dispatch.svg){width="1150" fig-alt="Объект по адресу 0x1000 хранит vptr 0x4000; таблица содержит адреса log 0x8000 и flush 0x9000. Адреса условны"}

- `vptr` хранит адрес таблицы; запись таблицы — адрес кода соответствующего метода.
- Таблица общая для объектов соответствующего класса; каждый объект хранит указатель на неё.
- Это упрощённая модель. Стандарт C++ задаёт поведение; устройство таблицы и расположение полей зависят от реализации.

## Таблицы базового класса и наследников

![](../assets/10-polymorphism/vtable-tables.svg){width="1150" fig-alt="Таблицы Logger, ConsoleLogger и FileLogger: ConsoleLogger наследует Logger::flush, FileLogger переопределяет и log, и flush"}

- В этой иерархии слот `log` занимает одну позицию во всех таблицах, слот `flush` — другую.
- `ConsoleLogger` заменяет только адрес `log`; в слоте `flush` остаётся `Logger::flush`.
- `FileLogger` заменяет обе реализации. Код `process` использует те же слоты для любого логгера.

## vptr и размер объекта

:::: {.columns}
::: {.column width="60%"}

```{.cpp filename="vptr-size.cpp" code-line-numbers="3-11"}
{{< include ../examples/10-polymorphism/vptr-size.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-vptr-size]{aria-label="Open in Compiler Explorer"}

:::
::: {.column width="40%"}

Пример вывода Clang на macOS, arm64:

```text
Plain: 4
Polymorphic: 16
```

В этой сборке: 8 байт `vptr` + 4 байта `int` + 4 байта выравнивания.

Поля одинаковы, но виртуальный метод меняет устройство объекта. Точные размеры зависят от реализации и платформы.

:::
::::

## override: проверка сигнатуры

```{.cpp filename="override-error.cpp" code-line-numbers="5"}
{{< include ../examples/10-polymorphism/override-error.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-override-error]{aria-label="Open in Compiler Explorer"}

**Не компилируется:** у `Logger::log(message)` есть `const`, а у метода наследника его нет. Без `override` это был бы другой метод, скрывающий `Logger::log`.

При переопределении должны соответствовать параметры, `const` и ref-квалификаторы. Повторять `virtual` в наследнике не требуется.

## Аргументы по умолчанию не виртуальны

:::: {.columns}
::: {.column width="60%"}

```{.cpp filename="virtual-default-arguments.cpp" code-line-numbers="4,9|17|18"}
{{< include ../examples/10-polymorphism/virtual-default-arguments.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-virtual-default-arguments]{aria-label="Open in Compiler Explorer"}

:::
::: {.column width="40%"}

`reference.print()` → `Derived: 1`

`object.print()` → `Derived: 2`

Реализация выбирается по **динамическому типу**, значение аргумента — по **статическому типу** выражения.

В обоих вызовах объект — `Derived`, но тип `reference` — `const Base&`: для него подставляется `1` из `Base`.

:::
::::

Не задавайте разные аргументы по умолчанию в виртуальной функции и её переопределении.

## final: запрет переопределения

```{.cpp filename="final-method-error.cpp" code-line-numbers="|3|8|13"}
{{< include ../examples/10-polymorphism/final-method-error.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-final-method-error]{aria-label="Open in Compiler Explorer"}

- `virtual` в `Logger` делает `log` виртуальным во всей иерархии. Повторять это слово в наследниках не нужно.
- `override` проверяет, что метод переопределяет виртуальный метод базы; `final` запрещает дальнейшее переопределение.
- **Не компилируется:** `ModernLogger::log` пытается переопределить `ConsoleLogger::log`, помеченный `final`.

Наследоваться от `ConsoleLogger` можно; заменять его `log` — нельзя.

## Виртуальный деструктор

**Для полиморфного базового класса публичный деструктор делают виртуальным.** Другие виртуальные методы не делают деструктор виртуальным автоматически.

:::: {.columns}
::: {.column width="60%"}

```{.cpp filename="virtual-destructor.cpp" code-line-numbers="14|15"}
{{< include ../examples/10-polymorphism/virtual-destructor.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-virtual-destructor]{aria-label="Open in Compiler Explorer"}

:::
::: {.column width="40%"}

`new Derived` →

```text
Base
Derived
```

`delete object` через `Base*` →

```text
~Derived
~Base
```

Если убрать `virtual` у `~Base`, такое удаление вызовет **неопределённое поведение**.

:::
::::

## Защищённый невиртуальный деструктор

Через базовый интерфейс разрешаем **пользоваться объектом**, но запрещаем **удалять его**.

:::: {.columns}
::: {.column width="53%"}

```{.cpp filename="protected-destructor.hpp" code-line-numbers="6-8"}
{{< include ../examples/10-polymorphism/protected-destructor.hpp >}}
```

:::
::: {.column width="47%"}

Вызов через `Base&` разрешён:

```{.cpp filename="protected-destructor-use.cpp"}
{{< include ../examples/10-polymorphism/protected-destructor-use.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-protected-destructor-use]{aria-label="Open in Compiler Explorer"}

Удаление через `Base*` запрещено:

```{.cpp filename="protected-destructor-error.cpp"}
{{< include ../examples/10-polymorphism/protected-destructor-error.cpp >}}
```

**Не компилируется:** внешний код не имеет доступа к `Base::~Base()`.

:::
::::

Локальный `Derived object` уничтожается нормально: его деструктор имеет доступ к защищённому деструктору базы. Если нужно разрешить `delete` через `Base*`, выбирают **public virtual**.

## Срезка и виртуальные вызовы

```{.cpp filename="slicing.cpp" code-line-numbers="9-11|13-15|19-20"}
{{< include ../examples/10-polymorphism/slicing.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-slicing]{aria-label="Open in Compiler Explorer"}

- `report_value` получает отдельный объект **Logger**: часть наследника срезана, вызов идёт в `Logger::log()`.
- `report_reference` обращается к исходному **DetailedLogger**, поэтому вызывается его переопределение.

`virtual` не отменяет копирование и срезку при передаче по значению.

## Защита от срезки

:::: {.columns}
::: {.column width="57%"}

```{.cpp filename="noncopyable-logger.hpp" code-line-numbers="7-10"}
{{< include ../examples/10-polymorphism/noncopyable-logger.hpp >}}
```

:::
::: {.column width="43%"}

```{.cpp filename="slicing-copy-error.cpp" code-line-numbers="3,9"}
{{< include ../examples/10-polymorphism/slicing-copy-error.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-slicing-copy-error]{aria-label="Open in Compiler Explorer"}

**Не компилируется:** передача по значению требует удалённого конструктора копирования `Logger`.

:::
::::

У полиморфного базового класса запрещаем **публичное копирование и перемещение**, включая присваивание. Передача по `const Logger&` продолжает работать.

Если наследникам нужно копировать базовую часть, операции можно сделать **protected** и `= default`. Для копирования целого полиморфного объекта далее используем `clone()`.

## Абстрактный класс

:::: {.columns}
::: {.column width="55%"}

```{.cpp filename="abstract-logger.hpp"}
{{< include ../examples/10-polymorphism/abstract-logger.hpp >}}
```

:::
::: {.column width="45%"}

```{.cpp filename="abstract-error.cpp"}
{{< include ../examples/10-polymorphism/abstract-error.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-abstract-error]{aria-label="Open in Compiler Explorer"}

**Не компилируется:** нельзя создать объект абстрактного `ILogger`.

:::
::::

`= 0` объявляет **чисто виртуальную функцию**. Класс остаётся абстрактным, пока хотя бы одна такая функция не получила конкретного переопределения.

До этого `Logger::log(message)` имел реализацию по умолчанию. Теперь `ILogger` задаёт обязательную операцию `log(message)` для следующих примеров. В этой версии интерфейса оставляем одну операцию; файловый логгер сбрасывает буфер после каждой записи.

## Реализация абстрактного интерфейса

:::: {.columns}
::: {.column width="52%"}

```{.cpp filename="console-logger.hpp"}
{{< include ../examples/10-polymorphism/console-logger.hpp >}}
```

:::
::: {.column width="48%"}

```{.cpp filename="abstract-use.cpp"}
{{< include ../examples/10-polymorphism/abstract-use.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-abstract-use]{aria-label="Open in Compiler Explorer"}

:::
::::

`ConsoleLogger` реализует `ILogger::log`, поэтому его объект создать можно. Ссылка `ILogger&` даёт доступ к этому объекту через общий интерфейс.

Далее и консольный, и файловый логгер реализуют один `ILogger`.



## virtual в конструкторе и деструкторе

:::: {.columns}
::: {.column width="62%"}

```{.cpp filename="constructor-dispatch.cpp" code-line-numbers="4|15|5"}
{{< include ../examples/10-polymorphism/constructor-dispatch.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-constructor-dispatch]{aria-label="Open in Compiler Explorer"}

:::
::: {.column width="38%"}

| Когда | Вывод |
|---|---|
| Конструктор `Base` | `Base` |
| Вызов у готового `Derived` | `Derived` |
| Деструктор `Base` | `Base` |

В конструкторе `Base` производная часть ещё не инициализирована; в его деструкторе — уже разрушена. Поэтому вызывается реализация `Base`.

:::
::::

**Если вызываемая функция в базе чисто виртуальная (`= 0`), такой виртуальный вызов — неопределённое поведение.** Переопределение в `Derived` не помогает.

## Другая реализация: FileLogger

```{.cpp filename="file-logger.hpp"}
{{< include ../examples/10-polymorphism/file-logger.hpp >}}
```

`std::ofstream` закрывает файл в деструкторе и запрещает копирование. Ручной `close()` для освобождения ресурса здесь не нужен.

## Использование FileLogger

```{.cpp filename="file-logger-use.cpp"}
{{< include ../examples/10-polymorphism/file-logger-use.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-file-logger-use]{aria-label="Open in Compiler Explorer"}

Файл `lecture10.log` создаётся в текущем каталоге. `log` записывает сообщение, а деструктор потока закрывает файл.



## Выбор реализации при запуске

:::: {.columns}
::: {.column width="43%"}

```{.cpp filename="logging-process.hpp"}
{{< include ../examples/10-polymorphism/logging-process.hpp >}}
```

Теперь `process` принимает абстрактный `ILogger&`. Конкретную реализацию выбирает `main`.

:::
::: {.column width="57%"}

```{.cpp filename="runtime-logger-choice.cpp" code-line-numbers="7-12|13-14"}
{{< include ../examples/10-polymorphism/runtime-logger-choice.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-runtime-logger-choice]{aria-label="Open in Compiler Explorer"}

:::
::::

- `./runtime-logger-choice` выводит сообщения в консоль.
- `./runtime-logger-choice file` записывает их в `runtime.log`.

Создаётся только выбранный логгер. `delete logger` вызывает виртуальный деструктор.

Здесь владение ручное: если `process` выбросит исключение, `delete` будет пропущен. Далее передадим владение `std::unique_ptr`.

## Полиморфная коллекция без владения

```{.cpp filename="polymorphic-borrowed.cpp"}
{{< include ../examples/10-polymorphism/polymorphic-borrowed.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-polymorphic-borrowed]{aria-label="Open in Compiler Explorer"}

Оба объекта имеют автоматическое время хранения. Массив содержит указатели и не владеет объектами; они должны жить дольше их использования через массив.

Полиморфизм сам по себе не требует `new`.

## Полиморфная коллекция с ручным владением

```{.cpp filename="polymorphic-manual.cpp" code-line-numbers="6-8|10-12|13-15"}
{{< include ../examples/10-polymorphism/polymorphic-manual.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-polymorphic-manual]{aria-label="Open in Compiler Explorer"}

- Вектор хранит обычные указатели. Каждый созданный через `new` объект удаляем вручную.
- `delete logger` работает через `ILogger*`; виртуальный деструктор уничтожает конкретного наследника.
- Деструктор вектора удалит только сами указатели. Если пропустить цикл с `delete`, объекты останутся в памяти.

## Полиморфная коллекция с unique_ptr

```{.cpp filename="polymorphic-owned.cpp"}
{{< include ../examples/10-polymorphism/polymorphic-owned.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-polymorphic-owned]{aria-label="Open in Compiler Explorer"}

**Самостоятельный вариант того же примера.** `std::unique_ptr` хранит указатель и автоматически удаляет объект при своём уничтожении; отдельный цикл с `delete` не нужен. Умные указатели подробно разберём позже.

Виртуальный деструктор `ILogger` нужен и здесь: удаление происходит через базовый тип.

Здесь элементы — владеющие указатели. Создать объект абстрактного `ILogger` как элемент коллекции нельзя; копирование наследника в объект конкретного базового класса привело бы к срезке.

## Коллекции: указатели и владение

![](../assets/10-polymorphism/collection-ownership.svg){width="1100" fig-alt="Слева массив невладеющих указателей на локальные логгеры, справа вектор unique_ptr, владеющих отдельными объектами"}

Пунктир — **только доступ**, сплошная стрелка — **владение**. В обоих примерах коллекция хранит указатели, а объекты логгеров находятся отдельно.

Это схема связей, а не расположения байтов. Полиморфизм работает в обоих вариантах.

## Копирование полиморфного объекта: clone

:::: {.columns}
::: {.column width="50%"}

```{.cpp filename="cloneable-shape.hpp" code-line-numbers="8,10-15"}
{{< include ../examples/10-polymorphism/cloneable-shape.hpp >}}
```

:::
::: {.column width="50%"}

```{.cpp filename="cloneable-rectangle.hpp" code-line-numbers="10-12"}
{{< include ../examples/10-polymorphism/cloneable-rectangle.hpp >}}
```

:::
::::

`clone()` нужен, когда требуется копирование с сохранением **динамического типа**. `Rectangle` создаёт копию себя и возвращает владение через `std::unique_ptr<Shape>`.

Защищённые операции `Shape` позволяют скопировать базовую часть внутри `Rectangle`, но запрещают присваивание клиентом через `Shape&`.

## clone: независимая копия

```{.cpp filename="polymorphic-clone.cpp" code-line-numbers="6-7,9-11"}
{{< include ../examples/10-polymorphism/polymorphic-clone.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-polymorphic-clone]{aria-label="Open in Compiler Explorer"}

- Вызов через `const Shape&` создал отдельный `Rectangle`.
- Изменение оригинала не меняет площадь копии.
- `std::unique_ptr` владеет копией и автоматически удаляет её.

## Non-Virtual Interface — NVI

:::: {.columns}
::: {.column width="52%"}

```{.cpp filename="non-virtual-interface.hpp"}
{{< include ../examples/10-polymorphism/non-virtual-interface.hpp >}}
```

:::
::: {.column width="48%"}

```{.cpp filename="non-virtual-interface.cpp"}
{{< include ../examples/10-polymorphism/non-virtual-interface.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-non-virtual-interface]{aria-label="Open in Compiler Explorer"}

:::
::::


Публичный невиртуальный `log()` задаёт общий формат сообщения. Закрытая виртуальная `write()` определяет способ записи; `private` не запрещает переопределение.

Клиент использует `log()`, поэтому форматирование выполняется перед вызовом конкретной реализации.

## Virtual Friend Function Idiom

Перегрузку `operator<<` и `friend` подробно разберём в [лекции 11](11-operator-overloading.md).

```{.cpp filename="printable.hpp" code-line-numbers="7-10|14"}
{{< include ../examples/10-polymorphism/printable.hpp >}}
```

Свободная функция не может быть виртуальной. `operator<<` получает доступ через `friend` и вызывает виртуальный метод `print`.

## Полиморфный вывод

```{.cpp filename="virtual-friend.cpp" code-line-numbers="9-11|18-19"}
{{< include ../examples/10-polymorphism/virtual-friend.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-virtual-friend]{aria-label="Open in Compiler Explorer"}

Вывод — `(2, 3)`. Оператор работает с `Printable&`, а формат выбирает конкретный класс `Point`.

## Стоимость виртуальных функций

- В типичной реализации объект содержит дополнительный указатель, а вызов проходит через таблицу.
- Косвенный вызов может затруднять встраивание функции и предсказание переходов.
- Если компилятор определил конкретную реализацию, возможны **девиртуализация** и последующее встраивание.
- В коллекции указателей важны размещение объектов в памяти, локальность данных и порядок обхода.
- Динамическое выделение памяти — отдельное решение; оно не является обязательной ценой `virtual`.

Стоимость зависит от программы, компилятора и оптимизаций. Её проверяют измерениями.

## Ivica Bogosavljevic, **The Hidden Performance Price of C++ Virtual Functions**, CppCon 2022.

:::: {.columns}
::: {.column width="50%"}

### С `virtual`

```{.cpp filename="cppcon-virtual-call.cpp" code-line-numbers="5,12,19"}
{{< include ../examples/10-polymorphism/cppcon-virtual-call.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-cppcon-virtual-call]{aria-label="Open in Compiler Explorer"}

:::
::: {.column width="50%"}

### Без `virtual`

```{.cpp filename="cppcon-nonvirtual-call.cpp" code-line-numbers="5,12,19"}
{{< include ../examples/10-polymorphism/cppcon-nonvirtual-call.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-cppcon-nonvirtual-call]{aria-label="Open in Compiler Explorer"}

:::
::::

[Смотреть доклад ↗](https://www.youtube.com/watch?v=kRdbqjw2WIs){.cppcon-talk-button target="_blank"}  [Открыть презентацию ↗][cppcon-virtual-functions]{.cppcon-slides-button target="_blank"}

## Стоимость virtual: измерение CppCon


Автор сравнил 20 млн виртуальных и невиртуальных вызовов для объектов одного типа:

| Функция | Виртуальный вызов | Невиртуальный вызов |
|---|---:|---:|
| Короткая | 153 мс | 126 мс |
| Длительная | 32 090 мс | 31 848 мс |

У короткой функции разница заметна: 27 мс за 20 млн вызовов. У длительной основное время занимает работа самой функции.

Это результат конкретного эксперимента. Далее — другие причины замедления при работе с полиморфными объектами.

## ООП

| Принцип | Что он даёт |
|---|---|
| Абстракция | Существенные свойства и понятный интерфейс |
| Инкапсуляция | Скрытие реализации и сохранение инвариантов |
| Наследование | Отношение между базовым и производным типами |
| Полиморфизм | Разные реализации общего интерфейса |

Публичное наследование требует совместимого контракта. Виртуальные функции позволяют выбирать поведение через базовый интерфейс.

[godbolt-10-abstract-error]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Cstring_view%3E%0A%0Aclass+ILogger+%7B%0Apublic:%0A++++virtual+void+log(std::string_view+message)+%3D+0%3B%0A++++virtual+~ILogger()+%3D+default%3B%0A%7D%3B%0A%0Aint+main()+%7B%0A++++ILogger+logger%3B++//+%D0%9D%D0%B5%D1%82+%D1%80%D0%B5%D0%B0%D0%BB%D0%B8%D0%B7%D0%B0%D1%86%D0%B8%D0%B8+%D1%87%D0%B8%D1%81%D1%82%D0%BE+%D0%B2%D0%B8%D1%80%D1%82%D1%83%D0%B0%D0%BB%D1%8C%D0%BD%D0%BE%D0%B9+log.%0A%7D%0A'),l:'5'),(h:compiler,i:(compiler:clang2310,filters:(binary:'1',binaryObject:'1',execute:'1'),j:1,lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/abstract-error.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" mode="compiler" -->

[godbolt-10-abstract-use]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Cstring_view%3E%0A%0Aclass+ILogger+%7B%0Apublic:%0A++++virtual+void+log(std::string_view+message)+%3D+0%3B%0A++++virtual+~ILogger()+%3D+default%3B%0A%7D%3B%0A%23include+%3Ciostream%3E%0A%0Aclass+ConsoleLogger+:+public+ILogger+%7B%0Apublic:%0A++++void+log(std::string_view+message)+override+%7B%0A++++++++std::cout+%3C%3C+%22console:+%22+%3C%3C+message+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A%7D%3B%0A%0Aint+main()+%7B%0A++++ConsoleLogger+console%3B%0A++++ILogger%26+logger+%3D+console%3B%0A++++logger.log(%22concrete+implementation%22)%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/abstract-use.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-10-constructor-dispatch]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0Astruct+Base+%7B%0A++++Base()+%7B+identify()%3B+%7D%0A++++virtual+~Base()+%7B+identify()%3B+%7D%0A++++virtual+void+identify()+const+%7B+std::cout+%3C%3C+%22Base%5Cn%22%3B+%7D%0A%7D%3B%0A%0Astruct+Derived+:+Base+%7B%0A++++void+identify()+const+override+%7B+std::cout+%3C%3C+%22Derived%5Cn%22%3B+%7D%0A%7D%3B%0A%0Aint+main()+%7B%0A++++Derived+object%3B%0A++++object.identify()%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/constructor-dispatch.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-10-file-logger-use]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Cstring_view%3E%0A%0Aclass+ILogger+%7B%0Apublic:%0A++++virtual+void+log(std::string_view+message)+%3D+0%3B%0A++++virtual+~ILogger()+%3D+default%3B%0A%7D%3B%0A%23include+%3Cfstream%3E%0A%0Aclass+FileLogger+:+public+ILogger+%7B%0Apublic:%0A++++explicit+FileLogger(const+char*+filename)+:+stream_(filename)+%7B%7D%0A++++void+log(std::string_view+message)+override+%7B%0A++++++++stream_+%3C%3C+message+%3C%3C+!'%5Cn!'%3B%0A++++++++stream_.flush()%3B%0A++++%7D%0A%0Aprivate:%0A++++std::ofstream+stream_%3B%0A%7D%3B%0A%23include+%3Ciostream%3E%0A%23include+%3Cstring%3E%0A%0Aint+main()+%7B%0A++++%7B%0A++++++++FileLogger+file%7B%22lecture10.log%22%7D%3B%0A++++++++ILogger%26+logger+%3D+file%3B%0A++++++++logger.log(%22written+to+file%22)%3B%0A++++%7D%0A++++std::ifstream+input%7B%22lecture10.log%22%7D%3B%0A++++std::string+line%3B%0A++++std::getline(input,+line)%3B%0A++++std::cout+%3C%3C+line+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/file-logger-use.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-10-final-method-error]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'class+Logger+%7B%0Apublic:%0A++++virtual+void+log()+const+%7B%7D%0A%7D%3B%0A%0Aclass+ConsoleLogger+:+public+Logger+%7B%0Apublic:%0A++++void+log()+const+override+final+%7B%7D%0A%7D%3B%0A%0Aclass+ModernLogger+:+public+ConsoleLogger+%7B%0Apublic:%0A++++void+log()+const+override+%7B%7D++//+%D0%9E%D1%88%D0%B8%D0%B1%D0%BA%D0%B0:+ConsoleLogger::log+%E2%80%94+final.%0A%7D%3B%0A'),l:'5'),(h:compiler,i:(compiler:clang2310,filters:(binary:'1',binaryObject:'1',execute:'1'),j:1,lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/final-method-error.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" mode="compiler" -->

[godbolt-10-non-virtual-interface]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Cstring%3E%0A%0Aclass+Logger+%7B%0Apublic:%0A++++void+log(const+std::string%26+message)+%7B%0A++++++++write(%22%5Blog%5D+%22+%2B+message)%3B%0A++++%7D%0A++++virtual+~Logger()+%3D+default%3B%0A%0Aprivate:%0A++++virtual+void+write(const+std::string%26+text)+%3D+0%3B%0A%7D%3B%0A%23include+%3Ciostream%3E%0A%0Aclass+ConsoleLogger+:+public+Logger+%7B%0A++++void+write(const+std::string%26+text)+override+%7B%0A++++++++std::cout+%3C%3C+text+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A%7D%3B%0A%0Aint+main()+%7B%0A++++ConsoleLogger+logger%3B%0A++++logger.log(%22started%22)%3B%0A++++logger.log(%22finished%22)%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/non-virtual-interface.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-10-override-error]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%23include+%3Cstring_view%3E%0A%0Aclass+Logger+%7B%0Apublic:%0A++++virtual+void+log(std::string_view+message)+const+%7B%0A++++++++std::cout+%3C%3C+%22Logger:+%22+%3C%3C+message+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A++++virtual+void+flush()+const+%7B%7D%0A++++virtual+~Logger()+%3D+default%3B%0A%7D%3B%0A%0Aclass+ConsoleLogger+:+public+Logger+%7B%0Apublic:%0A++++void+log(std::string_view+message)+override+%7B%0A++++++++std::cout+%3C%3C+message+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A%7D%3B%0A'),l:'5'),(h:compiler,i:(compiler:clang2310,filters:(binary:'1',binaryObject:'1',execute:'1'),j:1,lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/override-error.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" mode="compiler" -->

[godbolt-10-polymorphic-borrowed]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Cstring_view%3E%0A%0Aclass+ILogger+%7B%0Apublic:%0A++++virtual+void+log(std::string_view+message)+%3D+0%3B%0A++++virtual+~ILogger()+%3D+default%3B%0A%7D%3B%0A%23include+%3Ciostream%3E%0A%0Aclass+ConsoleLogger+:+public+ILogger+%7B%0Apublic:%0A++++void+log(std::string_view+message)+override+%7B%0A++++++++std::cout+%3C%3C+%22console:+%22+%3C%3C+message+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A%7D%3B%0A%0A%23include+%3Cfstream%3E%0A%0Aclass+FileLogger+:+public+ILogger+%7B%0Apublic:%0A++++explicit+FileLogger(const+char*+filename)+:+stream_(filename)+%7B%7D%0A++++void+log(std::string_view+message)+override+%7B%0A++++++++stream_+%3C%3C+message+%3C%3C+!'%5Cn!'%3B%0A++++++++stream_.flush()%3B%0A++++%7D%0A%0Aprivate:%0A++++std::ofstream+stream_%3B%0A%7D%3B%0A%0Aint+main()+%7B%0A++++ConsoleLogger+console%3B%0A++++FileLogger+file%7B%22borrowed.log%22%7D%3B%0A++++ILogger*+loggers%5B%5D+%3D+%7B%26console,+%26file%7D%3B%0A%0A++++for+(ILogger*+logger+:+loggers)+%7B%0A++++++++logger-%3Elog(%22ready%22)%3B%0A++++%7D%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/polymorphic-borrowed.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-10-polymorphic-owned]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Cstring_view%3E%0A%0Aclass+ILogger+%7B%0Apublic:%0A++++virtual+void+log(std::string_view+message)+%3D+0%3B%0A++++virtual+~ILogger()+%3D+default%3B%0A%7D%3B%0A%23include+%3Ciostream%3E%0A%0Aclass+ConsoleLogger+:+public+ILogger+%7B%0Apublic:%0A++++void+log(std::string_view+message)+override+%7B%0A++++++++std::cout+%3C%3C+%22console:+%22+%3C%3C+message+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A%7D%3B%0A%0A%23include+%3Cfstream%3E%0A%0Aclass+FileLogger+:+public+ILogger+%7B%0Apublic:%0A++++explicit+FileLogger(const+char*+filename)+:+stream_(filename)+%7B%7D%0A++++void+log(std::string_view+message)+override+%7B%0A++++++++stream_+%3C%3C+message+%3C%3C+!'%5Cn!'%3B%0A++++++++stream_.flush()%3B%0A++++%7D%0A%0Aprivate:%0A++++std::ofstream+stream_%3B%0A%7D%3B%0A%23include+%3Cmemory%3E%0A%23include+%3Cvector%3E%0A%0Aint+main()+%7B%0A++++std::vector%3Cstd::unique_ptr%3CILogger%3E%3E+loggers%3B%0A++++loggers.push_back(std::make_unique%3CConsoleLogger%3E())%3B%0A++++loggers.push_back(std::make_unique%3CFileLogger%3E(%22owned.log%22))%3B%0A%0A++++for+(const+auto%26+logger+:+loggers)+%7B%0A++++++++logger-%3Elog(%22ready%22)%3B%0A++++%7D%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/polymorphic-owned.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-10-slicing]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%23include+%3Cstring_view%3E%0A%0Aclass+Logger+%7B%0Apublic:%0A++++virtual+void+log(std::string_view+message)+const+%7B%0A++++++++std::cout+%3C%3C+%22Logger:+%22+%3C%3C+message+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A++++virtual+void+flush()+const+%7B%7D%0A++++virtual+~Logger()+%3D+default%3B%0A%7D%3B%0A%0Astruct+DetailedLogger+:+Logger+%7B%0A++++void+log(std::string_view+message)+const+override+%7B%0A++++++++std::cout+%3C%3C+%22DetailedLogger:+%22+%3C%3C+message+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A%7D%3B%0A%0Avoid+report_value(Logger+logger)+%7B%0A++++logger.log(%22ready%22)%3B%0A%7D%0A%0Avoid+report_reference(const+Logger%26+logger)+%7B%0A++++logger.log(%22ready%22)%3B%0A%7D%0A%0Aint+main()+%7B%0A++++DetailedLogger+logger%3B%0A++++report_value(logger)%3B%0A++++report_reference(logger)%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/slicing.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-10-static-binding]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0Astruct+Logger+%7B%0A++++void+log()+const+%7B+std::cout+%3C%3C+%22Logger%5Cn%22%3B+%7D%0A%7D%3B%0A%0Astruct+ConsoleLogger+:+Logger+%7B%0A++++void+log()+const+%7B+std::cout+%3C%3C+%22ConsoleLogger%5Cn%22%3B+%7D%0A%7D%3B%0A%0Avoid+report(const+Logger%26+logger)+%7B%0A++++logger.log()%3B%0A%7D%0A%0Aint+main()+%7B%0A++++ConsoleLogger+logger%3B%0A++++logger.log()%3B%0A++++report(logger)%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/static-binding.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-10-virtual-destructor]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0Astruct+Base+%7B%0A++++Base()+%7B+std::cout+%3C%3C+%22Base%5Cn%22%3B+%7D%0A++++virtual+~Base()+%7B+std::cout+%3C%3C+%22~Base%5Cn%22%3B+%7D%0A%7D%3B%0A%0Astruct+Derived+:+Base+%7B%0A++++Derived()+%7B+std::cout+%3C%3C+%22Derived%5Cn%22%3B+%7D%0A++++~Derived()+override+%7B+std::cout+%3C%3C+%22~Derived%5Cn%22%3B+%7D%0A%7D%3B%0A%0Aint+main()+%7B%0A++++Base*+object+%3D+new+Derived%3B%0A++++delete+object%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/virtual-destructor.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-10-virtual-dispatch]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0Astruct+Logger+%7B%0A++++virtual+void+log()+const+%7B+std::cout+%3C%3C+%22Logger%5Cn%22%3B+%7D%0A%7D%3B%0A%0Astruct+ConsoleLogger+:+Logger+%7B%0A++++void+log()+const+override+%7B+std::cout+%3C%3C+%22ConsoleLogger%5Cn%22%3B+%7D%0A%7D%3B%0A%0Avoid+report(const+Logger%26+logger)+%7B%0A++++logger.log()%3B%0A%7D%0A%0Aint+main()+%7B%0A++++ConsoleLogger+logger%3B%0A++++logger.log()%3B%0A++++report(logger)%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/virtual-dispatch.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-10-virtual-friend]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Costream%3E%0A%0Aclass+Printable+%7B%0Apublic:%0A++++virtual+~Printable()+%3D+default%3B%0A++++friend+std::ostream%26+operator%3C%3C(std::ostream%26+stream,%0A++++++++++++++++++++++++++++++++++++const+Printable%26+value)+%7B%0A++++++++value.print(stream)%3B%0A++++++++return+stream%3B%0A++++%7D%0A%0Aprivate:%0A++++virtual+void+print(std::ostream%26+stream)+const+%3D+0%3B%0A%7D%3B%0A%23include+%3Ciostream%3E%0A%0Aclass+Point+:+public+Printable+%7B%0Apublic:%0A++++Point(int+x,+int+y)+:+x_(x),+y_(y)+%7B%7D%0A%0Aprivate:%0A++++void+print(std::ostream%26+stream)+const+override+%7B%0A++++++++stream+%3C%3C+!'(!'+%3C%3C+x_+%3C%3C+%22,+%22+%3C%3C+y_+%3C%3C+!')!'%3B%0A++++%7D%0A++++int+x_%3B%0A++++int+y_%3B%0A%7D%3B%0A%0Aint+main()+%7B%0A++++Point+point%7B2,+3%7D%3B%0A++++const+Printable%26+value+%3D+point%3B%0A++++std::cout+%3C%3C+value+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/virtual-friend.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-10-virtual-file-logger]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%23include+%3Cstring_view%3E%0A%0Aclass+Logger+%7B%0Apublic:%0A++++virtual+void+log(std::string_view+message)+const+%7B%0A++++++++std::cout+%3C%3C+%22Logger:+%22+%3C%3C+message+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A++++virtual+void+flush()+const+%7B%7D%0A++++virtual+~Logger()+%3D+default%3B%0A%7D%3B%0A%23include+%3Cfstream%3E%0A%0Aclass+FileLogger+:+public+Logger+%7B%0Apublic:%0A++++explicit+FileLogger(const+char*+filename)+:+stream_(filename)+%7B%7D%0A++++void+log(std::string_view+message)+const+override+%7B%0A++++++++stream_+%3C%3C+message+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A++++void+flush()+const+override+%7B+stream_.flush()%3B+%7D%0A%0Aprivate:%0A++++mutable+std::ofstream+stream_%3B%0A%7D%3B%0A%0Aint+main()+%7B%0A++++FileLogger+file%7B%22dispatch.log%22%7D%3B%0A++++const+Logger%26+logger+%3D+file%3B%0A++++logger.log(%22started%22)%3B%0A++++logger.log(%22finished%22)%3B%0A++++logger.flush()%3B%0A%0A++++std::ifstream+input%7B%22dispatch.log%22%7D%3B%0A++++std::cout+%3C%3C+input.rdbuf()%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/virtual-file-logger.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-10-virtual-default-arguments]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0Astruct+Base+%7B%0A++++virtual+void+print(int+value+%3D+1)+const+%7B%0A++++++++std::cout+%3C%3C+%22Base:+%22+%3C%3C+value+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A%7D%3B%0Astruct+Derived+:+Base+%7B%0A++++void+print(int+value+%3D+2)+const+override+%7B%0A++++++++std::cout+%3C%3C+%22Derived:+%22+%3C%3C+value+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A%7D%3B%0A%0Aint+main()+%7B%0A++++Derived+object%3B%0A++++const+Base%26+reference+%3D+object%3B%0A++++reference.print()%3B%0A++++object.print()%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/virtual-default-arguments.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-10-protected-destructor-use]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0Aclass+Base+%7B%0Apublic:%0A++++virtual+void+identify()+const+%7B+std::cout+%3C%3C+%22Base%5Cn%22%3B+%7D%0Aprotected:%0A++++~Base()+%3D+default%3B%0A%7D%3B%0A%0Aclass+Derived+:+public+Base+%7B%0Apublic:%0A++++void+identify()+const+override+%7B+std::cout+%3C%3C+%22Derived%5Cn%22%3B+%7D%0A%7D%3B%0A%0Aint+main()+%7B%0A++++Derived+object%3B%0A++++const+Base%26+reference+%3D+object%3B%0A++++reference.identify()%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/protected-destructor-use.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-10-slicing-copy-error]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0Aclass+Logger+%7B%0Apublic:%0A++++Logger()+%3D+default%3B%0A++++Logger(const+Logger%26)+%3D+delete%3B%0A++++Logger%26+operator%3D(const+Logger%26)+%3D+delete%3B%0A++++Logger(Logger%26%26)+%3D+delete%3B%0A++++Logger%26+operator%3D(Logger%26%26)+%3D+delete%3B%0A++++virtual+~Logger()+%3D+default%3B%0A++++virtual+void+log()+const+%7B+std::cout+%3C%3C+%22Logger%5Cn%22%3B+%7D%0A%7D%3B%0A%0Astruct+DetailedLogger+:+Logger+%7B%0A++++void+log()+const+override+%7B+std::cout+%3C%3C+%22DetailedLogger%5Cn%22%3B+%7D%0A%7D%3B%0A%0Avoid+report(Logger+logger)+%7B%0A++++logger.log()%3B%0A%7D%0A%0Aint+main()+%7B%0A++++DetailedLogger+logger%3B%0A++++report(logger)%3B%0A%7D%0A'),l:'5'),(h:compiler,i:(compiler:clang2310,filters:(binary:'1',binaryObject:'1',execute:'1'),j:1,lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/slicing-copy-error.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" mode="compiler" -->

[godbolt-10-runtime-logger-choice]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Cstring_view%3E%0A%0Aclass+ILogger+%7B%0Apublic:%0A++++virtual+void+log(std::string_view+message)+%3D+0%3B%0A++++virtual+~ILogger()+%3D+default%3B%0A%7D%3B%0A%23include+%3Ciostream%3E%0A%0Aclass+ConsoleLogger+:+public+ILogger+%7B%0Apublic:%0A++++void+log(std::string_view+message)+override+%7B%0A++++++++std::cout+%3C%3C+%22console:+%22+%3C%3C+message+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A%7D%3B%0A%0A%23include+%3Cfstream%3E%0A%0Aclass+FileLogger+:+public+ILogger+%7B%0Apublic:%0A++++explicit+FileLogger(const+char*+filename)+:+stream_(filename)+%7B%7D%0A++++void+log(std::string_view+message)+override+%7B%0A++++++++stream_+%3C%3C+message+%3C%3C+!'%5Cn!'%3B%0A++++++++stream_.flush()%3B%0A++++%7D%0A%0Aprivate:%0A++++std::ofstream+stream_%3B%0A%7D%3B%0A%0A%0Ainline+void+process(ILogger%26+logger)+%7B%0A++++logger.log(%22started%22)%3B%0A++++logger.log(%22finished%22)%3B%0A%7D%0A%23include+%3Cstring_view%3E%0A%0Aint+main(int+argc,+char*+argv%5B%5D)+%7B%0A++++ILogger*+logger+%3D+nullptr%3B%0A++++if+(argc+%3E+1+%26%26+std::string_view(argv%5B1%5D)+%3D%3D+%22file%22)+%7B%0A++++++++logger+%3D+new+FileLogger%7B%22runtime.log%22%7D%3B%0A++++%7D+else+%7B%0A++++++++logger+%3D+new+ConsoleLogger%3B%0A++++%7D%0A++++process(*logger)%3B%0A++++delete+logger%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/runtime-logger-choice.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-10-polymorphic-clone]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Cmemory%3E%0A%0Aclass+Shape+%7B%0Apublic:%0A++++virtual+~Shape()+%3D+default%3B%0A++++virtual+int+area()+const+%3D+0%3B%0A++++virtual+std::unique_ptr%3CShape%3E+clone()+const+%3D+0%3B%0A%0Aprotected:%0A++++Shape()+%3D+default%3B%0A++++Shape(const+Shape%26)+%3D+default%3B%0A++++Shape%26+operator%3D(const+Shape%26)+%3D+default%3B%0A++++Shape(Shape%26%26)+%3D+default%3B%0A++++Shape%26+operator%3D(Shape%26%26)+%3D+default%3B%0A%7D%3B%0A%0Aclass+Rectangle+final+:+public+Shape+%7B%0Apublic:%0A++++Rectangle(int+width,+int+height)%0A++++++++:+width_(width),+height_(height)+%7B%7D%0A++++int+area()+const+override+%7B+return+width_+*+height_%3B+%7D%0A++++void+set_width(int+width)+%7B+width_+%3D+width%3B+%7D%0A++++std::unique_ptr%3CShape%3E+clone()+const+override+%7B%0A++++++++return+std::make_unique%3CRectangle%3E(*this)%3B%0A++++%7D%0A%0Aprivate:%0A++++int+width_%3B%0A++++int+height_%3B%0A%7D%3B%0A%23include+%3Ciostream%3E%0A%0Aint+main()+%7B%0A++++Rectangle+original%7B2,+3%7D%3B%0A++++const+Shape%26+shape+%3D+original%3B%0A++++auto+copy+%3D+shape.clone()%3B%0A%0A++++original.set_width(10)%3B%0A++++std::cout+%3C%3C+original.area()+%3C%3C+!'+!'+%3C%3C+copy-%3Earea()+%3C%3C+!'%5Cn!'%3B%0A++++std::cout+%3C%3C+std::boolalpha+%3C%3C+(%26shape+!!%3D+copy.get())+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/polymorphic-clone.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-10-virtual-logging-client]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%23include+%3Cstring_view%3E%0A%0Aclass+Logger+%7B%0Apublic:%0A++++virtual+void+log(std::string_view+message)+const+%7B%0A++++++++std::cout+%3C%3C+%22Logger:+%22+%3C%3C+message+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A++++virtual+void+flush()+const+%7B%7D%0A++++virtual+~Logger()+%3D+default%3B%0A%7D%3B%0A%0Aclass+ConsoleLogger+:+public+Logger+%7B%0Apublic:%0A++++void+log(std::string_view+message)+const+override+%7B%0A++++++++std::cout+%3C%3C+%22console:+%22+%3C%3C+message+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A%7D%3B%0A%0A%23include+%3Cfstream%3E%0A%0Aclass+FileLogger+:+public+Logger+%7B%0Apublic:%0A++++explicit+FileLogger(const+char*+filename)+:+stream_(filename)+%7B%7D%0A++++void+log(std::string_view+message)+const+override+%7B%0A++++++++stream_+%3C%3C+message+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A++++void+flush()+const+override+%7B+stream_.flush()%3B+%7D%0A%0Aprivate:%0A++++mutable+std::ofstream+stream_%3B%0A%7D%3B%0A%0A%0Ainline+void+process(const+Logger%26+logger)+%7B%0A++++logger.log(%22started%22)%3B%0A++++logger.log(%22finished%22)%3B%0A++++logger.flush()%3B%0A%7D%0A%0Aint+main()+%7B%0A++++ConsoleLogger+console%3B%0A++++FileLogger+file%7B%22process.log%22%7D%3B%0A++++process(console)%3B%0A++++process(file)%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/virtual-logging-client.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-10-vptr-size]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0Astruct+Plain+%7B%0A++++int+value+%3D+0%3B%0A++++int+get()+const+%7B+return+value%3B+%7D%0A%7D%3B%0A%0Astruct+Polymorphic+%7B%0A++++int+value+%3D+0%3B%0A++++virtual+int+get()+const+%7B+return+value%3B+%7D%0A%7D%3B%0A%0Aint+main()+%7B%0A++++std::cout+%3C%3C+%22Plain:+%22+%3C%3C+sizeof(Plain)+%3C%3C+!'%5Cn!'%3B%0A++++std::cout+%3C%3C+%22Polymorphic:+%22+%3C%3C+sizeof(Polymorphic)+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/vptr-size.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-10-polymorphic-manual]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Cstring_view%3E%0A%0Aclass+ILogger+%7B%0Apublic:%0A++++virtual+void+log(std::string_view+message)+%3D+0%3B%0A++++virtual+~ILogger()+%3D+default%3B%0A%7D%3B%0A%23include+%3Ciostream%3E%0A%0Aclass+ConsoleLogger+:+public+ILogger+%7B%0Apublic:%0A++++void+log(std::string_view+message)+override+%7B%0A++++++++std::cout+%3C%3C+%22console:+%22+%3C%3C+message+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A%7D%3B%0A%0A%23include+%3Cfstream%3E%0A%0Aclass+FileLogger+:+public+ILogger+%7B%0Apublic:%0A++++explicit+FileLogger(const+char*+filename)+:+stream_(filename)+%7B%7D%0A++++void+log(std::string_view+message)+override+%7B%0A++++++++stream_+%3C%3C+message+%3C%3C+!'%5Cn!'%3B%0A++++++++stream_.flush()%3B%0A++++%7D%0A%0Aprivate:%0A++++std::ofstream+stream_%3B%0A%7D%3B%0A%23include+%3Cvector%3E%0A%0Aint+main()+%7B%0A++++std::vector%3CILogger*%3E+loggers%3B%0A++++loggers.push_back(new+ConsoleLogger)%3B%0A++++loggers.push_back(new+FileLogger%7B%22manual.log%22%7D)%3B%0A%0A++++for+(ILogger*+logger+:+loggers)+%7B%0A++++++++logger-%3Elog(%22ready%22)%3B%0A++++%7D%0A++++for+(ILogger*+logger+:+loggers)+%7B%0A++++++++delete+logger%3B%0A++++%7D%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/polymorphic-manual.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[cppcon-virtual-functions]: https://github.com/CppCon/CppCon2022/blob/main/Presentations/CppCon-The-Hidden-Performance-Price-of-Virtual-Functions.pdf

[godbolt-10-cppcon-virtual-call]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0Astruct+Object+%7B%0A++++explicit+Object(unsigned+id)+:+id(id)+%7B%7D%0A++++virtual+unsigned+get_id3()+const+%7B+return+id+%2B+3%3B+%7D%0A++++virtual+~Object()+%3D+default%3B%0A++++unsigned+id%3B%0A%7D%3B%0A%0Astruct+Item+:+Object+%7B%0A++++explicit+Item(unsigned+id)+:+Object(id)+%7B%7D%0A++++unsigned+get_id3()+const+override+%7B+return+id+%2B+3%3B+%7D%0A%7D%3B%0A%0Aint+main()+%7B%0A++++Item+first%7B1%7D,+second%7B3%7D%3B%0A++++const+Object*+objects%5B%5D%7B%26first,+%26second%7D%3B%0A++++unsigned+sum+%3D+0%3B%0A++++for+(const+Object*+object+:+objects)+sum+%2B%3D+object-%3Eget_id3()%3B%0A++++std::cout+%3C%3C+sum+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/cppcon-virtual-call.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-10-cppcon-nonvirtual-call]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0Astruct+Object+%7B%0A++++explicit+Object(unsigned+id)+:+id(id)+%7B%7D%0A++++unsigned+get_id3()+const+%7B+return+id+%2B+3%3B+%7D%0A++++~Object()+%3D+default%3B%0A++++unsigned+id%3B%0A%7D%3B%0A%0Astruct+Item+:+Object+%7B%0A++++explicit+Item(unsigned+id)+:+Object(id)+%7B%7D%0A++++unsigned+get_id3()+const+%7B+return+id+%2B+3%3B+%7D%0A%7D%3B%0A%0Aint+main()+%7B%0A++++Item+first%7B1%7D,+second%7B3%7D%3B%0A++++const+Object*+objects%5B%5D%7B%26first,+%26second%7D%3B%0A++++unsigned+sum+%3D+0%3B%0A++++for+(const+Object*+object+:+objects)+sum+%2B%3D+object-%3Eget_id3()%3B%0A++++std::cout+%3C%3C+sum+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/cppcon-nonvirtual-call.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->
