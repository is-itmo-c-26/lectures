"""Проверяет вывод программ, на котором основаны объяснения на слайдах."""

from pathlib import Path
import subprocess
import sys


expected = {
    "max-overloads": "20\n1/2\n",
    # The relative order of pointers to separate string literals is unspecified.
    "max-macro": ("def\n3\n", "abc\n3\n"),
    "max-rational": "1/2\n",
    "max-deduction": "20\n20\n20\n",
    "max-explicit": "20.2\n20.2\n",
    "max-strings": "def\ndef\n",
    "max-lifetime": "30\n20\n",
    "for-each-use": "1\n2\n3\n4\n5\n",
    "explicit-max-use": "20\n",
    "pair-use": "Pair(10, 11.2)\nPair(qwerty, 23)\n",
    "pair-assignment": "Pair(0, 0)\nPair(10, 11.2)\n",
    "pair-conversion": "10 11.25\n",
    "pair-ctad": "Pair(10, 11.2)\nPair(qwerty, 23)\n",
    "box-use": "42\ntrue\n",
    "array-use": "10 0\n3\n",
    "std-array-use": "10 3\ntrue\n",
    "sort-use": "1 1 2 3 \n3 2 1 1 \n",
    "default-argument-use": "0\n",
    "factorial-use": "120\n",
    "fibonacci-use": "55\n",
    "compile-time-limits": "2432902008176640000\n12200160415121876738\n",
    "less-c-strings": "true\n",
    "request-counters": "2 1\n",
    "ordered-pair": "3 3\n",
}

build = Path(sys.argv[1]).resolve()
for name, output in expected.items():
    result = subprocess.run(
        [str(build / name)], capture_output=True, text=True, check=True, timeout=10,
    )
    allowed_outputs = (output,) if isinstance(output, str) else output
    assert result.stdout in allowed_outputs, (name, result.stdout, output)
    assert not result.stderr, (name, result.stderr)

print(f"Проверен вывод {len(expected)} программ.")
