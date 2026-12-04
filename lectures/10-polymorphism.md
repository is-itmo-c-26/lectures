---
title: "Лекция 10. Полиморфизм"
---

::: {.content-visible unless-format="revealjs"}

[Открыть слайды](../slides/lectures/10-polymorphism.html){.btn .btn-outline-primary target="_blank"}

:::

## План лекции

- Полиморфизм: раннее и позднее связывание, `virtual`
- Логгеры: один интерфейс — разные реализации
- Таблица виртуальных функций и её цена
- Как устроено виртуальное наследование
- `override`, `final` и аргументы по умолчанию
- Абстрактные классы, коллекции объектов, виртуальный деструктор
- Виртуальные вызовы в конструкторе и деструкторе
- Идиомы NVI и virtual friend
- ООП: итоги

## Полиморфизм

**Полиморфизм** — свойство системы, позволяющее использовать объекты с одинаковым интерфейсом без информации об их типе и внутреннем устройстве.^[Другое распространённое определение: полиморфизм — способность кода одинаково работать с объектами разных типов. Код один и тот же, а поведение определяет тип объекта.]

- **Статический** полиморфизм: нужная функция выбирается при компиляции. Пример — перегрузка функций, позже — [шаблоны]{.not-yet}.
- **Динамический** полиморфизм: нужная функция выбирается во время выполнения по настоящему типу объекта. В C++ для этого есть **виртуальные функции**.

## Раннее связывание {.compact-code}

:::: {.columns}

::: {.column width="67%"}

```{.cpp filename="static-binding.cpp"}
{{< include ../examples/10-polymorphism/static-binding.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-static-binding]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="33%" .fragment}

```
circle
shape
```

`PrintName` получает `const Shape&` и вызывает `Shape::Name`, хотя передан круг. Функция выбрана по типу выражения при компиляции — это **раннее (статическое) связывание**.

:::

::::

## Позднее связывание: `virtual` {.compact-code}

:::: {.columns}

::: {.column width="67%"}

```{.cpp filename="dynamic-binding.cpp"}
{{< include ../examples/10-polymorphism/dynamic-binding.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-dynamic-binding]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="33%" .fragment}

```
circle
circle
```

`virtual` откладывает выбор до вызова: работает версия класса, объект которого на самом деле лежит по ссылке. Это **позднее (динамическое) связывание**.

`override` отмечает функцию, которая замещает виртуальную функцию базы.

:::

::::

## Тип известен только при запуске {.compact-code}

:::: {.columns}

::: {.column width="62%"}

```{.cpp filename="runtime-choice.cpp"}
{{< include ../examples/10-polymorphism/runtime-choice.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-runtime-choice]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="38%" .fragment}

```
$ ./runtime-choice
square
$ ./runtime-choice
circle
```

Какой объект окажется по указателю, решается только при запуске. Компилятор не может выбрать функцию заранее: `shape->Name()` идёт через таблицу и вызывает версию настоящего объекта.

:::

::::

::: {.notes}
`Shape`, `Circle` и `Square` лежат в `named-shapes.hpp` и устроены как на прошлом слайде. `std::random_device` выбран вместо `rand()`: без `srand` функция `rand()` при каждом запуске даёт одну и ту же последовательность.
:::

## Раннее и позднее связывание

![](../assets/10-polymorphism/binding.png){height=470 fig-alt="Слева: вызов shape.Name() сразу идёт в Shape::Name. Справа: вызов идёт через vptr объекта Circle и таблицу vtable Circle в Circle::Name."}

Обычная функция вызывается по адресу, известному компилятору. Виртуальная — по адресу из таблицы объекта, найденному во время выполнения.

## Полиморфизм работает через ссылки и указатели {.compact-code}

:::: {.columns}

::: {.column width="67%"}

```{.cpp filename="slicing-virtual.cpp"}
{{< include ../examples/10-polymorphism/slicing-virtual.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-slicing-virtual]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="33%" .fragment}

```
circle
shape
```

`copy` — новый объект `Shape`, его vptr указывает на таблицу `Shape`. Срезка теряет не только поля наследника, но и его поведение.

:::

::::

## Логгер

```{.cpp filename="logger.hpp"}
{{< include ../examples/10-polymorphism/logger.hpp >}}
```

Программа пишет журнал, а куда именно — решает реализация. У `Logger` две виртуальные функции: `Log` пишет сообщение, `Flush` сбрасывает буфер. По умолчанию обе ничего не делают. `ConsoleLogger` замещает только `Log`.

::: {.notes}
Имя параметра в `Logger::Log` закомментировано: параметр не используется, и без имени компилятор об этом не предупреждает.
:::

## `FileLogger`

```{.cpp filename="file-logger.hpp"}
{{< include ../examples/10-polymorphism/file-logger.hpp >}}
```

`FileLogger` замещает обе функции. `std::ofstream` — поток вывода в файл: пишется в него так же, как в `std::cout`. Он сам закрывает файл в деструкторе и запрещает копирование, поэтому `FileLogger` не нужны свой деструктор и копирование — правило нуля.

## Одна функция для всех логгеров {.compact-code}

:::: {.columns}

::: {.column width="60%"}

