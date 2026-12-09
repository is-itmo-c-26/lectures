"""Проверяет наблюдаемое поведение примеров, используемое в объяснениях."""

from pathlib import Path
import re
import subprocess
import sys
import tempfile


expected = {
    "slicing": "Logger: ready\nDetailedLogger: ready\n",
    "static-binding": "ConsoleLogger\nLogger\n",
    "virtual-dispatch": "ConsoleLogger\nConsoleLogger\n",
    "virtual-file-logger": "started\nfinished\n",
    "virtual-logging-client": "console: started\nconsole: finished\n",
    "file-logger-use": "written to file\n",
    "virtual-destructor": "Base\nDerived\n~Derived\n~Base\n",
    "constructor-dispatch": "Base\nDerived\nBase\n",
    "abstract-use": "console: concrete implementation\n",
    "polymorphic-borrowed": "console: ready\n",
    "polymorphic-manual": "console: ready\n",
    "polymorphic-owned": "console: ready\n",
    "non-virtual-interface": "[log] started\n[log] finished\n",
    "virtual-friend": "(2, 3)\n",
    "logging-task-console": "started\nfinished\n",
    "logging-task-file": "",
    "virtual-default-arguments": "Derived: 1\nDerived: 2\n",
    "protected-destructor-use": "Derived\n",
    "slicing-prevented": "DetailedLogger\n",
    "polymorphic-clone": "30 6\ntrue\n",
    "runtime-logger-choice": "console: started\nconsole: finished\n",
    "cppcon-virtual-call": "10\n",
    "cppcon-nonvirtual-call": "10\n",
}

build = Path(sys.argv[1]).resolve()
with tempfile.TemporaryDirectory(prefix="itmo-lecture10-") as directory:
    for name, output in expected.items():
        result = subprocess.run(
            [str(build / name)], cwd=directory, capture_output=True,
            text=True, check=True, timeout=10,
        )
        assert result.stdout == output, (name, result.stdout, output)
        assert not result.stderr, (name, result.stderr)

    for filename, content in {
        "lecture10.log": "written to file\n",
        "borrowed.log": "ready\n",
        "manual.log": "ready\n",
        "owned.log": "ready\n",
        "task.log": "started\nfinished\n",
        "dispatch.log": "started\nfinished\n",
        "process.log": "started\nfinished\n",
    }.items():
        assert (Path(directory) / filename).read_text() == content, filename

    runtime_file = Path(directory) / "runtime.log"
    assert not runtime_file.exists()
    file_choice = subprocess.run(
        [str(build / "runtime-logger-choice"), "file"], cwd=directory,
        capture_output=True, text=True, check=True, timeout=10,
    )
    assert not file_choice.stdout, file_choice.stdout
    assert not file_choice.stderr, file_choice.stderr
    assert runtime_file.read_text() == "started\nfinished\n"

    for name, pattern in {
        "vptr-size": r"Plain: [1-9]\d*\nPolymorphic: [1-9]\d*\n",
    }.items():
        layout = subprocess.run(
            [str(build / name)], cwd=directory, capture_output=True,
            text=True, check=True, timeout=10,
        )
        assert not layout.stderr, layout.stderr
        assert re.fullmatch(pattern, layout.stdout), (name, layout.stdout)

print("Проверены 24 программы, оба режима выбора логгера и восемь файлов журналов.")
