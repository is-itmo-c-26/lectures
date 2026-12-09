---
title: "Лекция 9. Наследование"
---

::: {.content-visible unless-format="revealjs"}

[Открыть слайды](../slides/lectures/09-inheritance.html){.btn .btn-outline-primary target="_blank"}

:::

## План лекции

- Наследование: базовый класс, доступ, конструкторы и память
- Геометрические фигуры и контракт базового класса
- Множественное наследование, ромб, композиция и `final` у класса

## Базовый класс: Person

```{.cpp filename="person.hpp"}
{{< include ../examples/09-inheritance/person.hpp >}}
```

## Наследование

**Наследование** — принцип ООП, позволяющий создавать новые классы на основе существующих, перенимая их свойства и поведение и дополняя или уточняя их. Так формируется иерархия классов — от более общих понятий к более частным.

- **Базовый класс** — родитель; **производный класс** — наследник.
- В C++ объект наследника содержит подобъекты базовых классов. Доступ к их членам определяется правилами языка.
- Публичное наследование моделирует отношение **is-a**: «студент является человеком».
- Повторное использование кода — следствие, но само по себе не причина наследования.

## Производный класс: Student

```{.cpp filename="student.hpp" code-line-numbers="5|7-9|11-14"}
{{< include ../examples/09-inheritance/student.hpp >}}
```

`Person(...)` инициализирует базовый подобъект. Метод `name()` доступен через публичный интерфейс.

## Доступ при публичном наследовании

Для `class Student : public Person`:

| Член `Person` | В методах `Person` | В методах `Student` | Внешний код через `Student` |
|---|---|---|---|
| `public` | Да | Да | Да |
| `protected` | Да | Да | Нет |
| `private` | Да | Нет | Нет |

Закрытые поля входят в подобъект `Person`, но `Student` работает с ними через доступные методы `Person`.

## Модификатор наследования

| Наследование | `public`-члены базового класса в наследнике | `protected`-члены базового класса в наследнике |
|---|---|---|
| `public` | `public` | `protected` |
| `protected` | `protected` | `protected` |
| `private` | `private` | `private` |

- По умолчанию `class` наследуется как `private`, `struct` — как `public`.

## private остаётся private