```{.cpp filename="report.cpp"}
{{< include ../examples/10-polymorphism/report.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-report]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="40%" .fragment}

```
report is ready
```

Вторая строка ушла в файл `log.txt`.

:::

::::

## Один интерфейс — разные реализации

![](../assets/10-polymorphism/logger-interface.png){height=480 fig-alt="Report обращается к кнопкам Log и Flush интерфейса Logger. Внутри две реализации: ConsoleLogger пишет в консоль, FileLogger — в файл log.txt."}

`Report` ничего не знает о конкретных логгерах. Новый вид логгера можно добавить, не меняя `Report`.

## Таблица виртуальных функций

- Для каждого класса с виртуальными функциями компилятор строит **таблицу виртуальных функций** (vtable) — адреса версий функций этого класса.
- Каждый объект такого класса хранит скрытый указатель на таблицу своего класса — **vptr**.
- Вызов виртуальной функции — вызов по адресу из таблицы. `logger.Log(message)` превращается примерно в `logger.vptr->Log(&logger, message)`.
- Стандарт не описывает этот механизм, но так делают все распространённые компиляторы.

## Таблицы классов

![](../assets/10-polymorphism/vtable-tables.svg){width=1150 fig-alt="Таблицы Logger, ConsoleLogger и FileLogger. В слоте Log у каждого класса своя функция. В слоте Flush у ConsoleLogger адрес Logger::Flush: функция не замещена."}

У функции один и тот же слот во всех таблицах. В слоте замещённой функции лежит адрес версии наследника, в слоте незамещённой — адрес версии базы. Поэтому вызывающему коду не нужен настоящий тип объекта. Слоты деструктора идут после `Flush`, на схеме их нет.

## Виртуальный вызов по шагам

![](../assets/10-polymorphism/virtual-call-steps.svg){width=1150 fig-alt="Вызов logger.Flush(): прочитать vptr из объекта FileLogger, взять адрес из слота Flush в vtable FileLogger, вызвать FileLogger::Flush."}

::: {.fragment}

```
mov  rax, qword ptr [rbx]   ; 1. vptr из объекта (rbx — адрес logger)
mov  rdi, rbx               ;    объект передаётся как this
call qword ptr [rax + 8]    ; 2–3. адрес из слота Flush и вызов
```

Так clang `-O1` компилирует `logger.Flush()` в `Report` для x86-64. Вызов `Log` устроен так же, только адрес берётся из `[rax]`: слот `Log` первый, а `Flush` — следующий, через 8 байт.

:::

## vptr занимает место в объекте {.compact-code}

:::: {.columns}

::: {.column width="60%"}

```{.cpp filename="vptr-size.cpp"}
{{< include ../examples/10-polymorphism/vptr-size.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-vptr-size]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="40%" .fragment}

```
Plain:       4
Polymorphic: 16
```

:::

::::

16 = 8 байт vptr + 4 байта `int` + 4 байта выравнивания. vptr в объекте один, сколько бы виртуальных функций ни было в классе.

## Цена виртуальных функций

- Вызов идёт через таблицу: сначала прочитать vptr, потом адрес функции.
- Обычно такой вызов нельзя встроить (inline): компилятор не знает, какая функция будет вызвана. Если тип известен точно, например благодаря `final`, он вызывает функцию напрямую.
- В каждом объекте хранится vptr: 8 байт на 64-битной платформе, а с выравниванием и больше — `Polymorphic` вырос с 4 до 16 байт.
- Виртуальный вызов работает через указатели и ссылки. Если объекты создаются в куче по одному, они оказываются в разных местах памяти, и кэш процессора работает хуже.

## Цена в цифрах

