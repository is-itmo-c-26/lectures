---
title: "Лекция 9. Наследование"
---

::: {.content-visible unless-format="revealjs"}

[Открыть слайды](../slides/lectures/09-inheritance.html){.btn .btn-outline-primary target="_blank"}

:::

## План лекции

- Зачем наследование: «является» и «содержит»
- Базовый и производный классы, объект наследника в памяти
- Наследник вместо базового класса, срезка
- Конструкторы и деструкторы, `protected`, виды наследования
- Принцип подстановки Лисков
- Множественное и виртуальное наследование

## Является или содержит?

![](../assets/09-inheritance/is-a-has-a.png){height=440 fig-alt="Слева: Student является Person, объект Student содержит часть Person и поле university_. Справа: Car содержит Engine, двигатель хранится в поле engine_."}

Студент — это человек с вузом. Как описать `Student`, не копируя код `Person`?

- Студент **является** человеком (is-a) — это наследование.
- Машина **содержит** двигатель (has-a) — двигатель становится полем. Это композиция.

## Наследование

**Наследование** позволяет описать новый класс на основе существующего: новый класс получает его данные и методы и добавляет свои.

- Класс, от которого наследуют, — **базовый** (родительский, суперкласс).
- Новый класс — **производный** (наследник, дочерний класс, подкласс).
- Наследование задаёт отношение **is-a**: студент *является* человеком.
- Повторное использование кода — следствие наследования, а не причина его применять.

## Класс `Person`

```{.cpp filename="person.hpp"}
{{< include ../examples/09-inheritance/person.hpp >}}
```

Обычный класс из прошлой лекции: закрытые поля и методы для работы с ними. Возраст считается на заданный год, чтобы вывод примеров не зависел от текущей даты.

## `Student` наследует `Person` {.compact-code}

```{.cpp filename="student.hpp"}
{{< include ../examples/09-inheritance/student.hpp >}}
```

- `: public Person` — `Student` наследует `Person`.
- Часть `Person` создаётся первой: `Person(name, year_of_birth)` стоит в списке инициализации.
- `Introduce()` вызывает унаследованный `Name()`: поле `name_` закрыто в `Person`.

## Что получает наследник {.compact-code}

:::: {.columns}

::: {.column width="60%"}

