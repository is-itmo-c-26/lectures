# Project instructions

## Lectures and articles

- A lecture lives in `lectures/NN-name.md` and is rendered twice: as a website page and as a Reveal.js deck. Keep writing lectures as sequences of `##` slides.
- Do not add speaker notes to any lecture or lecture template: no `::: {.notes}` blocks, HTML speaker notes, or equivalent hidden presenter-only content. Put essential explanations in the visible slide content; omit teaching prompts and presentation instructions.
- An article lives in `articles/NN-name.md` and is rendered only as a website page. Use articles for practical notes — environment setup, tooling, recipes — that nobody presents from a stage. The slides profile excludes `articles/*.md`; keep it that way.
- Give every article a `title`, a one-sentence `description` and an `author` list in the front matter. Each author entry carries `name` and, when there is one, a `url` to reach them.
- Store article images under `assets/articles/<article-name>/` and article code under `examples/articles/<article-name>/`, where `<article-name>` matches the article filename without the `.md` extension. Reference them from the article with `../assets/...` and `../examples/...`, because Quarto resolves these paths relative to the document.
- The navbar carries the top-level navigation — Главная, Лекции, Статьи — because a page only ever shows one sidebar. Point a navbar entry at the first page of its section and add a new one whenever a new section appears.
- Lectures and articles have separate sidebars in `_quarto.yml`, `lectures` and `articles`. Previous/next arrows only walk within one sidebar, so keeping the lists apart is what stops a reader from paging from a lecture into an article. Never list an article in the `lectures` sidebar.
- Set `page-navigation: false` in an article's front matter: arrows belong to lectures.
- An article that splits into several pages keeps one prefix: `articles/01-setup.md` is the entry point and `articles/01-setup-macos.md` and its siblings are the branches. Give the entry point a `section` with an `href` in the sidebar and nest the branches under it. Shared images and code go under the entry point's name, `assets/articles/01-setup/` and `examples/articles/01-setup/`; images that belong to one branch live under that branch's name.
- Register a new article in two places: the `Статьи` section of the `articles` sidebar in `_quarto.yml` and the list on `index.md`.
- Video pages live in `videos/`, are rendered only as website pages, and belong only to the `videos` sidebar. Register new video pages in that sidebar and in the video list on `videos/index.md`; never include them in the slides profile.
- When an article is ported from an external source, keep the original wording and the author's voice, and fix only outright typos. The front matter `author` list is the credit; do not repeat the authors in the body.
- Write article headings with `##` and `###`. `toc-depth` is 3, so a deeper heading disappears from the table of contents.

## Schedule page

- `schedule.md` stores the timetable as plain Markdown tables and is the only place to edit it. Each `##` heading is a week, each `###` heading is a day, and every table row is `Время | Тип. Преподаватель. Группа`, for example `13:30-15:00 | Практика. Курилов. М3112`. Keep this shape: `assets/schedule/schedule.js` reads the rendered tables from the page, draws the two-week calendar with the type and teacher filters into the empty `::: {#schedule .column-page}` div, and hides the tables. Without JavaScript the tables stay visible.
- The page keeps its own `format.html.css` list in the front matter because a document-level `css` replaces the project list; keep `styles.css` first in it.

## Code examples in lecture slides

- Treat external source files as the source of truth for code shown on slides. Do not duplicate the same example inline in a lecture Markdown file.
- Store examples under `examples/<lecture-name>/`, where `<lecture-name>` matches the lecture filename without the `.md` extension. For example: `examples/00-introduction/hello-world.cpp`. Reference examples and images from a lecture with `../examples/...` and `../assets/...`, because Quarto resolves these paths relative to the document.
- Use lowercase kebab-case filenames that describe the example.
- Include a complete `.cpp` file in a Quarto slide with this form:

  ````markdown
  ```{.cpp filename="hello-world.cpp"}
  {{< include ../examples/00-introduction/hello-world.cpp >}}
  ```
  ````