Замеры из доклада Ivica Bogosavljevic «The Hidden Performance Price of C++ Virtual Functions», CppCon 2022 ([видео](https://www.youtube.com/watch?v=kRdbqjw2WIs), [слайды](https://github.com/CppCon/CppCon2022/blob/main/Presentations/CppCon-The-Hidden-Performance-Price-of-Virtual-Functions.pdf)):

- 20 млн вызовов короткой функции: 153 мс через `virtual`, 126 мс напрямую. Если функция работает долго, разница теряется.
- Обход 20 млн объектов через вектор указателей: когда указатели перемешаны, обход до 7,5 раза медленнее, чем когда соседние указатели ведут к соседним объектам.
- Длинные виртуальные функции четырёх классов: объекты, отсортированные по типу, обработаны за 7,5 с, а чередующиеся по кругу — за 12,3 с.

Сам виртуальный вызов стоит немного. Дороже обходятся разброс объектов по памяти и смешение типов. Проверять это нужно замерами своей программы.

## Как устроено виртуальное наследование

![](../assets/10-polymorphism/virtual-diamond.svg){width=1000 fig-alt="Объект Intern: части Employee и Student со своими vptr и один общий подобъект Person."}

- Вспомним ромб из прошлой лекции. Части `Employee` и `Student` находят общий `Person` через свой vptr: смещение до общей базы записано в таблице.
- Цена: в каждой части объекта появляется vptr, а доступ к полям `Person` идёт через смещение. Поэтому виртуальное наследование применяют редко, в основном для общих баз вроде `std::basic_ios`.

## `override`

```{.cpp filename="override-error.cpp"}
{{< include ../examples/10-polymorphism/override-error.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-override-error]{aria-label="Open in Compiler Explorer"}

::: {.fragment}

```
error: non-virtual member function marked 'override' hides virtual member function
```

Из-за лишнего `const` это новая функция, а не замещение `Logger::Log`. Без `override` код скомпилировался бы с одним предупреждением, а `Report` молча вызывал бы пустой `Logger::Log`. Пишите `override` у каждой замещающей функции.

:::

## `final` {.compact-code}

```{.cpp filename="final-error.cpp"}
{{< include ../examples/10-polymorphism/final-error.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-final-error]{aria-label="Open in Compiler Explorer"}

::: {.fragment}

```
error: declaration of 'Log' overrides a 'final' function
error: base 'FileLogger' is marked 'final'
```

`final` у функции запрещает замещать её дальше, `final` у класса запрещает от него наследовать.

:::

## Аргументы по умолчанию не виртуальные {.compact-code .tall-code}

:::: {.columns}

::: {.column width="64%"}

```{.cpp filename="default-arguments.cpp"}
{{< include ../examples/10-polymorphism/default-arguments.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-default-arguments]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="6%"}
:::

::: {.column width="30%" .fragment}

```{=html}
<pre class="call-output"><code><span data-from="20">Derived: 1</span>
<span data-from="21">Derived: 2</span></code></pre>
```

Функцию выбирает объект, а значение по умолчанию компилятор берёт по типу `base`: подставлено `1`.

Не меняйте значения по умолчанию в замещающей функции.

:::

::::

## Абстрактный класс

```{.cpp filename="abstract-error.cpp"}
{{< include ../examples/10-polymorphism/abstract-error.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-abstract-error]{aria-label="Open in Compiler Explorer"}

::: {.fragment}

```
error: variable type 'Logger' is an abstract class
```

- Пустой `Logger::Log` был заглушкой. `= 0` делает `Log` **чисто виртуальной**: реализации в `Logger` нет.
- Класс хотя бы с одной такой функцией — **абстрактный**: его объект создать нельзя. Наследник тоже абстрактный, пока не заместит их все.
- Абстрактный класс без полей называют **интерфейсом**. Наследовать несколько интерфейсов безопасно: беды `Intern` шли от данных в двух базах.

:::

## Фигуры с общим интерфейсом {.compact-code}

:::: {.columns}

::: {.column width="45%"}

```{.cpp filename="shape.hpp"}
{{< include ../examples/10-polymorphism/shape.hpp >}}
```

:::

::: {.column width="55%"}

```{.cpp filename="circle.hpp"}
{{< include ../examples/10-polymorphism/circle.hpp >}}
```

:::

::::

`Rectangle` и `Square` устроены так же: каждый класс сам считает свою площадь. `std::numbers::pi` — число π из заголовка `<numbers>`.

## Коллекция полиморфных объектов {.compact-code}

:::: {.columns}

::: {.column width="67%"}

```{.cpp filename="shapes-collection.cpp"}
{{< include ../examples/10-polymorphism/shapes-collection.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-shapes-collection]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="33%" .fragment}

```
circle: 3.14159
rectangle: 6
square: 4
```

- `std::vector<Shape>` не подходит: `Shape` абстрактный, а копия наследника была бы срезана.
- Храним указатели на объекты в куче и удаляем вручную. Позже это сделает [`std::unique_ptr`]{.not-yet}.

:::

::::

## Коллекция в памяти

![](../assets/10-polymorphism/shapes-memory.png){height=470 fig-alt="Вектор из трёх указателей Shape*. Указатели ведут к объектам Circle, Rectangle и Square в разных местах кучи. vptr каждого объекта указывает на таблицу своего класса."}

Объекты наследников разного размера: `Circle` занимает 16 байт, `Rectangle` — 24. В один массив `Shape` они не поместятся, поэтому в векторе лежат указатели.

## Удаление через указатель на базу {.compact-code .tall-code}

:::: {.columns}

::: {.column width="64%"}

```{.cpp filename="non-virtual-destructor.cpp"}
{{< include ../examples/10-polymorphism/non-virtual-destructor.cpp >}}
```

:::

::: {.column width="36%" .fragment}

```
Base()
Derived()
~Base()
```

**Неопределённое поведение:** деструктор `Base` не виртуальный. Обычно вызывается только `~Base()`: ни `~Derived()`, ни деструктор поля `data_` не работают, и память вектора утекает.

:::

::::

::: {.notes}
Пример намеренно содержит неопределённое поведение, поэтому кнопки Godbolt у него нет. Вывод показан типичный. AddressSanitizer с `-fsanitize=address` ловит эту ошибку.
:::

## Виртуальный деструктор {.compact-code .tall-code}

:::: {.columns}

::: {.column width="64%"}

```{.cpp filename="virtual-destructor.cpp"}
{{< include ../examples/10-polymorphism/virtual-destructor.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-virtual-destructor]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="6%"}
:::

::: {.column width="30%" .fragment}

```{=html}
<pre class="call-output"><code><span data-from="20">Base()</span>
<span data-from="20">Derived()</span>
<span data-from="21">~Derived()</span>
<span data-from="21">~Base()</span></code></pre>
```

Если в классе есть виртуальные функции, сделайте деструктор виртуальным.

:::

::::

::: {.notes}
У `Logger` и `Shape` деструктор виртуальный с самого начала, в `Shape` он нужен для `delete shape` в коллекции. Короткие примеры в начале лекции обходятся без него: там объекты не удаляются через указатель на базу. Другой вариант из C++ Core Guidelines (C.35) — `protected` невиртуальный деструктор: тогда `delete` через указатель на базу не скомпилируется. `~Derived() override` подчёркивает, что деструктор замещает виртуальный.
:::

## `virtual` в конструкторе и деструкторе {.compact-code .tall-code}

:::: {.columns}

::: {.column width="64%"}

```{.cpp filename="virtual-in-constructor.cpp"}
{{< include ../examples/10-polymorphism/virtual-in-constructor.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-virtual-in-constructor]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="6%"}
:::

::: {.column width="30%" .fragment}

```{=html}
<pre class="call-output"><code><span data-from="16">Base</span>
<span data-from="17">Derived</span>
<span data-from="18">Base</span></code></pre>
```

Пока работает конструктор `Base`, части `Derived` ещё нет. В деструкторе `Base` она уже разрушена. Поэтому вызов идёт в `Base::Print`.

:::

::::

::: {.fragment}

Если функция чисто виртуальная, такой вызов — неопределённое поведение: обычно программа аварийно завершается.

:::

## Non-Virtual Interface (NVI) {.compact-code .tall-code}

:::: {.columns}

::: {.column width="72%"}

```{.cpp filename="logger-nvi.cpp"}
{{< include ../examples/10-polymorphism/logger-nvi.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-logger-nvi]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="28%" .fragment}

```
[log] start
[log] stop
```

- Публичный `Log` не виртуальный: формат общий для всех наследников.
- Наследник замещает только закрытую `Write`.
- Замещать `private` виртуальную функцию можно, вызывать её из наследника — нельзя.

:::

::::

## Virtual friend {.compact-code .tall-code .tight-code}

:::: {.columns}

::: {.column width="70%"}

```{.cpp filename="shape-print.cpp"}
{{< include ../examples/10-polymorphism/shape-print.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-10-shape-print]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="30%" .fragment}

```
circle
```

- [`operator<<`]{.not-yet} — свободная функция, виртуальной она быть не может.
- Поэтому он вызывает виртуальную `Print`.
- [`friend`]{.not-yet} даёт ему доступ к закрытой `Print`.

Перегрузку операторов и `friend` разберём на следующей лекции.

:::

::::

## ООП: итоги

| Принцип | Что даёт | Лекция |
|---|---|---|
| Абстракция | Выделяет существенное и скрывает детали | 8 |
| Инкапсуляция | Защищает инвариант: данные меняются только через методы | 8 |
| Наследование | Новый класс на основе существующего, отношение is-a | 9 |
| Полиморфизм | Один интерфейс — разные реализации | 10 |

## Новые термины и ключевые слова

:::: {.columns}

::: {.column width="60%"}

**Понятия**

- полиморфизм: статический и динамический
- раннее и позднее связывание
- виртуальная функция
- таблица виртуальных функций, vptr
- виртуальный деструктор
- чисто виртуальная функция
- абстрактный класс, интерфейс
- идиомы NVI и virtual friend

:::

::: {.column width="40%"}

**Синтаксис**

- `virtual`
- `override`
- `final`
- `= 0`

:::

::::

Встретили, но разберём позже: [`std::unique_ptr`]{.not-yet} [шаблоны]{.not-yet} [перегрузка операторов]{.not-yet} [`friend`]{.not-yet}

```{=html}
<style>
.not-yet, .not-yet code { background: #fde2ea; color: #c2185b; border-radius: 3px; font-weight: 700; }
/* Tall code slides: denser lines keep the Godbolt button clear of the menu icon. */
.reveal .slides section.tight-code pre:not(.call-output),
.reveal .slides section.tight-code pre:not(.call-output) code,
.reveal .slides section.tight-code pre:not(.call-output) code > span { line-height: 1.12; }
.reveal pre.call-output, pre.call-output { line-height: 1.7; margin-top: 60px; }
svg.call-arrows { position: absolute; left: 0; top: 0; width: 1px; height: 1px; overflow: visible; pointer-events: none; }
svg.call-arrows path { fill: none; stroke: #1E5AA8; stroke-width: 2.5; }
</style>
<script>
// Operator overloading and friend come in the next lecture: mark them pink in code.
document.addEventListener('DOMContentLoaded', () => {
    for (const code of document.querySelectorAll('pre code')) {
        for (const span of code.querySelectorAll('span.kw')) {
            if (span.textContent === 'friend') span.classList.add('not-yet');
            const next = span.nextElementSibling;
            if (span.textContent !== 'operator' || !next?.classList.contains('op') || !next.textContent.startsWith('<<')) continue;
            span.classList.add('not-yet');
            const marked = Object.assign(document.createElement('span'), {className: 'not-yet', textContent: '<<'});
            next.before(marked);
            next.textContent = next.textContent.slice(2);
            if (next.textContent === '') next.remove();
        }
    }
});

// Arrows from a code line to the output lines it prints: <span data-from="N"> in pre.call-output marks line N.
function drawCallArrows() {
    const scale = window.Reveal?.getScale?.() ?? 1;
    const svgNamespace = 'http://www.w3.org/2000/svg';
    for (const output of document.querySelectorAll('pre.call-output')) {
        const container = output.closest('section') ?? output.parentElement.parentElement;
        const code = container.querySelector('div.sourceCode pre code');
        if (!code) continue;
        let svg = output.parentElement.querySelector(':scope > svg.call-arrows');
        if (!svg) {
            svg = document.createElementNS(svgNamespace, 'svg');
            svg.classList.add('call-arrows');
            output.parentElement.append(svg);
        }
        const origin = svg.getBoundingClientRect();
        const box = code.closest('pre').getBoundingClientRect();
        if (box.width === 0) continue;
        const x = value => (value - origin.left) / scale;
        const y = value => (value - origin.top) / scale;
        const groups = new Map();
        for (const span of output.querySelectorAll('span[data-from]')) {
            const key = `${span.dataset.from}/${span.dataset.group ?? ''}`;
            groups.set(key, [...(groups.get(key) ?? []), span.getBoundingClientRect()]);
        }
        let paths = '';
        for (const [key, rects] of groups) {
            const from = Number(key.split('/')[0]);
            const line = code.children[from - 1]?.getBoundingClientRect();
            if (!line) continue;
            const x1 = x(box.right) + 4;
            const y1 = y((line.top + line.bottom) / 2);
            const xBracket = x(rects[0].left) - 10;
            const top = y(rects[0].top) + 3;
            const bottom = y(rects.at(-1).bottom) - 3;
            const y2 = (top + bottom) / 2;
            const x2 = xBracket - 4;
            if (rects.length > 1) paths += `<path d="M${xBracket + 5} ${top} H${xBracket} V${bottom} H${xBracket + 5}"/>`;
            paths += `<path marker-end="url(#call-arrow-head)" d="M${x1} ${y1} C${x1 + 60} ${y1}, ${x2 - 60} ${y2}, ${x2} ${y2}"/>`;
        }
        svg.innerHTML = '<defs><marker id="call-arrow-head" markerWidth="10" markerHeight="10" refX="8" refY="5" orient="auto" markerUnits="userSpaceOnUse"><path d="M0 0 L9 5 L0 10 Z" style="fill: #1E5AA8; stroke: none"/></marker></defs>' + paths;
    }
}

document.addEventListener('DOMContentLoaded', () => {
    if (window.Reveal) {
        for (const event of ['ready', 'slidechanged', 'resize']) window.Reveal.on(event, drawCallArrows);
        if (window.Reveal.isReady?.()) drawCallArrows();
    } else {
        drawCallArrows();
        window.addEventListener('resize', drawCallArrows);
    }
});
</script>
```

[godbolt-10-static-binding]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%23include+%3Cstring%3E%0A%0Aclass+Shape+%7B%0Apublic:%0A++++std::string+Name()+const+%7B+return+%22shape%22%3B+%7D%0A%7D%3B%0A%0Aclass+Circle+:+public+Shape+%7B%0Apublic:%0A++++std::string+Name()+const+%7B+return+%22circle%22%3B+%7D%0A%7D%3B%0A%0Avoid+PrintName(const+Shape%26+shape)+%7B+std::cout+%3C%3C+shape.Name()+%3C%3C+!'%5Cn!'%3B+%7D%0A%0Aint+main()+%7B%0A++++const+Circle+circle%3B%0A++++std::cout+%3C%3C+circle.Name()+%3C%3C+!'%5Cn!'%3B%0A++++PrintName(circle)%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/static-binding.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-10-dynamic-binding]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%23include+%3Cstring%3E%0A%0Aclass+Shape+%7B%0Apublic:%0A++++virtual+std::string+Name()+const+%7B+return+%22shape%22%3B+%7D%0A%7D%3B%0A%0Aclass+Circle+:+public+Shape+%7B%0Apublic:%0A++++std::string+Name()+const+override+%7B+return+%22circle%22%3B+%7D%0A%7D%3B%0A%0Avoid+PrintName(const+Shape%26+shape)+%7B+std::cout+%3C%3C+shape.Name()+%3C%3C+!'%5Cn!'%3B+%7D%0A%0Aint+main()+%7B%0A++++const+Circle+circle%3B%0A++++std::cout+%3C%3C+circle.Name()+%3C%3C+!'%5Cn!'%3B%0A++++PrintName(circle)%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/dynamic-binding.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-10-report]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Cfstream%3E%0A%23include+%3Cstring%3E%0A%0A%23include+%3Ciostream%3E%0A%23include+%3Cstring%3E%0A%0Aclass+Logger+%7B%0Apublic:%0A++++//+%D0%9F%D0%BE+%D1%83%D0%BC%D0%BE%D0%BB%D1%87%D0%B0%D0%BD%D0%B8%D1%8E+%D1%81%D0%BE%D0%BE%D0%B1%D1%89%D0%B5%D0%BD%D0%B8%D0%B5+%D0%BD%D0%B8%D0%BA%D1%83%D0%B4%D0%B0+%D0%BD%D0%B5+%D0%BF%D0%B8%D1%88%D0%B5%D1%82%D1%81%D1%8F+%D0%B8+%D1%81%D0%B1%D1%80%D0%B0%D1%81%D1%8B%D0%B2%D0%B0%D1%82%D1%8C+%D0%BD%D0%B5%D1%87%D0%B5%D0%B3%D0%BE%0A++++virtual+void+Log(const+std::string%26+/*message*/)+%7B%7D%0A++++virtual+void+Flush()+%7B%7D%0A++++virtual+~Logger()+%3D+default%3B++//+%D0%B7%D0%B0%D1%87%D0%B5%D0%BC+%D0%BE%D0%BD+%D0%BD%D1%83%D0%B6%D0%B5%D0%BD+%E2%80%94+%D0%B2+%D0%BA%D0%BE%D0%BD%D1%86%D0%B5+%D0%BB%D0%B5%D0%BA%D1%86%D0%B8%D0%B8%0A%7D%3B%0A%0Aclass+ConsoleLogger+:+public+Logger+%7B%0Apublic:%0A++++void+Log(const+std::string%26+message)+override+%7B%0A++++++++std::cout+%3C%3C+message+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A%7D%3B%0A%0Aclass+FileLogger+:+public+Logger+%7B%0Apublic:%0A++++explicit+FileLogger(const+std::string%26+path)+:+file_(path)+%7B%7D%0A%0A++++void+Log(const+std::string%26+message)+override+%7B+file_+%3C%3C+message+%3C%3C+!'%5Cn!'%3B+%7D%0A++++void+Flush()+override+%7B+file_.flush()%3B+%7D%0A%0Aprivate:%0A++++std::ofstream+file_%3B++//+%D0%B7%D0%B0%D0%BA%D1%80%D1%8B%D0%B2%D0%B0%D0%B5%D1%82+%D1%84%D0%B0%D0%B9%D0%BB+%D0%B2+%D1%81%D0%B2%D0%BE%D1%91%D0%BC+%D0%B4%D0%B5%D1%81%D1%82%D1%80%D1%83%D0%BA%D1%82%D0%BE%D1%80%D0%B5%0A%7D%3B%0A%0A%0Avoid+Report(Logger%26+logger)+%7B%0A++++logger.Log(%22report+is+ready%22)%3B%0A++++logger.Flush()%3B%0A%7D%0A%0Aint+main()+%7B%0A++++ConsoleLogger+console%3B%0A++++FileLogger+file%7B%22log.txt%22%7D%3B%0A++++Report(console)%3B++//+ConsoleLogger::Log,+Logger::Flush%0A++++Report(file)%3B+++++//+FileLogger::Log,+FileLogger::Flush%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/report.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-10-vptr-size]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0Astruct+Plain+%7B%0A++++int+value%3B%0A++++void+Print()+const+%7B+std::cout+%3C%3C+value+%3C%3C+!'%5Cn!'%3B+%7D%0A%7D%3B%0A%0Astruct+Polymorphic+%7B%0A++++int+value%3B%0A++++virtual+void+Print()+const+%7B+std::cout+%3C%3C+value+%3C%3C+!'%5Cn!'%3B+%7D%0A%7D%3B%0A%0Aint+main()+%7B%0A++++std::cout+%3C%3C+%22Plain:+++++++%22+%3C%3C+sizeof(Plain)+%3C%3C+!'%5Cn!'%3B%0A++++std::cout+%3C%3C+%22Polymorphic:+%22+%3C%3C+sizeof(Polymorphic)+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/vptr-size.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-10-override-error]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%23include+%3Cstring%3E%0A%0A%23include+%3Ciostream%3E%0A%23include+%3Cstring%3E%0A%0Aclass+Logger+%7B%0Apublic:%0A++++//+%D0%9F%D0%BE+%D1%83%D0%BC%D0%BE%D0%BB%D1%87%D0%B0%D0%BD%D0%B8%D1%8E+%D1%81%D0%BE%D0%BE%D0%B1%D1%89%D0%B5%D0%BD%D0%B8%D0%B5+%D0%BD%D0%B8%D0%BA%D1%83%D0%B4%D0%B0+%D0%BD%D0%B5+%D0%BF%D0%B8%D1%88%D0%B5%D1%82%D1%81%D1%8F+%D0%B8+%D1%81%D0%B1%D1%80%D0%B0%D1%81%D1%8B%D0%B2%D0%B0%D1%82%D1%8C+%D0%BD%D0%B5%D1%87%D0%B5%D0%B3%D0%BE%0A++++virtual+void+Log(const+std::string%26+/*message*/)+%7B%7D%0A++++virtual+void+Flush()+%7B%7D%0A++++virtual+~Logger()+%3D+default%3B++//+%D0%B7%D0%B0%D1%87%D0%B5%D0%BC+%D0%BE%D0%BD+%D0%BD%D1%83%D0%B6%D0%B5%D0%BD+%E2%80%94+%D0%B2+%D0%BA%D0%BE%D0%BD%D1%86%D0%B5+%D0%BB%D0%B5%D0%BA%D1%86%D0%B8%D0%B8%0A%7D%3B%0A%0Aclass+ConsoleLogger+:+public+Logger+%7B%0Apublic:%0A++++void+Log(const+std::string%26+message)+override+%7B%0A++++++++std::cout+%3C%3C+message+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A%7D%3B%0A%0Aclass+LoudLogger+:+public+Logger+%7B%0Apublic:%0A++++//+%D0%9B%D0%B8%D1%88%D0%BD%D0%B8%D0%B9+const:+%D1%8D%D1%82%D0%BE+%D0%B4%D1%80%D1%83%D0%B3%D0%B0%D1%8F+%D1%84%D1%83%D0%BD%D0%BA%D1%86%D0%B8%D1%8F,+%D0%BE%D0%BD%D0%B0+%D0%BD%D0%B5+%D0%B7%D0%B0%D0%BC%D0%B5%D1%89%D0%B0%D0%B5%D1%82+Logger::Log%0A++++void+Log(const+std::string%26+message)+const+override+%7B%0A++++++++std::cout+%3C%3C+message+%3C%3C+%22!!%5Cn%22%3B%0A++++%7D%0A%7D%3B%0A%0Aint+main()+%7B%7D%0A'),l:'5'),(h:compiler,i:(compiler:clang2310,filters:(binary:'1',binaryObject:'1',execute:'1'),j:1,lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/override-error.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" mode="compiler" -->

[godbolt-10-final-error]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Cstring%3E%0A%0A%23include+%3Ciostream%3E%0A%23include+%3Cstring%3E%0A%0Aclass+Logger+%7B%0Apublic:%0A++++//+%D0%9F%D0%BE+%D1%83%D0%BC%D0%BE%D0%BB%D1%87%D0%B0%D0%BD%D0%B8%D1%8E+%D1%81%D0%BE%D0%BE%D0%B1%D1%89%D0%B5%D0%BD%D0%B8%D0%B5+%D0%BD%D0%B8%D0%BA%D1%83%D0%B4%D0%B0+%D0%BD%D0%B5+%D0%BF%D0%B8%D1%88%D0%B5%D1%82%D1%81%D1%8F+%D0%B8+%D1%81%D0%B1%D1%80%D0%B0%D1%81%D1%8B%D0%B2%D0%B0%D1%82%D1%8C+%D0%BD%D0%B5%D1%87%D0%B5%D0%B3%D0%BE%0A++++virtual+void+Log(const+std::string%26+/*message*/)+%7B%7D%0A++++virtual+void+Flush()+%7B%7D%0A++++virtual+~Logger()+%3D+default%3B++//+%D0%B7%D0%B0%D1%87%D0%B5%D0%BC+%D0%BE%D0%BD+%D0%BD%D1%83%D0%B6%D0%B5%D0%BD+%E2%80%94+%D0%B2+%D0%BA%D0%BE%D0%BD%D1%86%D0%B5+%D0%BB%D0%B5%D0%BA%D1%86%D0%B8%D0%B8%0A%7D%3B%0A%0Aclass+ConsoleLogger+:+public+Logger+%7B%0Apublic:%0A++++void+Log(const+std::string%26+message)+override+%7B%0A++++++++std::cout+%3C%3C+message+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A%7D%3B%0A%0Aclass+QuietLogger+:+public+Logger+%7B%0Apublic:%0A++++void+Log(const+std::string%26+/*message*/)+final+%7B%7D%0A%7D%3B%0A%0Aclass+LoudLogger+:+public+QuietLogger+%7B%0Apublic:%0A++++void+Log(const+std::string%26+/*message*/)+override+%7B%7D++//+%D0%BE%D1%88%D0%B8%D0%B1%D0%BA%D0%B0%0A%7D%3B%0A%0Aclass+FileLogger+final+:+public+Logger+%7B%7D%3B%0Aclass+BufferedLogger+:+public+FileLogger+%7B%7D%3B++//+%D0%BE%D1%88%D0%B8%D0%B1%D0%BA%D0%B0%0A%0Aint+main()+%7B%7D%0A'),l:'5'),(h:compiler,i:(compiler:clang2310,filters:(binary:'1',binaryObject:'1',execute:'1'),j:1,lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/final-error.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" mode="compiler" -->

[godbolt-10-slicing-virtual]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%23include+%3Cstring%3E%0A%0Aclass+Shape+%7B%0Apublic:%0A++++virtual+std::string+Name()+const+%7B+return+%22shape%22%3B+%7D%0A%7D%3B%0A%0Aclass+Circle+:+public+Shape+%7B%0Apublic:%0A++++std::string+Name()+const+override+%7B+return+%22circle%22%3B+%7D%0A%7D%3B%0A%0Avoid+PrintName(const+Shape%26+shape)+%7B+std::cout+%3C%3C+shape.Name()+%3C%3C+!'%5Cn!'%3B+%7D%0A%0Aint+main()+%7B%0A++++const+Circle+circle%3B%0A++++const+Shape+copy+%3D+circle%3B++//+%D1%81%D1%80%D0%B5%D0%B7%D0%BA%D0%B0:+copy+%E2%80%94+%D0%BE%D0%B1%D1%8B%D1%87%D0%BD%D1%8B%D0%B9+Shape%0A++++PrintName(circle)%3B%0A++++PrintName(copy)%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/slicing-virtual.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-10-virtual-destructor]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%23include+%3Cvector%3E%0A%0Aclass+Base+%7B%0Apublic:%0A++++Base()+%7B+std::cout+%3C%3C+%22Base()%5Cn%22%3B+%7D%0A++++virtual+~Base()+%7B+std::cout+%3C%3C+%22~Base()%5Cn%22%3B+%7D%0A%7D%3B%0A%0Aclass+Derived+:+public+Base+%7B%0Apublic:%0A++++Derived()+:+data_(100)+%7B+std::cout+%3C%3C+%22Derived()%5Cn%22%3B+%7D%0A++++~Derived()+override+%7B+std::cout+%3C%3C+%22~Derived()%5Cn%22%3B+%7D%0A%0Aprivate:%0A++++std::vector%3Cint%3E+data_%3B++//+100+%D1%87%D0%B8%D1%81%D0%B5%D0%BB+%D0%B2+%D0%BA%D1%83%D1%87%D0%B5%0A%7D%3B%0A%0Aint+main()+%7B%0A++++Base*+object+%3D+new+Derived%3B%0A++++delete+object%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/virtual-destructor.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-10-abstract-error]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Cstring%3E%0A%0Aclass+Logger+%7B%0Apublic:%0A++++virtual+~Logger()+%3D+default%3B%0A++++virtual+void+Log(const+std::string%26+message)+%3D+0%3B++//+%D1%87%D0%B8%D1%81%D1%82%D0%BE+%D0%B2%D0%B8%D1%80%D1%82%D1%83%D0%B0%D0%BB%D1%8C%D0%BD%D0%B0%D1%8F%0A%7D%3B%0A%0Aint+main()+%7B%0A++++Logger+logger%3B++//+%D0%BE%D1%88%D0%B8%D0%B1%D0%BA%D0%B0:+Logger+%E2%80%94+%D0%B0%D0%B1%D1%81%D1%82%D1%80%D0%B0%D0%BA%D1%82%D0%BD%D1%8B%D0%B9+%D0%BA%D0%BB%D0%B0%D1%81%D1%81%0A%7D%0A'),l:'5'),(h:compiler,i:(compiler:clang2310,filters:(binary:'1',binaryObject:'1',execute:'1'),j:1,lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/abstract-error.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" mode="compiler" -->

[godbolt-10-shapes-collection]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%23include+%3Cvector%3E%0A%0A%23include+%3Cnumbers%3E%0A%23include+%3Cstring%3E%0A%0A%23include+%3Cstring%3E%0A%0Aclass+Shape+%7B%0Apublic:%0A++++virtual+~Shape()+%3D+default%3B%0A++++virtual+std::string+Name()+const+%3D+0%3B%0A++++virtual+double+Area()+const+%3D+0%3B%0A%7D%3B%0A%0Aclass+Circle+:+public+Shape+%7B%0Apublic:%0A++++explicit+Circle(double+radius)+:+radius_(radius)+%7B%7D%0A%0A++++std::string+Name()+const+override+%7B+return+%22circle%22%3B+%7D%0A++++double+Area()+const+override+%7B%0A++++++++return+std::numbers::pi+*+radius_+*+radius_%3B%0A++++%7D%0A%0Aprivate:%0A++++double+radius_%3B%0A%7D%3B%0A%23include+%3Cstring%3E%0A%0A%0A%0Aclass+Rectangle+:+public+Shape+%7B%0Apublic:%0A++++Rectangle(double+width,+double+height)+:+width_(width),+height_(height)+%7B%7D%0A%0A++++std::string+Name()+const+override+%7B+return+%22rectangle%22%3B+%7D%0A++++double+Area()+const+override+%7B+return+width_+*+height_%3B+%7D%0A%0Aprivate:%0A++++double+width_%3B%0A++++double+height_%3B%0A%7D%3B%0A%0A%23include+%3Cstring%3E%0A%0A%0A%0Aclass+Square+:+public+Shape+%7B%0Apublic:%0A++++explicit+Square(double+side)+:+side_(side)+%7B%7D%0A%0A++++std::string+Name()+const+override+%7B+return+%22square%22%3B+%7D%0A++++double+Area()+const+override+%7B+return+side_+*+side_%3B+%7D%0A%0Aprivate:%0A++++double+side_%3B%0A%7D%3B%0A%0Aint+main()+%7B%0A++++std::vector%3CShape*%3E+shapes%3B%0A++++shapes.push_back(new+Circle%7B1.0%7D)%3B%0A++++shapes.push_back(new+Rectangle%7B2.0,+3.0%7D)%3B%0A++++shapes.push_back(new+Square%7B2.0%7D)%3B%0A%0A++++for+(const+Shape*+shape+:+shapes)+%7B%0A++++++++std::cout+%3C%3C+shape-%3EName()+%3C%3C+%22:+%22+%3C%3C+shape-%3EArea()+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A++++for+(const+Shape*+shape+:+shapes)+%7B%0A++++++++delete+shape%3B++//+%D0%B2%D1%8B%D0%B7%D0%BE%D0%B2%D0%B5%D1%82+%D0%BD%D1%83%D0%B6%D0%BD%D1%8B%D0%B9+%D0%B4%D0%B5%D1%81%D1%82%D1%80%D1%83%D0%BA%D1%82%D0%BE%D1%80:+~Shape()+%D0%B2%D0%B8%D1%80%D1%82%D1%83%D0%B0%D0%BB%D1%8C%D0%BD%D1%8B%D0%B9%0A++++%7D%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/shapes-collection.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-10-logger-nvi]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%23include+%3Cstring%3E%0A%0Aclass+Logger+%7B%0Apublic:%0A++++virtual+~Logger()+%3D+default%3B%0A%0A++++//+%D0%9E%D0%B1%D1%89%D0%B8%D0%B9+%D1%84%D0%BE%D1%80%D0%BC%D0%B0%D1%82+%D0%B4%D0%BB%D1%8F+%D0%B2%D1%81%D0%B5%D1%85+%D0%BD%D0%B0%D1%81%D0%BB%D0%B5%D0%B4%D0%BD%D0%B8%D0%BA%D0%BE%D0%B2%0A++++void+Log(const+std::string%26+message)+%7B+Write(%22%5Blog%5D+%22+%2B+message)%3B+%7D%0A%0Aprivate:%0A++++virtual+void+Write(const+std::string%26+text)+%3D+0%3B%0A%7D%3B%0A%0Aclass+ConsoleLogger+:+public+Logger+%7B%0Aprivate:%0A++++void+Write(const+std::string%26+text)+override+%7B+std::cout+%3C%3C+text+%3C%3C+!'%5Cn!'%3B+%7D%0A%7D%3B%0A%0Aint+main()+%7B%0A++++ConsoleLogger+logger%3B%0A++++logger.Log(%22start%22)%3B%0A++++logger.Log(%22stop%22)%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/logger-nvi.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-10-runtime-choice]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%23include+%3Crandom%3E%0A%0A%23include+%3Cstring%3E%0A%0Aclass+Shape+%7B%0Apublic:%0A++++virtual+~Shape()+%3D+default%3B%0A++++virtual+std::string+Name()+const+%7B+return+%22shape%22%3B+%7D%0A%7D%3B%0A%0Aclass+Circle+:+public+Shape+%7B%0Apublic:%0A++++std::string+Name()+const+override+%7B+return+%22circle%22%3B+%7D%0A%7D%3B%0A%0Aclass+Square+:+public+Shape+%7B%0Apublic:%0A++++std::string+Name()+const+override+%7B+return+%22square%22%3B+%7D%0A%7D%3B%0A%0Aint+main()+%7B%0A++++const+Circle+circle%3B%0A++++const+Square+square%3B%0A++++const+Shape*+shape+%3D+%26circle%3B%0A%0A++++std::random_device+random%3B++//+%D0%B8%D1%81%D1%82%D0%BE%D1%87%D0%BD%D0%B8%D0%BA+%D1%81%D0%BB%D1%83%D1%87%D0%B0%D0%B9%D0%BD%D1%8B%D1%85+%D1%87%D0%B8%D1%81%D0%B5%D0%BB%0A++++if+(random()+%25+2+%3D%3D+0)+%7B%0A++++++++shape+%3D+%26square%3B%0A++++%7D%0A++++std::cout+%3C%3C+shape-%3EName()+%3C%3C+!'%5Cn!'%3B++//+circle+%D0%B8%D0%BB%D0%B8+square%3F%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/runtime-choice.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-10-shape-print]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0Aclass+Shape+%7B%0Apublic:%0A++++virtual+~Shape()+%3D+default%3B%0A%0A++++friend+std::ostream%26+operator%3C%3C(std::ostream%26+out,+const+Shape%26+shape)+%7B%0A++++++++shape.Print(out)%3B++//+%D0%B2%D0%B8%D1%80%D1%82%D1%83%D0%B0%D0%BB%D1%8C%D0%BD%D1%8B%D0%B9+%D0%B2%D1%8B%D0%B7%D0%BE%D0%B2%0A++++++++return+out%3B%0A++++%7D%0A%0Aprivate:%0A++++virtual+void+Print(std::ostream%26+out)+const+%3D+0%3B%0A%7D%3B%0A%0Aclass+Circle+:+public+Shape+%7B%0Aprivate:%0A++++void+Print(std::ostream%26+out)+const+override+%7B+out+%3C%3C+%22circle%22%3B+%7D%0A%7D%3B%0A%0Aint+main()+%7B%0A++++const+Circle+circle%3B%0A++++const+Shape%26+shape+%3D+circle%3B%0A++++std::cout+%3C%3C+shape+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/shape-print.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-10-default-arguments]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0Aclass+Base+%7B%0Apublic:%0A++++virtual+void+Print(int+value+%3D+1)+const+%7B%0A++++++++std::cout+%3C%3C+%22Base:+%22+%3C%3C+value+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A%7D%3B%0A%0Aclass+Derived+:+public+Base+%7B%0Apublic:%0A++++void+Print(int+value+%3D+2)+const+override+%7B%0A++++++++std::cout+%3C%3C+%22Derived:+%22+%3C%3C+value+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A%7D%3B%0A%0Aint+main()+%7B%0A++++const+Derived+derived%3B%0A++++const+Base%26+base+%3D+derived%3B%0A++++base.Print()%3B+++++//+%D0%B7%D0%BD%D0%B0%D1%87%D0%B5%D0%BD%D0%B8%D0%B5+%D0%BF%D0%BE+%D1%83%D0%BC%D0%BE%D0%BB%D1%87%D0%B0%D0%BD%D0%B8%D1%8E+%D0%B8%D0%B7+Base%0A++++derived.Print()%3B++//+%D0%B7%D0%BD%D0%B0%D1%87%D0%B5%D0%BD%D0%B8%D0%B5+%D0%BF%D0%BE+%D1%83%D0%BC%D0%BE%D0%BB%D1%87%D0%B0%D0%BD%D0%B8%D1%8E+%D0%B8%D0%B7+Derived%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/default-arguments.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-10-virtual-in-constructor]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0Aclass+Base+%7B%0Apublic:%0A++++Base()+%7B+Print()%3B+%7D%0A++++virtual+~Base()+%7B+Print()%3B+%7D%0A++++virtual+void+Print()+const+%7B+std::cout+%3C%3C+%22Base%5Cn%22%3B+%7D%0A%7D%3B%0A%0Aclass+Derived+:+public+Base+%7B%0Apublic:%0A++++void+Print()+const+override+%7B+std::cout+%3C%3C+%22Derived%5Cn%22%3B+%7D%0A%7D%3B%0A%0Aint+main()+%7B%0A++++const+Derived+derived%3B%0A++++derived.Print()%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/10-polymorphism/virtual-in-constructor.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->