```{.cpp filename="access-error.cpp" code-line-numbers="7"}
{{< include ../examples/09-inheritance/access-error.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-09-access-error]{aria-label="Open in Compiler Explorer"}

**Не компилируется:** `name_` — закрытое поле `Person`. Здесь нужно вызвать публичный метод `name()`.

`using Person::Person` позволяет использовать конструкторы базового класса для создания `Student`.

## Порядок конструкторов и деструкторов

:::: {.columns}
::: {.column width="62%"}

```{.cpp filename="lifetime-order.cpp"}
{{< include ../examples/09-inheritance/lifetime-order.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-09-lifetime-order]{aria-label="Open in Compiler Explorer"}

:::
::: {.column width="38%"}

```text
Base
Member
Derived
~Derived
~Member
~Base
```

Базовые подобъекты → поля → тело конструктора.

Разрушение — в обратном порядке.

Базовые подобъекты и поля инициализируются в порядке объявления, а не записи в списке инициализации.

:::
::::

## Несколько уровней наследования

:::: {.columns}
::: {.column width="62%"}

```{.cpp filename="scholarship-student.hpp"}
{{< include ../examples/09-inheritance/scholarship-student.hpp >}}
```

:::
::: {.column width="38%"}

![](../assets/09-inheritance/student-hierarchy.svg){width="450" fig-alt="Иерархия публичного наследования: ScholarshipStudent наследуется от Student, а Student — от Person"}

:::
::::

`ScholarshipStudent` является `Student`, а значит, и `Person`.

## is-a: использование через базовый тип

```{.cpp filename="inheritance-use.cpp" code-line-numbers="3-5|8-11"}
{{< include ../examples/09-inheritance/inheritance-use.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-09-inheritance-use]{aria-label="Open in Compiler Explorer"}

Ссылка или указатель на наследника неявно преобразуется к ссылке или указателю на **доступный однозначный базовый класс**. Копии объекта здесь нет.

## Наследование и память

```{.cpp filename="object-layout.cpp"}
{{< include ../examples/09-inheritance/object-layout.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-09-object-layout]{aria-label="Open in Compiler Explorer"}

- `Student` содержит подобъект `Person` и собственное поле `university_`.
- `ScholarshipStudent` добавляет `grant_`.
- `sizeof` зависит от реализации, выравнивания и заполнения; размеры не обязаны просто складываться.
- Преобразование указателя к базовому классу при необходимости корректирует адрес.

## Объект наследника в памяти

![Person, Student и ScholarshipStudent: вложенные базовые подобъекты и собственные поля](../assets/09-inheritance/single-inheritance-memory.svg){width="1060"}

Базовая часть входит в сам объект наследника. Поля `Person` не копируются заново на каждом уровне иерархии.

Это схема состава объектов. Точные смещения, размеры и отступы между полями зависят от реализации.

## Object slicing

```{.cpp filename="person-slicing.cpp" code-line-numbers="5-6|7,10|11"}
{{< include ../examples/09-inheritance/person-slicing.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-09-person-slicing]{aria-label="Open in Compiler Explorer"}

- `Person copy = student` создаёт отдельный объект: копируются только имя и год рождения. Данные университета и стипендии в него не попадают.
- `&reference == &student` даёт `true`: ссылка обращается к подобъекту `Person` исходного студента. При сравнении указатель на студента преобразуется к указателю на базовый класс.
- `&copy == &reference` даёт `false`: копия — отдельный объект.

## Срезка: что копируется

![](../assets/09-inheritance/slicing-memory.svg){width="1080" fig-alt="Из ScholarshipStudent копируется только подобъект Person; ссылка продолжает обращаться к исходному объекту"}

`Person copy = student` создаёт отдельный объект. Университет и стипендия остаются в `student`, но не попадают в `copy`.

Это схема состава объектов: размеры блоков условны, точные смещения не показаны.

## Геометрические фигуры: исходная задача

Нужно описать круг, треугольник, квадрат и прямоугольник.

![Четыре вида геометрических фигур](../assets/09-inheritance/shapes-task.svg){width="1000"}

- Для каждой фигуры можно вычислить площадь.
- Размеры фигуры можно изменять после создания.

## Иерархия фигур: Square от Rectangle

![Square наследуется от Rectangle, остальные фигуры — от Shape](../assets/09-inheritance/shape-square-from-rectangle.svg){width="900"}


## Квадрат — прямоугольник?

:::: {.columns}
::: {.column width="48%"}

```{.cpp filename="rectangle.hpp" code-line-numbers="7|9-11"}
{{< include ../examples/09-inheritance/rectangle.hpp >}}
```

:::
::: {.column width="52%"}

```{.cpp filename="rectangle-square.cpp" code-line-numbers="6-7|11-13"}
{{< include ../examples/09-inheritance/rectangle-square.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-09-rectangle-square]{aria-label="Open in Compiler Explorer"}

:::
::::


## Иерархия фигур: Rectangle от Square

![Rectangle наследуется от Square, остальные фигуры — от Shape](../assets/09-inheritance/shape-rectangle-from-square.svg){width="900"}


## Наследование и контракт

**Принцип подстановки Лисков:** наследник должен сохранять обещания интерфейса базового класса.

![Square и Rectangle — независимые наследники Shape](../assets/09-inheritance/shape-hierarchy.svg){width="900"}

Для изменяемых фигур с независимыми шириной и высотой квадрат и прямоугольник лучше сделать соседями с общим интерфейсом площади.

Общий интерфейс `Shape` может обещать операцию `area()`: квадрат вычисляет площадь по стороне, прямоугольник — по ширине и высоте. Каждый класс сохраняет собственный инвариант.

## Ещё одна ветвь: Employee

```{.cpp filename="employee.hpp"}
{{< include ../examples/09-inheritance/employee.hpp >}}
```

И сотрудник, и студент являются людьми. Один человек может совмещать обе роли.

## Множественное наследование

```{.cpp filename="intern.hpp" code-line-numbers="5|10-11"}
{{< include ../examples/09-inheritance/intern.hpp >}}
```

Здесь `Intern` содержит два непосредственных базовых подобъекта: `Employee` и `ScholarshipStudent`.

## Ромбовидная иерархия

![](../assets/09-inheritance/diamond.svg){width="900"}


## Ромб: устройство объекта в памяти

![Базовые подобъекты и собственные поля внутри одного Intern](../assets/09-inheritance/diamond-memory.svg){width="960"}

Внутри `Intern` — два отдельных подобъекта `Person`: один в `Employee`, другой в `Student`.

Схема показывает состав объекта. Размеры блоков условны, отступы не показаны.

## Выбор ветви явно

```{.cpp filename="diamond-use.cpp" code-line-numbers="6-10"}
{{< include ../examples/09-inheritance/diamond-use.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-09-diamond-use]{aria-label="Open in Compiler Explorer"}

Сравнение указателей выводит `false`: это разные подобъекты. Квалификация имени выбирает ветвь, но не объединяет состояние.

## Коллизия имен

```{.cpp filename="diamond-error.cpp" code-line-numbers="5"}
{{< include ../examples/09-inheritance/diamond-error.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-09-diamond-error]{aria-label="Open in Compiler Explorer"}

**Не компилируется:** непонятно, для какого из двух подобъектов `Person` вызвать `name()`.

Прямое преобразование `Intern*` в `Person*` по той же причине неоднозначно.

## Совпадающие имена и using

```{.cpp filename="name-ambiguity.cpp" code-line-numbers="12,20|21|13-15,22"}
{{< include ../examples/09-inheritance/name-ambiguity.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-09-name-ambiguity]{aria-label="Open in Compiler Explorer"}

`using` выбирает `Employee::income` для вызова `intern.income()`. Метод второй ветви доступен явно: `intern.Student::income()`. В `total()` складываются результаты обеих функций.

## Виртуальное наследование

:::: {.columns}
::: {.column width="62%"}

```{.cpp filename="virtual-inheritance.cpp" code-line-numbers="7-15"}
{{< include ../examples/09-inheritance/virtual-inheritance.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-09-virtual-inheritance]{aria-label="Open in Compiler Explorer"}

:::
::: {.column width="38%"}

![](../assets/09-inheritance/virtual-inheritance-memory.svg){width="470" fig-alt="Один объект Intern содержит Employee, Student и общий виртуальный подобъект Person с id 42. Преобразования через Employee и Student ведут к одному Person; его инициализирует Intern"}

:::
::::

## Композиция вместо наследования: стек

:::: {.columns}
::: {.column width="48%"}

```{.cpp filename="stack.hpp" code-line-numbers="7-16,19"}
{{< include ../examples/09-inheritance/stack.hpp >}}
```

:::
::: {.column width="52%"}

```{.cpp filename="composition-use.cpp"}
{{< include ../examples/09-inheritance/composition-use.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-09-composition-use]{aria-label="Open in Compiler Explorer"}

:::
::::

Композиция — **has-a relationship** («содержит»): стек содержит вектор и открывает только `push`, `pop`, `top`, `empty`.

Публичное наследование от `std::vector<int>` открыло бы `insert`, `erase` и `operator[]`: клиент мог бы менять элементы в обход вершины стека. Композиция позволяет использовать контейнер, сохранив интерфейс LIFO.

## final: запрет наследования

```{.cpp filename="final-class-error.cpp"}
{{< include ../examples/09-inheritance/final-class-error.cpp >}}
```

[![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-09-final-class-error]{aria-label="Open in Compiler Explorer"}

**Не компилируется:** от класса с `final` нельзя наследоваться.

`final` фиксирует решение автора API: `Square` — законченная реализация, которую нельзя использовать как базовый класс.

В библиотеке фигур новый тип строят от общего `Shape` или через композицию. Попытку расширить `Square` наследованием компилятор отклонит.

[godbolt-09-person-slicing]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Cchrono%3E%0A%23include+%3Cstring%3E%0A%0Aclass+Person+%7B%0Apublic:%0A++++Person(const+std::string%26+name,+unsigned+birth_year)%0A++++++++:+name_(name),+birth_year_(birth_year)+%7B%7D%0A%0A++++unsigned+age()+const+%7B%0A++++++++const+auto+now+%3D+std::chrono::system_clock::now()%3B%0A++++++++const+std::chrono::year_month_day+today%7B%0A++++++++++++std::chrono::floor%3Cstd::chrono::days%3E(now)%7D%3B%0A++++++++return+static_cast%3Cint%3E(today.year())+-+birth_year_%3B%0A++++%7D%0A%0A++++const+std::string%26+name()+const+%7B+return+name_%3B+%7D%0A%0Aprivate:%0A++++std::string+name_%3B%0A++++unsigned+birth_year_%3B%0A%7D%3B%0A%23include+%3Ciostream%3E%0A%0Aclass+Student+:+public+Person+%7B%0Apublic:%0A++++Student(const+std::string%26+name,+unsigned+birth_year,%0A++++++++++++const+std::string%26+university)%0A++++++++:+Person(name,+birth_year),+university_(university)+%7B%7D%0A%0A++++const+std::string%26+university()+const+%7B+return+university_%3B+%7D%0A++++void+hello()+const+%7B%0A++++++++std::cout+%3C%3C+name()+%3C%3C+%22+from+%22+%3C%3C+university_+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A%0Aprivate:%0A++++std::string+university_%3B%0A%7D%3B%0A%0Aclass+ScholarshipStudent+:+public+Student+%7B%0Apublic:%0A++++ScholarshipStudent(const+std::string%26+name,+unsigned+birth_year,%0A+++++++++++++++++++++++const+std::string%26+university,+unsigned+grant)%0A++++++++:+Student(name,+birth_year,+university),+grant_(grant)+%7B%7D%0A%0A++++unsigned+grant()+const+%7B+return+grant_%3B+%7D%0A%0Aprivate:%0A++++unsigned+grant_%3B%0A%7D%3B%0A%23include+%3Ciostream%3E%0A%0Aint+main()+%7B%0A++++ScholarshipStudent+student%7B%22Ivan%22,+2007,+%22ITMO%22,+20000%7D%3B%0A++++Person+copy+%3D+student%3B%0A++++const+Person%26+reference+%3D+student%3B%0A%0A++++std::cout+%3C%3C+copy.name()+%3C%3C+!'+!'+%3C%3C+copy.age()+%3C%3C+!'%5Cn!'%3B%0A++++std::cout+%3C%3C+std::boolalpha+%3C%3C+(%26reference+%3D%3D+%26student)+%3C%3C+!'%5Cn!'%3B%0A++++std::cout+%3C%3C+(%26copy+%3D%3D+%26reference)+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/09-inheritance/person-slicing.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-09-access-error]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Cchrono%3E%0A%23include+%3Cstring%3E%0A%0Aclass+Person+%7B%0Apublic:%0A++++Person(const+std::string%26+name,+unsigned+birth_year)%0A++++++++:+name_(name),+birth_year_(birth_year)+%7B%7D%0A%0A++++unsigned+age()+const+%7B%0A++++++++const+auto+now+%3D+std::chrono::system_clock::now()%3B%0A++++++++const+std::chrono::year_month_day+today%7B%0A++++++++++++std::chrono::floor%3Cstd::chrono::days%3E(now)%7D%3B%0A++++++++return+static_cast%3Cint%3E(today.year())+-+birth_year_%3B%0A++++%7D%0A%0A++++const+std::string%26+name()+const+%7B+return+name_%3B+%7D%0A%0Aprivate:%0A++++std::string+name_%3B%0A++++unsigned+birth_year_%3B%0A%7D%3B%0A%0Aclass+Student+:+public+Person+%7B%0Apublic:%0A++++using+Person::Person%3B%0A++++const+std::string%26+student_name()+const+%7B%0A++++++++return+name_%3B++//+%D0%9E%D1%88%D0%B8%D0%B1%D0%BA%D0%B0:+private-%D1%87%D0%BB%D0%B5%D0%BD+Person.%0A++++%7D%0A%7D%3B%0A'),l:'5'),(h:compiler,i:(compiler:clang2310,filters:(binary:'1',binaryObject:'1',execute:'1'),j:1,lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/09-inheritance/access-error.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" mode="compiler" -->

[godbolt-09-diamond-error]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Cchrono%3E%0A%23include+%3Cstring%3E%0A%0Aclass+Person+%7B%0Apublic:%0A++++Person(const+std::string%26+name,+unsigned+birth_year)%0A++++++++:+name_(name),+birth_year_(birth_year)+%7B%7D%0A%0A++++unsigned+age()+const+%7B%0A++++++++const+auto+now+%3D+std::chrono::system_clock::now()%3B%0A++++++++const+std::chrono::year_month_day+today%7B%0A++++++++++++std::chrono::floor%3Cstd::chrono::days%3E(now)%7D%3B%0A++++++++return+static_cast%3Cint%3E(today.year())+-+birth_year_%3B%0A++++%7D%0A%0A++++const+std::string%26+name()+const+%7B+return+name_%3B+%7D%0A%0Aprivate:%0A++++std::string+name_%3B%0A++++unsigned+birth_year_%3B%0A%7D%3B%0A%0Aclass+Employee+:+public+Person+%7B%0Apublic:%0A++++Employee(const+std::string%26+name,+unsigned+birth_year,%0A+++++++++++++unsigned+salary)%0A++++++++:+Person(name,+birth_year),+salary_(salary)+%7B%7D%0A%0A++++unsigned+salary()+const+%7B+return+salary_%3B+%7D%0A%0Aprivate:%0A++++unsigned+salary_%3B%0A%7D%3B%0A%0A%23include+%3Ciostream%3E%0A%0Aclass+Student+:+public+Person+%7B%0Apublic:%0A++++Student(const+std::string%26+name,+unsigned+birth_year,%0A++++++++++++const+std::string%26+university)%0A++++++++:+Person(name,+birth_year),+university_(university)+%7B%7D%0A%0A++++const+std::string%26+university()+const+%7B+return+university_%3B+%7D%0A++++void+hello()+const+%7B%0A++++++++std::cout+%3C%3C+name()+%3C%3C+%22+from+%22+%3C%3C+university_+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A%0Aprivate:%0A++++std::string+university_%3B%0A%7D%3B%0A%0Aclass+ScholarshipStudent+:+public+Student+%7B%0Apublic:%0A++++ScholarshipStudent(const+std::string%26+name,+unsigned+birth_year,%0A+++++++++++++++++++++++const+std::string%26+university,+unsigned+grant)%0A++++++++:+Student(name,+birth_year,+university),+grant_(grant)+%7B%7D%0A%0A++++unsigned+grant()+const+%7B+return+grant_%3B+%7D%0A%0Aprivate:%0A++++unsigned+grant_%3B%0A%7D%3B%0A%0Aclass+Intern+:+public+Employee,+public+ScholarshipStudent+%7B%0Apublic:%0A++++Intern(const+std::string%26+name,+unsigned+birth_year,%0A+++++++++++const+std::string%26+university,+unsigned+grant,%0A+++++++++++unsigned+salary)%0A++++++++:+Employee(name,+birth_year,+salary),%0A++++++++++ScholarshipStudent(name,+birth_year,+university,+grant)+%7B%7D%0A%7D%3B%0A%0Aint+main()+%7B%0A++++Intern+intern%7B%22Ivan%22,+2007,+%22ITMO%22,+20000,+50000%7D%3B%0A++++std::cout+%3C%3C+intern.name()+%3C%3C+!'%5Cn!'%3B++//+%D0%94%D0%B2%D0%B0+%D0%BF%D0%BE%D0%B4%D0%BE%D0%B1%D1%8A%D0%B5%D0%BA%D1%82%D0%B0+Person.%0A%7D%0A'),l:'5'),(h:compiler,i:(compiler:clang2310,filters:(binary:'1',binaryObject:'1',execute:'1'),j:1,lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/09-inheritance/diamond-error.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" mode="compiler" -->

[godbolt-09-diamond-use]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Cchrono%3E%0A%23include+%3Cstring%3E%0A%0Aclass+Person+%7B%0Apublic:%0A++++Person(const+std::string%26+name,+unsigned+birth_year)%0A++++++++:+name_(name),+birth_year_(birth_year)+%7B%7D%0A%0A++++unsigned+age()+const+%7B%0A++++++++const+auto+now+%3D+std::chrono::system_clock::now()%3B%0A++++++++const+std::chrono::year_month_day+today%7B%0A++++++++++++std::chrono::floor%3Cstd::chrono::days%3E(now)%7D%3B%0A++++++++return+static_cast%3Cint%3E(today.year())+-+birth_year_%3B%0A++++%7D%0A%0A++++const+std::string%26+name()+const+%7B+return+name_%3B+%7D%0A%0Aprivate:%0A++++std::string+name_%3B%0A++++unsigned+birth_year_%3B%0A%7D%3B%0A%0Aclass+Employee+:+public+Person+%7B%0Apublic:%0A++++Employee(const+std::string%26+name,+unsigned+birth_year,%0A+++++++++++++unsigned+salary)%0A++++++++:+Person(name,+birth_year),+salary_(salary)+%7B%7D%0A%0A++++unsigned+salary()+const+%7B+return+salary_%3B+%7D%0A%0Aprivate:%0A++++unsigned+salary_%3B%0A%7D%3B%0A%0A%23include+%3Ciostream%3E%0A%0Aclass+Student+:+public+Person+%7B%0Apublic:%0A++++Student(const+std::string%26+name,+unsigned+birth_year,%0A++++++++++++const+std::string%26+university)%0A++++++++:+Person(name,+birth_year),+university_(university)+%7B%7D%0A%0A++++const+std::string%26+university()+const+%7B+return+university_%3B+%7D%0A++++void+hello()+const+%7B%0A++++++++std::cout+%3C%3C+name()+%3C%3C+%22+from+%22+%3C%3C+university_+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A%0Aprivate:%0A++++std::string+university_%3B%0A%7D%3B%0A%0Aclass+ScholarshipStudent+:+public+Student+%7B%0Apublic:%0A++++ScholarshipStudent(const+std::string%26+name,+unsigned+birth_year,%0A+++++++++++++++++++++++const+std::string%26+university,+unsigned+grant)%0A++++++++:+Student(name,+birth_year,+university),+grant_(grant)+%7B%7D%0A%0A++++unsigned+grant()+const+%7B+return+grant_%3B+%7D%0A%0Aprivate:%0A++++unsigned+grant_%3B%0A%7D%3B%0A%0Aclass+Intern+:+public+Employee,+public+ScholarshipStudent+%7B%0Apublic:%0A++++Intern(const+std::string%26+name,+unsigned+birth_year,%0A+++++++++++const+std::string%26+university,+unsigned+grant,%0A+++++++++++unsigned+salary)%0A++++++++:+Employee(name,+birth_year,+salary),%0A++++++++++ScholarshipStudent(name,+birth_year,+university,+grant)+%7B%7D%0A%7D%3B%0A%0Aint+main()+%7B%0A++++Intern+intern%7B%22Ivan%22,+2007,+%22ITMO%22,+20000,+50000%7D%3B%0A++++intern.hello()%3B%0A++++std::cout+%3C%3C+intern.Employee::name()+%3C%3C+!'%5Cn!'%3B%0A++++std::cout+%3C%3C+intern.ScholarshipStudent::name()+%3C%3C+!'%5Cn!'%3B%0A++++const+Person*+worker+%3D+static_cast%3Cconst+Employee*%3E(%26intern)%3B%0A++++const+Person*+student+%3D+static_cast%3Cconst+Student*%3E(%26intern)%3B%0A++++std::cout+%3C%3C+std::boolalpha+%3C%3C+(worker+%3D%3D+student)+%3C%3C+!'%5Cn!'%3B%0A++++std::cout+%3C%3C+intern.salary()+%2B+intern.grant()+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/09-inheritance/diamond-use.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-09-final-class-error]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'class+Square+final+%7B%0Apublic:%0A++++explicit+Square(int+side)+:+side_(side)+%7B%7D%0A++++int+area()+const+%7B+return+side_+*+side_%3B+%7D%0A%0Aprivate:%0A++++int+side_%3B%0A%7D%3B%0A%0Aclass+Rectangle+:+public+Square+%7B%7D%3B++//+%D0%9E%D1%88%D0%B8%D0%B1%D0%BA%D0%B0:+Square+%E2%80%94+final.%0A'),l:'5'),(h:compiler,i:(compiler:clang2310,filters:(binary:'1',binaryObject:'1',execute:'1'),j:1,lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/09-inheritance/final-class-error.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" mode="compiler" -->

[godbolt-09-inheritance-use]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Cchrono%3E%0A%23include+%3Cstring%3E%0A%0Aclass+Person+%7B%0Apublic:%0A++++Person(const+std::string%26+name,+unsigned+birth_year)%0A++++++++:+name_(name),+birth_year_(birth_year)+%7B%7D%0A%0A++++unsigned+age()+const+%7B%0A++++++++const+auto+now+%3D+std::chrono::system_clock::now()%3B%0A++++++++const+std::chrono::year_month_day+today%7B%0A++++++++++++std::chrono::floor%3Cstd::chrono::days%3E(now)%7D%3B%0A++++++++return+static_cast%3Cint%3E(today.year())+-+birth_year_%3B%0A++++%7D%0A%0A++++const+std::string%26+name()+const+%7B+return+name_%3B+%7D%0A%0Aprivate:%0A++++std::string+name_%3B%0A++++unsigned+birth_year_%3B%0A%7D%3B%0A%23include+%3Ciostream%3E%0A%0Aclass+Student+:+public+Person+%7B%0Apublic:%0A++++Student(const+std::string%26+name,+unsigned+birth_year,%0A++++++++++++const+std::string%26+university)%0A++++++++:+Person(name,+birth_year),+university_(university)+%7B%7D%0A%0A++++const+std::string%26+university()+const+%7B+return+university_%3B+%7D%0A++++void+hello()+const+%7B%0A++++++++std::cout+%3C%3C+name()+%3C%3C+%22+from+%22+%3C%3C+university_+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A%0Aprivate:%0A++++std::string+university_%3B%0A%7D%3B%0A%0Aclass+ScholarshipStudent+:+public+Student+%7B%0Apublic:%0A++++ScholarshipStudent(const+std::string%26+name,+unsigned+birth_year,%0A+++++++++++++++++++++++const+std::string%26+university,+unsigned+grant)%0A++++++++:+Student(name,+birth_year,+university),+grant_(grant)+%7B%7D%0A%0A++++unsigned+grant()+const+%7B+return+grant_%3B+%7D%0A%0Aprivate:%0A++++unsigned+grant_%3B%0A%7D%3B%0A%0Avoid+greet(const+Student%26+student)+%7B%0A++++student.hello()%3B%0A%7D%0A%0Aint+main()+%7B%0A++++ScholarshipStudent+student%7B%22Ivan%22,+2007,+%22ITMO%22,+20000%7D%3B%0A++++greet(student)%3B%0A++++const+Person%26+person+%3D+student%3B%0A++++std::cout+%3C%3C+person.name()+%3C%3C+!'+!'+%3C%3C+person.age()+%3C%3C+!'%5Cn!'%3B%0A++++std::cout+%3C%3C+student.grant()+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/09-inheritance/inheritance-use.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-09-lifetime-order]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0Astruct+Member+%7B%0A++++Member()+%7B+std::cout+%3C%3C+%22Member%5Cn%22%3B+%7D%0A++++~Member()+%7B+std::cout+%3C%3C+%22~Member%5Cn%22%3B+%7D%0A%7D%3B%0A%0Astruct+Base+%7B%0A++++Base()+%7B+std::cout+%3C%3C+%22Base%5Cn%22%3B+%7D%0A++++~Base()+%7B+std::cout+%3C%3C+%22~Base%5Cn%22%3B+%7D%0A%7D%3B%0A%0Astruct+Derived+:+Base+%7B%0A++++Member+member%3B%0A++++Derived()+%7B+std::cout+%3C%3C+%22Derived%5Cn%22%3B+%7D%0A++++~Derived()+%7B+std::cout+%3C%3C+%22~Derived%5Cn%22%3B+%7D%0A%7D%3B%0A%0Aint+main()+%7B%0A++++Derived+object%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/09-inheritance/lifetime-order.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-09-name-ambiguity]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0Astruct+Employee+%7B%0A++++unsigned+income()+const+%7B+return+50000%3B+%7D%0A%7D%3B%0A%0Astruct+Student+%7B%0A++++unsigned+income()+const+%7B+return+20000%3B+%7D%0A%7D%3B%0A%0Astruct+Intern+:+Employee,+Student+%7B%0A++++using+Employee::income%3B%0A++++unsigned+total()+const+%7B%0A++++++++return+Employee::income()+%2B+Student::income()%3B%0A++++%7D%0A%7D%3B%0A%0Aint+main()+%7B%0A++++Intern+intern%3B%0A++++std::cout+%3C%3C+intern.income()+%3C%3C+!'%5Cn!'%3B++++++++++//+50000%0A++++std::cout+%3C%3C+intern.Student::income()+%3C%3C+!'%5Cn!'%3B+//+20000%0A++++std::cout+%3C%3C+intern.total()+%3C%3C+!'%5Cn!'%3B+++++++++++//+70000%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/09-inheritance/name-ambiguity.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-09-object-layout]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Cchrono%3E%0A%23include+%3Cstring%3E%0A%0Aclass+Person+%7B%0Apublic:%0A++++Person(const+std::string%26+name,+unsigned+birth_year)%0A++++++++:+name_(name),+birth_year_(birth_year)+%7B%7D%0A%0A++++unsigned+age()+const+%7B%0A++++++++const+auto+now+%3D+std::chrono::system_clock::now()%3B%0A++++++++const+std::chrono::year_month_day+today%7B%0A++++++++++++std::chrono::floor%3Cstd::chrono::days%3E(now)%7D%3B%0A++++++++return+static_cast%3Cint%3E(today.year())+-+birth_year_%3B%0A++++%7D%0A%0A++++const+std::string%26+name()+const+%7B+return+name_%3B+%7D%0A%0Aprivate:%0A++++std::string+name_%3B%0A++++unsigned+birth_year_%3B%0A%7D%3B%0A%23include+%3Ciostream%3E%0A%0Aclass+Student+:+public+Person+%7B%0Apublic:%0A++++Student(const+std::string%26+name,+unsigned+birth_year,%0A++++++++++++const+std::string%26+university)%0A++++++++:+Person(name,+birth_year),+university_(university)+%7B%7D%0A%0A++++const+std::string%26+university()+const+%7B+return+university_%3B+%7D%0A++++void+hello()+const+%7B%0A++++++++std::cout+%3C%3C+name()+%3C%3C+%22+from+%22+%3C%3C+university_+%3C%3C+!'%5Cn!'%3B%0A++++%7D%0A%0Aprivate:%0A++++std::string+university_%3B%0A%7D%3B%0A%0Aclass+ScholarshipStudent+:+public+Student+%7B%0Apublic:%0A++++ScholarshipStudent(const+std::string%26+name,+unsigned+birth_year,%0A+++++++++++++++++++++++const+std::string%26+university,+unsigned+grant)%0A++++++++:+Student(name,+birth_year,+university),+grant_(grant)+%7B%7D%0A%0A++++unsigned+grant()+const+%7B+return+grant_%3B+%7D%0A%0Aprivate:%0A++++unsigned+grant_%3B%0A%7D%3B%0A%0Aint+main()+%7B%0A++++std::cout+%3C%3C+%22Person:+%22+%3C%3C+sizeof(Person)+%3C%3C+!'%5Cn!'%3B%0A++++std::cout+%3C%3C+%22Student:+%22+%3C%3C+sizeof(Student)+%3C%3C+!'%5Cn!'%3B%0A++++std::cout+%3C%3C+%22ScholarshipStudent:+%22+%3C%3C+sizeof(ScholarshipStudent)%0A++++++++++++++%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/09-inheritance/object-layout.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-09-rectangle-square]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%0Aclass+Rectangle+%7B%0Apublic:%0A++++int+width()+const+%7B+return+width_%3B+%7D%0A++++int+height()+const+%7B+return+height_%3B+%7D%0A++++void+set_width(int+value)+%7B+width_+%3D+value%3B+%7D%0A%0Aprivate:%0A++++int+width_+%3D+4%3B%0A++++int+height_+%3D+4%3B%0A%7D%3B%0A%23include+%3Ciostream%3E%0A%0Astruct+Square+:+Rectangle+%7B%7D%3B%0A%0Avoid+double_width(Rectangle%26+rectangle)+%7B%0A++++rectangle.set_width(rectangle.width()+*+2)%3B%0A%7D%0A%0Aint+main()+%7B%0A++++Square+square%3B%0A++++double_width(square)%3B%0A++++std::cout+%3C%3C+square.width()+%3C%3C+!'+!'+%3C%3C+square.height()+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/09-inheritance/rectangle-square.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-09-virtual-inheritance]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ciostream%3E%0A%0Astruct+Person+%7B%0A++++explicit+Person(unsigned+id)+:+id(id)+%7B%7D%0A++++unsigned+id%3B%0A%7D%3B%0Astruct+Employee+:+virtual+Person+%7B%0A++++Employee()+:+Person(1)+%7B%7D%0A%7D%3B%0Astruct+Student+:+virtual+Person+%7B%0A++++Student()+:+Person(2)+%7B%7D%0A%7D%3B%0Astruct+Intern+:+Employee,+Student+%7B%0A++++Intern()+:+Person(42)+%7B%7D%0A%7D%3B%0A%0Aint+main()+%7B%0A++++Intern+intern%3B%0A++++const+Person*+worker+%3D+static_cast%3Cconst+Employee*%3E(%26intern)%3B%0A++++const+Person*+student+%3D+static_cast%3Cconst+Student*%3E(%26intern)%3B%0A++++std::cout+%3C%3C+intern.id+%3C%3C+!'%5Cn!'%3B%0A++++std::cout+%3C%3C+std::boolalpha+%3C%3C+(worker+%3D%3D+student)+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/09-inheritance/virtual-inheritance.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->

[godbolt-09-composition-use]: <https://godbolt.org/#g:!((g:!((h:codeEditor,i:(j:1,lang:c%2B%2B,options:(compileOnChange:'0'),source:'%23include+%3Ccassert%3E%0A%23include+%3Cvector%3E%0A%0Aclass+IntStack+%7B%0Apublic:%0A++++void+push(int+value)+%7B+data_.push_back(value)%3B+%7D%0A++++void+pop()+%7B%0A++++++++assert(!!empty())%3B%0A++++++++data_.pop_back()%3B%0A++++%7D%0A++++int+top()+const+%7B%0A++++++++assert(!!empty())%3B%0A++++++++return+data_.back()%3B%0A++++%7D%0A++++bool+empty()+const+%7B+return+data_.empty()%3B+%7D%0A%0Aprivate:%0A++++std::vector%3Cint%3E+data_%3B%0A%7D%3B%0A%23include+%3Ciostream%3E%0A%0Aint+main()+%7B%0A++++IntStack+stack%3B%0A++++stack.push(10)%3B%0A++++stack.push(20)%3B%0A++++std::cout+%3C%3C+stack.top()+%3C%3C+!'%5Cn!'%3B%0A++++stack.pop()%3B%0A++++std::cout+%3C%3C+stack.top()+%3C%3C+!'%5Cn!'%3B%0A++++stack.pop()%3B%0A++++std::cout+%3C%3C+std::boolalpha+%3C%3C+stack.empty()+%3C%3C+!'%5Cn!'%3B%0A%7D%0A'),l:'5'),(h:executor,i:(compilationPanelShown:'0',compiler:clang2310,compilerOutShown:'0',lang:c%2B%2B,libs:!(),options:'-std%3Dc%2B%2B20+-O0+-Wall+-Wextra+-pedantic',source:1,tree:0),l:'5')),l:'2')),version:4>
<!-- godbolt source="../examples/09-inheritance/composition-use.cpp" compiler="clang2310" options="-std=c++20 -O0 -Wall -Wextra -pedantic" -->