- Keep the `include` shortcode on its own line. Display the basename through the `filename` attribute.
- Keep slide examples short and focused on one idea. Split a long example into several independently understandable files or slides instead of shrinking the code or relying on a large scroll area.
- Show at most one source file on a slide. Prefer a coherent example in one file; mark an intentionally invalid alternative with a commented-out line and a concrete explanation. When separate files are essential, put them on separate slides.
- Visible slide text must explain the idea, motivation, constraints, consequences, or a non-obvious language rule. Do not narrate code that students can read directly: omit lists of declared variables, parameter names, calls, and other mechanical restatements.
- Do not show or describe what an example program prints on a slide. Omit expected output blocks, comments with printed results, and prose that gives away the output.
- Use `code-line-numbers` when highlighting supports the explanation. Reveal.js supports static ranges such as `code-line-numbers="3-7"` and progressive steps such as `code-line-numbers="|3|4-6|8"`.

## C++ style and validation

- Use C++23 unless a lecture explicitly demonstrates another language version.
- Format examples consistently: four-space indentation, opening braces on the same line, and no unused declarations or parameters.
- Follow the [Google C++ Style Guide](https://google.github.io/styleguide/cppguide.html) in every example, inline snippet and slide: `CamelCase` functions, `lower_case` variables, `kCamelCase` constants, no indentation inside a namespace, a `}  // namespace name` closing comment, lines within 80 columns. The lab repositories check the same naming with clang-tidy, so an example that breaks it teaches students to fail CI.
- Integer types follow the same guide: `int` by default, `std::size_t` for sizes and indices, and `std::int64_t` or `std::uint64_t` from `<cstdint>` when 64 bits are required. Do not write `long`, `long long`, `unsigned long long` or `unsigned` parameters in examples; unsigned types are for modular arithmetic and bit patterns only.
- There is no lecture on casts yet, and lecture 1 introduces explicit conversion in the C-style form. Keep existing C-style casts as they are and do not explain or mention the difference from `static_cast` anywhere a student can see it.
- When an example breaks one of these rules on purpose (bad style to critique, a dangling `else`, a standard library name such as `signal`, a demonstration of the built-in `long` types), record that in an HTML comment in the lecture Markdown directly above the code fence that includes the example. Never put such a note into the example file: the file is shown verbatim on the slide and in Compiler Explorer, and the student is supposed to understand the point from the lecture, not from a maintainer's note.
- Keep short functions on several lines even though clang-format with the Google style would collapse them: slides highlight lines, and a one-line body hides the structure.
- Prefer `int main()` unless command-line arguments are actually used.
- Examples intended to compile must pass Clang with `-std=c++23 -Wall -Wextra -pedantic` without warnings.
- If an example intentionally does not compile or intentionally demonstrates undefined or dangerous behavior, explain that fact clearly in the visible slide content and do not present it as a runnable example. Use a concrete explanation of the error or behavior rather than a generic label such as "Опасный пример".
- After changing an external example:
  1. compile it with Clang using the course flags;
  2. run it when it has meaningful runtime behavior;
  3. render the affected lecture with the slides profile;
  4. verify that the rendered slide contains the filename and the current source.

## Compiler Explorer links

- Add Godbolt links only when students benefit from editing or running the example interactively.
- A Godbolt permalink must contain the same source as the external `.cpp` file, use Clang and C++20, and open an executor panel when runtime output matters.
- Use a Markdown reference link whose definition has this form:

  ```markdown
  [godbolt-example-name]: <generated-url>
  <!-- godbolt source="../examples/lecture/example.cpp" compiler="clang2310" options="-std=c++20 -O0" -->
  ```

- `scripts/update-godbolt-links.mjs` scans the Markdown files in `lectures/`, generates a self-contained Godbolt URL from each complete backing `.cpp` file, and moves its image button immediately after that example's closing code fence. Quarto runs it through `project.pre-render`, so rendering refreshes every registered URL and preserves the order code → button → explanation automatically.
- Treat a change to a `.cpp` file referenced by Godbolt as incomplete until the generator has run and the affected lecture has been rendered. Do not hand-edit the generated URL.
- Prefer self-contained `https://godbolt.org/#...` URLs over `/z/...` short links: the source travels in the URL and is not coupled to Godbolt's short-link storage or routing.
- Do not use `#include <https://...>` as the dfault way to load a course example from GitHub: it depends on publication, network access, and CORS, and leaves the primary editor showing an include directive instead of the directly editable example. It is acceptable for an intentionally external header-only dependency.
- Place the Compiler Explorer link immediately after the corresponding code block and render it as the compact image link below; do not expose a long encoded client-state URL on a slide.

  ```markdown
  [![](../assets/compiler-explorer.svg){.godbolt-link-image width="32"}][godbolt-example-name]{aria-label="Open in Compiler Explorer"}
  ```
