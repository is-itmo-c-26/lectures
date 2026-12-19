"""Проверяет ошибочный вызов из комментария, используя тот же исходник."""

from pathlib import Path
import re
import subprocess
import sys
import tempfile


compiler, source_name, statement, diagnostic = sys.argv[1:]
source = Path(source_name).resolve()
code, count = re.subn(
    r"(?m)^(\s*)// " + re.escape(statement),
    lambda match: match.group(1) + statement,
    source.read_text(),
)
assert count == 1, (source, statement, count)
with tempfile.TemporaryDirectory(prefix="lecture-12-error-") as temporary:
    example = Path(temporary) / source.name
    example.write_text(code)
    result = subprocess.run(
        [compiler, "-std=c++23", "-Wall", "-Wextra", "-pedantic",
         "-I", str(source.parent), "-fsyntax-only", str(example)],
        capture_output=True, text=True, timeout=30,
    )
    assert result.returncode != 0, f"Unexpected successful compilation: {source}"
    assert diagnostic in result.stderr, result.stderr