```{.cpp filename="student-use.cpp"}
{{< include ../examples/09-inheritance/student-use.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-09-student-use]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="40%" .fragment}

```
Ivan Ivanov
20
ITMO
Hello, I'm Ivan Ivanov from ITMO
```

:::

::::

Наследник хранит в себе объект базового класса и получает его методы. Не наследуются конструкторы, деструктор и оператор присваивания: у каждого класса они свои.

## Объект наследника в памяти

![](../assets/09-inheritance/student-layout.svg){width=1050 fig-alt="Объект Student: сначала часть Person — name_, year_of_birth_ и выравнивание, всего 40 байт; затем university_. Весь объект занимает 72 байта."}

Объект `Student` содержит **подобъект** `Person`, а после него — собственные поля.

## Наследник вместо базового класса

```{.cpp filename="is-a.cpp"}
{{< include ../examples/09-inheritance/is-a.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-09-is-a]{aria-label="Open in Compiler Explorer"}

::: {.fragment}

```
Ivan Ivanov
20
```

:::

`PrintName` ждёт `const Person&`, а получает `Student`: ссылка указывает на часть `Person` внутри объекта студента. Преобразование неявное и ничего не копирует.

## Срезка (slicing)

```{.cpp filename="slicing.cpp"}
{{< include ../examples/09-inheritance/slicing.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-09-slicing]{aria-label="Open in Compiler Explorer"}

::: {.fragment}

```
Ivan Ivanov
72 -> 40
```

:::

`Person person = student` создаёт новый объект `Person` и копирует в него только часть `Person`. Поле `university_` теряется. Ссылка `const Person&` срезки не вызывает: она указывает на весь объект.

## Срезка в памяти

![](../assets/09-inheritance/slicing.svg){width=1050 fig-alt="Из объекта student в объект person копируются name_ и year_of_birth_. Поле university_ не копируется."}

## Порядок конструкторов и деструкторов {.compact-code .tall-code .tight-code}

:::: {.columns}

::: {.column width="47%"}

```{.cpp filename="construction-order.cpp"}
{{< include ../examples/09-inheritance/construction-order.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-09-construction-order]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="11%"}
:::

::: {.column width="42%" .fragment}

```{=html}
<pre class="call-output"><code><span data-from="25">Base()</span>
<span data-from="25">Member()</span>
<span data-from="25">Derived()</span>
<span data-from="26">work</span>
<span data-from="27">~Derived()</span>
<span data-from="27">~Member()</span>
<span data-from="27">~Base()</span></code></pre>
```

Создание: база, затем поля в порядке объявления, затем тело конструктора. Уничтожение — в обратном порядке.

:::

::::

::: {.notes}
Стрелки показывают, какая строка `main` печатает какие строки вывода. Программа их не печатает.
:::

## Модификаторы доступа

| | Внутри класса | В наследнике | Снаружи |
|---|---|---|---|
| `private` | да | нет | нет |
| `protected` | да | да | нет |
| `public` | да | да | да |

`protected` — новый для нас модификатор: член закрыт снаружи, но открыт наследникам.

## `protected` {.compact-code .tall-code .tight-code}

:::: {.columns}

::: {.column width="68%"}

```{.cpp filename="protected-access.cpp"}
{{< include ../examples/09-inheritance/protected-access.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-09-protected-access]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="32%" .fragment}

```
Hello, I'm Ivan Ivanov
```

- `Student` читает `name_` напрямую, `main` — нет.
- `SetYearOfBirth` пишет в поле `Person` что угодно: `Person` больше не отвечает за свой инвариант.
- Поэтому поля обычно оставляют `private`.

:::

::::

## Виды наследования

| Наследование | `public`-члены базы | `protected`-члены базы |
|---|---|---|
| `class D : public B` | `public` | `protected` |
| `class D : protected B` | `protected` | `protected` |
| `class D : private B` | `private` | `private` |

- `private`-члены базы недоступны наследнику при любом виде наследования.
- Отношение is-a задаёт только `public`-наследование. Им пользуются почти всегда.
- У `class` наследование по умолчанию `private`, у `struct` — `public`.

## Иерархия фигур

![](../assets/09-inheritance/square-from-rectangle.svg){width=900 fig-alt="Circle, Triangle и Rectangle наследуют Shape, Square наследует Rectangle."}

Квадрат — частный случай прямоугольника. Значит, `Square` можно унаследовать от `Rectangle`?

## `Square` наследует `Rectangle` {.compact-code .tall-code .tight-code}

:::: {.columns}

::: {.column width="66%"}

```{.cpp filename="rectangle-square.cpp"}
{{< include ../examples/09-inheritance/rectangle-square.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-09-rectangle-square]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="34%" .fragment}

```
4 x 2
```

`DoubleWidth` честно удвоила ширину прямоугольника. Но квадрат 2 × 2 превратился в «квадрат» 4 × 2: инвариант `Square` сломан.

:::

::::

## А если наоборот?

![](../assets/09-inheritance/rectangle-from-square.svg){width=900 fig-alt="Circle, Triangle и Square наследуют Shape, Rectangle наследует Square."}

У прямоугольника есть всё, что есть у квадрата, и ещё одна сторона. Унаследуем `Rectangle` от `Square`?

## `Rectangle` наследует `Square` {.compact-code .tall-code .tight-code}

:::: {.columns}

::: {.column width="66%"}

```{.cpp filename="square-rectangle.cpp"}
{{< include ../examples/09-inheritance/square-rectangle.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-09-square-rectangle]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="34%" .fragment}

```
4
```

Площадь прямоугольника 2 × 5 получилась 4. `Area` опирается на свойство квадрата, которого у прямоугольника нет.

:::

::::

## Принцип подстановки Лисков

![](../assets/09-inheritance/flat-shapes.svg){width=800 fig-alt="Circle, Triangle, Rectangle и Square независимо наследуют Shape."}

**Принцип подстановки Барбары Лисков (LSP):** объект наследника можно использовать везде, где ожидают объект базового класса, и программа продолжит работать правильно.

В геометрии квадрат — частный случай прямоугольника, а изменяемый `Rectangle` с `SetWidth` таким случаем не является. Поэтому обе фигуры наследуют общий `Shape`.

## `BudgetStudent`: цепочка наследования {.compact-code}

:::: {.columns}

::: {.column width="66%"}

```{.cpp filename="budget-student.hpp"}
{{< include ../examples/09-inheritance/budget-student.hpp >}}
```

:::

::: {.column width="34%"}

![](../assets/09-inheritance/hierarchy-1.svg){width=420 fig-alt="Student наследует Person, BudgetStudent наследует Student."}

:::

::::

Конструктор `BudgetStudent` вызывает только конструктор непосредственной базы `Student`, а часть `Person` создаёт уже `Student`. `stipend_` — стипендия.

## Ещё один наследник `Person` {.compact-code}

:::: {.columns}

::: {.column width="64%"}

```{.cpp filename="employee.hpp"}
{{< include ../examples/09-inheritance/employee.hpp >}}
```

:::

::: {.column width="36%"}

![](../assets/09-inheritance/hierarchy-2.svg){width=420 fig-alt="Employee тоже наследует Person."}

:::

::::

`Employee` хранит зарплату `salary_` и возвращает её методом `Income()`.

## Множественное наследование {.compact-code}

:::: {.columns}

::: {.column width="64%"}

```{.cpp filename="intern.hpp"}
{{< include ../examples/09-inheritance/intern.hpp >}}
```

:::

::: {.column width="36%"}

![](../assets/09-inheritance/hierarchy-3.svg){width=420 fig-alt="Intern наследует Employee и Student. BudgetStudent остаётся отдельной веткой под Student."}

:::

::::

Стажёр — и сотрудник, и студент. Базовые классы перечисляются через запятую, конструктор `Intern` вызывает конструкторы обеих баз.

## Ромбовидное наследование

![](../assets/09-inheritance/diamond.svg){width=1000 fig-alt="Классы Employee и Student наследуют Person, Intern наследует Employee и Student. В объекте Intern два подобъекта Person."}

`Person` встречается в иерархии дважды, поэтому в объекте `Intern` два подобъекта `Person` с двумя наборами полей. Один общий подобъект даёт **виртуальное наследование**, о нём через несколько слайдов.

## Неоднозначные имена

```{.cpp filename="intern-ambiguity-error.cpp"}
{{< include ../examples/09-inheritance/intern-ambiguity-error.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-09-intern-ambiguity-error]{aria-label="Open in Compiler Explorer"}

::: {.fragment}

```
error: non-static member 'Name' found in multiple base-class subobjects of type 'Person'
```

Программа намеренно не компилируется. `Introduce` и `Income` однозначны: каждый есть только в одной базе. А `Name` есть в обоих подобъектах `Person`, и компилятор не знает, какой вызвать.

:::

## Явное указание базы

```{.cpp filename="intern-qualified.cpp"}
{{< include ../examples/09-inheritance/intern-qualified.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-09-intern-qualified]{aria-label="Open in Compiler Explorer"}

::: {.fragment}

```
Ivan Ivanov, Ivan Ivanov
false
```

:::

`intern.Employee::Name()` вызывает `Name` у того `Person`, который находится внутри `Employee`. Имена совпадают, но это две разные строки: адреса не равны.

## Свой метод снимает неоднозначность {.compact-code .tall-code}

:::: {.columns}

::: {.column width="72%"}

```{.cpp filename="intern-name.cpp"}
{{< include ../examples/09-inheritance/intern-name.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-09-intern-name]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="28%" .fragment}

```
Ivan Ivanov: 50000
```

`Intern` объявляет свой `Name`. Он скрывает `Name` обеих баз, и вызов становится однозначным.

:::

::::

## Виртуальное наследование: один общий `Person`

![](../assets/09-inheritance/virtual-diamond-simple.svg){width=1050 fig-alt="Employee и Student виртуально наследуют Person, Intern наследует обоих. В объекте Intern части Employee и Student и один общий подобъект Person."}

Ключевое слово `virtual` перед базовым классом делает его общим: в объекте `Intern` остаётся один `Person`, и неоднозначность пропадает.

## `virtual public` {.compact-code .tall-code .tight-code}

:::: {.columns}

::: {.column width="62%"}

```{.cpp filename="virtual-bases.hpp"}
{{< include ../examples/09-inheritance/virtual-bases.hpp >}}
```

:::

::: {.column width="38%"}

- `virtual public Person` — `Person` станет общим для всех, кто наследует его виртуально.
- В остальном `Employee` и `Student` не изменились.
- Так устроены потоки: `std::istream` и `std::ostream` виртуально наследуют `std::basic_ios`, поэтому у `std::iostream` одно состояние.

:::

::::

## Один `Person` на весь объект {.compact-code}

:::: {.columns}

::: {.column width="73%"}

```{.cpp filename="virtual-intern.cpp"}
{{< include ../examples/09-inheritance/virtual-intern.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-09-virtual-intern]{aria-label="Open in Compiler Explorer"}

:::

::: {.column width="27%" .fragment}

```
Ivan Ivanov
true
```

Адреса совпадают: `Person` один. Без `virtual` было `false`.

:::

::::

## Кто создаёт общий `Person`

- `Person` один, а прямых наследников у него два. Чтобы он не создавался дважды, его создаёт самый производный класс — `Intern`.
- Вызовы `Person(...)` в конструкторах `Employee` и `Student` при создании `Intern` пропускаются.
- Если `Intern` не вызовет `Person(...)`, а у `Person` нет конструктора по умолчанию, будет ошибка: `constructor for 'Intern' must explicitly initialize the base class 'Person' which does not have a default constructor`.
- Как виртуальное наследование устроено внутри, разберём на следующей лекции, после виртуальных функций.

## Новые термины и ключевые слова

:::: {.columns}

::: {.column width="55%"}

**Понятия**

- базовый и производный класс
- подобъект базового класса
- отношения is-a и has-a, композиция
- срезка (slicing)
- принцип подстановки Лисков
- множественное наследование
- ромбовидное наследование
- виртуальное наследование

:::

::: {.column width="45%"}

**Синтаксис**

- `class D : public B`
- `protected`
- `public`, `protected` и `private` наследование
- `B(...)` в списке инициализации
- `intern.Employee::Name()`
- `virtual public B`

:::

::::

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

[godbolt-09-student-use]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0A%23include+%3Ciostream%3E%0A%23include+%3Cstring%3E%0A%0A%23include+%3Cstring%3E%0A%0Aclass+Person+%7B%0Apublic:%0A++++Person(const+std::string%26+name,+int+year_of_birth)%0A++++++++:+name_(name),+year_of_birth_(year_of_birth)+%7B%7D%0A%0A++++const+std::string%26+Name()+const+%7B+return+name_%3B+%7D%0A++++int+AgeIn(int+year)+const+%7B+return+year+-+year_of_birth_%3B+%7D%0A%0Aprivate:%0A++++std::string+name_%3B%0A++++int+year_of_birth_%3B%0A%7D%3B%0A%0Aclass+Student+:+public+Person+%7B%0Apublic:%0A++++Student(const+std::string%26+name,+int+year_of_birth,%0A++++++++++++const+std::string%26+university)%0A++++++++:+Person(name,+year_of_birth),+university_(university)+%7B%7D%0A%0A++++const+std::string%26+University()+const+%7B+return+university_%3B+%7D%0A++++void+Introduce()+const+%7B%0A++++++++std::cout+%3C%3C+%22Hello,+I!'m+%22+%3C%3C+Name()+%3C%3C+%22+from+%22+%3C%3C+university_+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A%0Aprivate:%0A++++std::string+university_%3B%0A%7D%3B%0A%0Aint+main()+%7B%0A++++const+Student+student%7B%22Ivan+Ivanov%22,+2006,+%22ITMO%22%7D%3B%0A++++std::cout+%3C%3C+student.Name()+%3C%3C+!'%5Cn!'%3B++++++++//+%D0%BC%D0%B5%D1%82%D0%BE%D0%B4+Person%0A++++std::cout+%3C%3C+student.AgeIn(2026)+%3C%3C+!'%5Cn!'%3B+++//+%D0%BC%D0%B5%D1%82%D0%BE%D0%B4+Person%0A++++std::cout+%3C%3C+student.University()+%3C%3C+!'%5Cn!'%3B++//+%D0%BC%D0%B5%D1%82%D0%BE%D0%B4+Student%0A++++student.Introduce()%3B++++++++++++++++++++++++//+%D0%BC%D0%B5%D1%82%D0%BE%D0%B4+Student%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/09-inheritance/student-use.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-09-construction-order]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0Aclass+Base+%7B%0Apublic:%0A++++Base()+%7B+std::cout+%3C%3C+%22Base()%5Cn%22%3B+%7D%0A++++~Base()+%7B+std::cout+%3C%3C+%22~Base()%5Cn%22%3B+%7D%0A%7D%3B%0A%0Aclass+Member+%7B%0Apublic:%0A++++Member()+%7B+std::cout+%3C%3C+%22Member()%5Cn%22%3B+%7D%0A++++~Member()+%7B+std::cout+%3C%3C+%22~Member()%5Cn%22%3B+%7D%0A%7D%3B%0A%0Aclass+Derived+:+public+Base+%7B%0Apublic:%0A++++Derived()+%7B+std::cout+%3C%3C+%22Derived()%5Cn%22%3B+%7D%0A++++~Derived()+%7B+std::cout+%3C%3C+%22~Derived()%5Cn%22%3B+%7D%0A%0Aprivate:%0A++++Member+member_%3B%0A%7D%3B%0A%0Aint+main()+%7B%0A++++Derived+derived%3B%0A++++std::cout+%3C%3C+%22work%5Cn%22%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/09-inheritance/construction-order.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-09-protected-access]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%23include+%3Cstring%3E%0A%0Aclass+Person+%7B%0Apublic:%0A++++Person(const+std::string%26+name,+int+year_of_birth)%0A++++++++:+name_(name),+year_of_birth_(year_of_birth)+%7B%7D%0A%0Aprotected:%0A++++std::string+name_%3B%0A++++int+year_of_birth_%3B%0A%7D%3B%0A%0Aclass+Student+:+public+Person+%7B%0Apublic:%0A++++Student(const+std::string%26+name,+int+year_of_birth)%0A++++++++:+Person(name,+year_of_birth)+%7B%7D%0A%0A++++void+Introduce()+const+%7B+std::cout+%3C%3C+%22Hello,+I!'m+%22+%3C%3C+name_+%3C%3C+!'%5Cn!'%3B+%7D%0A++++void+SetYearOfBirth(int+year)+%7B+year_of_birth_+%3D+year%3B+%7D%0A%7D%3B%0A%0Aint+main()+%7B%0A++++Student+student%7B%22Ivan+Ivanov%22,+2006%7D%3B%0A++++student.Introduce()%3B%0A++++student.SetYearOfBirth(3000)%3B++//+Person+%D0%BD%D0%B5+%D0%BC%D0%BE%D0%B6%D0%B5%D1%82+%D1%8D%D1%82%D0%BE+%D0%BF%D1%80%D0%BE%D0%B2%D0%B5%D1%80%D0%B8%D1%82%D1%8C%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/09-inheritance/protected-access.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-09-is-a]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0A%23include+%3Ciostream%3E%0A%23include+%3Cstring%3E%0A%0A%23include+%3Cstring%3E%0A%0Aclass+Person+%7B%0Apublic:%0A++++Person(const+std::string%26+name,+int+year_of_birth)%0A++++++++:+name_(name),+year_of_birth_(year_of_birth)+%7B%7D%0A%0A++++const+std::string%26+Name()+const+%7B+return+name_%3B+%7D%0A++++int+AgeIn(int+year)+const+%7B+return+year+-+year_of_birth_%3B+%7D%0A%0Aprivate:%0A++++std::string+name_%3B%0A++++int+year_of_birth_%3B%0A%7D%3B%0A%0Aclass+Student+:+public+Person+%7B%0Apublic:%0A++++Student(const+std::string%26+name,+int+year_of_birth,%0A++++++++++++const+std::string%26+university)%0A++++++++:+Person(name,+year_of_birth),+university_(university)+%7B%7D%0A%0A++++const+std::string%26+University()+const+%7B+return+university_%3B+%7D%0A++++void+Introduce()+const+%7B%0A++++++++std::cout+%3C%3C+%22Hello,+I!'m+%22+%3C%3C+Name()+%3C%3C+%22+from+%22+%3C%3C+university_+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A%0Aprivate:%0A++++std::string+university_%3B%0A%7D%3B%0A%0Avoid+PrintName(const+Person%26+person)+%7B+std::cout+%3C%3C+person.Name()+%3C%3C+!'%5Cn!'%3B+%7D%0A%0Aint+main()+%7B%0A++++const+Student+student%7B%22Ivan+Ivanov%22,+2006,+%22ITMO%22%7D%3B%0A++++PrintName(student)%3B++++++++++++++//+Student+%E2%80%94+%D1%8D%D1%82%D0%BE+Person%0A++++const+Person%26+person+%3D+student%3B++//+%D1%81%D1%81%D1%8B%D0%BB%D0%BA%D0%B0,+%D0%B1%D0%B5%D0%B7+%D0%BA%D0%BE%D0%BF%D0%B8%D1%80%D0%BE%D0%B2%D0%B0%D0%BD%D0%B8%D1%8F%0A++++std::cout+%3C%3C+person.AgeIn(2026)+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/09-inheritance/is-a.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-09-slicing]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0A%23include+%3Ciostream%3E%0A%23include+%3Cstring%3E%0A%0A%23include+%3Cstring%3E%0A%0Aclass+Person+%7B%0Apublic:%0A++++Person(const+std::string%26+name,+int+year_of_birth)%0A++++++++:+name_(name),+year_of_birth_(year_of_birth)+%7B%7D%0A%0A++++const+std::string%26+Name()+const+%7B+return+name_%3B+%7D%0A++++int+AgeIn(int+year)+const+%7B+return+year+-+year_of_birth_%3B+%7D%0A%0Aprivate:%0A++++std::string+name_%3B%0A++++int+year_of_birth_%3B%0A%7D%3B%0A%0Aclass+Student+:+public+Person+%7B%0Apublic:%0A++++Student(const+std::string%26+name,+int+year_of_birth,%0A++++++++++++const+std::string%26+university)%0A++++++++:+Person(name,+year_of_birth),+university_(university)+%7B%7D%0A%0A++++const+std::string%26+University()+const+%7B+return+university_%3B+%7D%0A++++void+Introduce()+const+%7B%0A++++++++std::cout+%3C%3C+%22Hello,+I!'m+%22+%3C%3C+Name()+%3C%3C+%22+from+%22+%3C%3C+university_+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A%0Aprivate:%0A++++std::string+university_%3B%0A%7D%3B%0A%0Aint+main()+%7B%0A++++const+Student+student%7B%22Ivan+Ivanov%22,+2006,+%22ITMO%22%7D%3B%0A++++const+Person+person+%3D+student%3B++//+%D0%BA%D0%BE%D0%BF%D0%B8%D1%80%D1%83%D0%B5%D1%82%D1%81%D1%8F+%D1%82%D0%BE%D0%BB%D1%8C%D0%BA%D0%BE+%D1%87%D0%B0%D1%81%D1%82%D1%8C+Person%0A++++std::cout+%3C%3C+person.Name()+%3C%3C+!'%5Cn!'%3B%0A++++std::cout+%3C%3C+sizeof(student)+%3C%3C+%22+-%3E+%22+%3C%3C+sizeof(person)+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/09-inheritance/slicing.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-09-rectangle-square]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0Aclass+Rectangle+%7B%0Apublic:%0A++++Rectangle(int+width,+int+height)+:+width_(width),+height_(height)+%7B%7D%0A++++int+Width()+const+%7B+return+width_%3B+%7D%0A++++int+Height()+const+%7B+return+height_%3B+%7D%0A++++void+SetWidth(int+width)+%7B+width_+%3D+width%3B+%7D%0A%0Aprivate:%0A++++int+width_%3B%0A++++int+height_%3B%0A%7D%3B%0A%0Aclass+Square+:+public+Rectangle+%7B%0Apublic:%0A++++explicit+Square(int+side)+:+Rectangle(side,+side)+%7B%7D%0A%7D%3B%0A%0Avoid+DoubleWidth(Rectangle%26+rect)+%7B+rect.SetWidth(rect.Width()+*+2)%3B+%7D%0A%0Aint+main()+%7B%0A++++Square+square%7B2%7D%3B%0A++++DoubleWidth(square)%3B%0A++++std::cout+%3C%3C+square.Width()+%3C%3C+%22+x+%22+%3C%3C+square.Height()+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/09-inheritance/rectangle-square.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-09-square-rectangle]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0Aclass+Square+%7B%0Apublic:%0A++++explicit+Square(int+side)+:+side_(side)+%7B%7D%0A++++int+Side()+const+%7B+return+side_%3B+%7D%0A%0Aprivate:%0A++++int+side_%3B%0A%7D%3B%0A%0Aclass+Rectangle+:+public+Square+%7B%0Apublic:%0A++++Rectangle(int+width,+int+height)+:+Square(width),+height_(height)+%7B%7D%0A++++int+Height()+const+%7B+return+height_%3B+%7D%0A%0Aprivate:%0A++++int+height_%3B%0A%7D%3B%0A%0Aint+Area(const+Square%26+square)+%7B+return+square.Side()+*+square.Side()%3B+%7D%0A%0Aint+main()+%7B%0A++++const+Rectangle+rectangle%7B2,+5%7D%3B%0A++++std::cout+%3C%3C+Area(rectangle)+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/09-inheritance/square-rectangle.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-09-intern-ambiguity-error]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0A%23include+%3Cstring%3E%0A%0A%23include+%3Cstring%3E%0A%0A%23include+%3Cstring%3E%0A%0Aclass+Person+%7B%0Apublic:%0A++++Person(const+std::string%26+name,+int+year_of_birth)%0A++++++++:+name_(name),+year_of_birth_(year_of_birth)+%7B%7D%0A%0A++++const+std::string%26+Name()+const+%7B+return+name_%3B+%7D%0A++++int+AgeIn(int+year)+const+%7B+return+year+-+year_of_birth_%3B+%7D%0A%0Aprivate:%0A++++std::string+name_%3B%0A++++int+year_of_birth_%3B%0A%7D%3B%0A%0Aclass+Employee+:+public+Person+%7B%0Apublic:%0A++++Employee(const+std::string%26+name,+int+year_of_birth,+int+salary)%0A++++++++:+Person(name,+year_of_birth),+salary_(salary)+%7B%7D%0A%0A++++int+Income()+const+%7B+return+salary_%3B+%7D%0A%0Aprivate:%0A++++int+salary_%3B%0A%7D%3B%0A%23include+%3Ciostream%3E%0A%23include+%3Cstring%3E%0A%0A%0A%0Aclass+Student+:+public+Person+%7B%0Apublic:%0A++++Student(const+std::string%26+name,+int+year_of_birth,%0A++++++++++++const+std::string%26+university)%0A++++++++:+Person(name,+year_of_birth),+university_(university)+%7B%7D%0A%0A++++const+std::string%26+University()+const+%7B+return+university_%3B+%7D%0A++++void+Introduce()+const+%7B%0A++++++++std::cout+%3C%3C+%22Hello,+I!'m+%22+%3C%3C+Name()+%3C%3C+%22+from+%22+%3C%3C+university_+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A%0Aprivate:%0A++++std::string+university_%3B%0A%7D%3B%0A%0Aclass+Intern+:+public+Employee,+public+Student+%7B%0Apublic:%0A++++Intern(const+std::string%26+name,+int+year_of_birth,%0A+++++++++++const+std::string%26+university,+int+salary)%0A++++++++:+Employee(name,+year_of_birth,+salary),%0A++++++++++Student(name,+year_of_birth,+university)+%7B%7D%0A%7D%3B%0A%0Aint+main()+%7B%0A++++const+Intern+intern%7B%22Ivan+Ivanov%22,+2006,+%22ITMO%22,+50000%7D%3B%0A++++intern.Introduce()%3B++++++++++++++++++++//+OK:+%D1%82%D0%BE%D0%BB%D1%8C%D0%BA%D0%BE+%D0%B2+Student%0A++++std::cout+%3C%3C+intern.Income()+%3C%3C+!'%5Cn!'%3B++//+OK:+%D1%82%D0%BE%D0%BB%D1%8C%D0%BA%D0%BE+%D0%B2+Employee%0A++++std::cout+%3C%3C+intern.Name()+%3C%3C+!'%5Cn!'%3B++++//+%D0%BE%D1%88%D0%B8%D0%B1%D0%BA%D0%B0:+%D0%BA%D0%B0%D0%BA%D0%BE%D0%B9+Person%3F%0A%7D%0A'),l:'5'),(h:compiler,i:(compiler:clang2310,filters:(binary:'1',binaryObject:'1',execute:'1'),j:1,lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/09-inheritance/intern-ambiguity-error.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" mode="compiler" -->

[godbolt-09-intern-qualified]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%23include+%3Cstring%3E%0A%0A%23include+%3Cstring%3E%0A%0A%23include+%3Cstring%3E%0A%0A%23include+%3Cstring%3E%0A%0Aclass+Person+%7B%0Apublic:%0A++++Person(const+std::string%26+name,+int+year_of_birth)%0A++++++++:+name_(name),+year_of_birth_(year_of_birth)+%7B%7D%0A%0A++++const+std::string%26+Name()+const+%7B+return+name_%3B+%7D%0A++++int+AgeIn(int+year)+const+%7B+return+year+-+year_of_birth_%3B+%7D%0A%0Aprivate:%0A++++std::string+name_%3B%0A++++int+year_of_birth_%3B%0A%7D%3B%0A%0Aclass+Employee+:+public+Person+%7B%0Apublic:%0A++++Employee(const+std::string%26+name,+int+year_of_birth,+int+salary)%0A++++++++:+Person(name,+year_of_birth),+salary_(salary)+%7B%7D%0A%0A++++int+Income()+const+%7B+return+salary_%3B+%7D%0A%0Aprivate:%0A++++int+salary_%3B%0A%7D%3B%0A%23include+%3Ciostream%3E%0A%23include+%3Cstring%3E%0A%0A%0A%0Aclass+Student+:+public+Person+%7B%0Apublic:%0A++++Student(const+std::string%26+name,+int+year_of_birth,%0A++++++++++++const+std::string%26+university)%0A++++++++:+Person(name,+year_of_birth),+university_(university)+%7B%7D%0A%0A++++const+std::string%26+University()+const+%7B+return+university_%3B+%7D%0A++++void+Introduce()+const+%7B%0A++++++++std::cout+%3C%3C+%22Hello,+I!'m+%22+%3C%3C+Name()+%3C%3C+%22+from+%22+%3C%3C+university_+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A%0Aprivate:%0A++++std::string+university_%3B%0A%7D%3B%0A%0Aclass+Intern+:+public+Employee,+public+Student+%7B%0Apublic:%0A++++Intern(const+std::string%26+name,+int+year_of_birth,%0A+++++++++++const+std::string%26+university,+int+salary)%0A++++++++:+Employee(name,+year_of_birth,+salary),%0A++++++++++Student(name,+year_of_birth,+university)+%7B%7D%0A%7D%3B%0A%0Aint+main()+%7B%0A++++const+Intern+intern%7B%22Ivan+Ivanov%22,+2006,+%22ITMO%22,+50000%7D%3B%0A++++const+std::string%26+first+%3D+intern.Employee::Name()%3B%0A++++const+std::string%26+second+%3D+intern.Student::Name()%3B%0A++++std::cout+%3C%3C+first+%3C%3C+%22,+%22+%3C%3C+second+%3C%3C+!'%5Cn!'%3B%0A++++std::cout+%3C%3C+std::boolalpha+%3C%3C+(%26first+%3D%3D+%26second)+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/09-inheritance/intern-qualified.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-09-intern-name]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%23include+%3Cstring%3E%0A%0A%23include+%3Cstring%3E%0A%0A%23include+%3Cstring%3E%0A%0Aclass+Person+%7B%0Apublic:%0A++++Person(const+std::string%26+name,+int+year_of_birth)%0A++++++++:+name_(name),+year_of_birth_(year_of_birth)+%7B%7D%0A%0A++++const+std::string%26+Name()+const+%7B+return+name_%3B+%7D%0A++++int+AgeIn(int+year)+const+%7B+return+year+-+year_of_birth_%3B+%7D%0A%0Aprivate:%0A++++std::string+name_%3B%0A++++int+year_of_birth_%3B%0A%7D%3B%0A%0Aclass+Employee+:+public+Person+%7B%0Apublic:%0A++++Employee(const+std::string%26+name,+int+year_of_birth,+int+salary)%0A++++++++:+Person(name,+year_of_birth),+salary_(salary)+%7B%7D%0A%0A++++int+Income()+const+%7B+return+salary_%3B+%7D%0A%0Aprivate:%0A++++int+salary_%3B%0A%7D%3B%0A%23include+%3Ciostream%3E%0A%23include+%3Cstring%3E%0A%0A%0A%0Aclass+Student+:+public+Person+%7B%0Apublic:%0A++++Student(const+std::string%26+name,+int+year_of_birth,%0A++++++++++++const+std::string%26+university)%0A++++++++:+Person(name,+year_of_birth),+university_(university)+%7B%7D%0A%0A++++const+std::string%26+University()+const+%7B+return+university_%3B+%7D%0A++++void+Introduce()+const+%7B%0A++++++++std::cout+%3C%3C+%22Hello,+I!'m+%22+%3C%3C+Name()+%3C%3C+%22+from+%22+%3C%3C+university_+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A%0Aprivate:%0A++++std::string+university_%3B%0A%7D%3B%0A%0Aclass+Intern+:+public+Employee,+public+Student+%7B%0Apublic:%0A++++Intern(const+std::string%26+name,+int+year_of_birth,%0A+++++++++++const+std::string%26+university,+int+salary)%0A++++++++:+Employee(name,+year_of_birth,+salary),%0A++++++++++Student(name,+year_of_birth,+university)+%7B%7D%0A%0A++++//+%D0%A1%D0%B0%D0%BC%D0%B8+%D0%B2%D1%8B%D0%B1%D0%B8%D1%80%D0%B0%D0%B5%D0%BC,+%D0%BA%D0%B0%D0%BA%D0%BE%D0%B9+Person+%D0%BE%D1%82%D0%B2%D0%B5%D1%87%D0%B0%D0%B5%D1%82+%D0%B7%D0%B0+%D0%B8%D0%BC%D1%8F%0A++++const+std::string%26+Name()+const+%7B+return+Employee::Name()%3B+%7D%0A%7D%3B%0A%0Aint+main()+%7B%0A++++const+Intern+intern%7B%22Ivan+Ivanov%22,+2006,+%22ITMO%22,+50000%7D%3B%0A++++std::cout+%3C%3C+intern.Name()+%3C%3C+%22:+%22+%3C%3C+intern.Income()+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/09-inheritance/intern-name.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-09-virtual-intern]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%23include+%3Cstring%3E%0A%0A%23include+%3Cstring%3E%0A%0A%23include+%3Cstring%3E%0A%0Aclass+Person+%7B%0Apublic:%0A++++Person(const+std::string%26+name,+int+year_of_birth)%0A++++++++:+name_(name),+year_of_birth_(year_of_birth)+%7B%7D%0A%0A++++const+std::string%26+Name()+const+%7B+return+name_%3B+%7D%0A++++int+AgeIn(int+year)+const+%7B+return+year+-+year_of_birth_%3B+%7D%0A%0Aprivate:%0A++++std::string+name_%3B%0A++++int+year_of_birth_%3B%0A%7D%3B%0A%0Aclass+Employee+:+virtual+public+Person+%7B%0Apublic:%0A++++Employee(const+std::string%26+name,+int+year_of_birth,+int+salary)%0A++++++++:+Person(name,+year_of_birth),+salary_(salary)+%7B%7D%0A%0A++++int+Income()+const+%7B+return+salary_%3B+%7D%0A%0Aprivate:%0A++++int+salary_%3B%0A%7D%3B%0A%0Aclass+Student+:+virtual+public+Person+%7B%0Apublic:%0A++++Student(const+std::string%26+name,+int+year_of_birth,%0A++++++++++++const+std::string%26+university)%0A++++++++:+Person(name,+year_of_birth),+university_(university)+%7B%7D%0A%0A++++const+std::string%26+University()+const+%7B+return+university_%3B+%7D%0A%0Aprivate:%0A++++std::string+university_%3B%0A%7D%3B%0A%0Aclass+Intern+:+public+Employee,+public+Student+%7B%0Apublic:%0A++++Intern(const+std::string%26+name,+int+year_of_birth,%0A+++++++++++const+std::string%26+university,+int+salary)%0A++++++++:+Person(name,+year_of_birth),++//+%D0%BE%D0%B1%D1%89%D0%B8%D0%B9+Person+%D1%81%D0%BE%D0%B7%D0%B4%D0%B0%D1%91%D1%82+Intern%0A++++++++++Employee(name,+year_of_birth,+salary),%0A++++++++++Student(name,+year_of_birth,+university)+%7B%7D%0A%7D%3B%0A%0Aint+main()+%7B%0A++++const+Intern+intern%7B%22Ivan+Ivanov%22,+2006,+%22ITMO%22,+50000%7D%3B%0A++++std::cout+%3C%3C+intern.Name()+%3C%3C+!'%5Cn!'%3B++//+Person+%D0%BE%D0%B4%D0%B8%D0%BD,+%D0%B2%D1%8B%D0%B7%D0%BE%D0%B2+%D0%BE%D0%B4%D0%BD%D0%BE%D0%B7%D0%BD%D0%B0%D1%87%D0%B5%D0%BD%0A++++std::cout+%3C%3C+std::boolalpha%0A++++++++++++++%3C%3C+(%26intern.Employee::Name()+%3D%3D+%26intern.Student::Name())+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/09-inheritance/virtual-intern.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->
