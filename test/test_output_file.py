# MIT License
#
# Copyright (c) 2026 Wolfgang Schwotzer
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in all
# copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
# SOFTWARE.

import sys
import tempfile
from pathlib import Path
from helper_functions import Run, GetExamplesPath, \
    GetExpectedPath, CompareWithFile, IsPrepare, ContainsPattern


sys.stdout.reconfigure(encoding='utf-8') # type: ignore[attr-defined]
subdir = "output_file"


def test_output_file():
    stem = "example_all_categories"
    encoding="cp1252"
    path = GetExamplesPath() / (stem + ".txt")
    expected = GetExpectedPath() / subdir / (stem + "_output_expected.txt")
    output_file = Path(tempfile.gettempdir()) / "output.txt"
    params = [
        "--color=never",
        f"--encoding={encoding}",
        f"--output-file={str(output_file)}",
        path,
    ]
    result = Run(params, 0)
    with open(output_file, encoding="utf-8") as f:
        content = f.read()
    if IsPrepare() and not expected.exists():
        with open(expected, "w", encoding="utf-8") as f:
            f.write(content)

    ContainsPattern(result.stderr, "REPLACEMENT CHARACTER")
    CompareWithFile(content, expected)


def test_output_file_with_bom():
    stem = "example_all_categories"
    encoding="cp1252"
    path = GetExamplesPath() / (stem + ".txt")
    expected = GetExpectedPath() / subdir / (stem + "_output_bom_expected.txt")
    output_file = Path(tempfile.gettempdir()) / "output.txt"
    params = [
        "--color=never",
        f"--encoding={encoding}",
        "--output-bom=yes",
        f"--output-file={str(output_file)}",
        path,
    ]
    result = Run(params, 0)
    with open(output_file, encoding="utf-8") as f:
        content = f.read()
    if IsPrepare() and not expected.exists():
        with open(expected, "w", encoding="utf-8") as f:
            f.write(content)

    ContainsPattern(result.stderr, "REPLACEMENT CHARACTER")
    CompareWithFile(content, expected)


def test_output_file_no_bom():
    stem = "example_all_categories"
    encoding="cp1252"
    path = GetExamplesPath() / (stem + ".txt")
    expected = GetExpectedPath() / subdir / (stem + "_output_no_bom_expected.txt")
    output_file = Path(tempfile.gettempdir()) / "output.txt"
    params = [
        "--color=never",
        f"--encoding={encoding}",
        "--output-bom=no",
        f"--output-file={str(output_file)}",
        path,
    ]
    result = Run(params, 0)
    with open(output_file, encoding="utf-8") as f:
        content = f.read()
    if IsPrepare() and not expected.exists():
        with open(expected, "w", encoding="utf-8") as f:
            f.write(content)

    ContainsPattern(result.stderr, "REPLACEMENT CHARACTER")
    CompareWithFile(content, expected)


def test_output_file_bom_as_input():
    stem = "example_all_categories"
    encoding="cp1252"
    path = GetExamplesPath() / (stem + ".txt")
    expected = GetExpectedPath() / subdir / (stem + "_output_as_input_expected.txt")
    output_file = Path(tempfile.gettempdir()) / "output.txt"
    params = [
        "--color=never",
        f"--encoding={encoding}",
        "--output-bom=as_input",
        f"--output-file={str(output_file)}",
        path,
    ]
    result = Run(params, 0)
    with open(output_file, encoding="utf-8") as f:
        content = f.read()
    if IsPrepare() and not expected.exists():
        with open(expected, "w", encoding="utf-8") as f:
            f.write(content)

    ContainsPattern(result.stderr, "REPLACEMENT CHARACTER")
    CompareWithFile(content, expected)
