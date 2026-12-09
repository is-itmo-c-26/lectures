"""Проверяет наблюдаемое поведение примеров, используемое в объяснениях."""

from datetime import datetime, timezone
from pathlib import Path
import re
import subprocess
import sys
import tempfile


current_year = datetime.now(timezone.utc).year
expected = {
    "inheritance-use": f"Ivan from ITMO\nIvan {current_year - 2007}\n20000\n",
    "person-slicing": f"Ivan {current_year - 2007}\ntrue\nfalse\n",
    "lifetime-order": "Base\nMember\nDerived\n~Derived\n~Member\n~Base\n",
    "rectangle-square": "8 4\n",
    "diamond-use": "Ivan from ITMO\nIvan\nIvan\nfalse\n70000\n",
    "name-ambiguity": "50000\n20000\n70000\n",
    "virtual-inheritance": "42\ntrue\n",
    "composition-use": "20\n10\ntrue\n",
    "overload-using": "Derived int: 42\nBase text: hello\n",
}

build = Path(sys.argv[1]).resolve()
with tempfile.TemporaryDirectory(prefix="itmo-lecture09-") as directory:
    for name, output in expected.items():
        result = subprocess.run(
            [str(build / name)], cwd=directory, capture_output=True,
            text=True, check=True, timeout=10,
        )
        assert result.stdout == output, (name, result.stdout, output)
        assert not result.stderr, (name, result.stderr)

    for name, pattern in {
        "object-layout": r"Person: [1-9]\d*\nStudent: [1-9]\d*\nScholarshipStudent: [1-9]\d*\n",
    }.items():
        layout = subprocess.run(
            [str(build / name)], cwd=directory, capture_output=True,
            text=True, check=True, timeout=10,
        )
        assert not layout.stderr, layout.stderr
        assert re.fullmatch(pattern, layout.stdout), (name, layout.stdout)

print("Проверены 10 программ к лекции о наследовании.")
