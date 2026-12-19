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
from helper_functions import Run, GetExamplesPath, \
    IsPrepare, EqualsPattern, ContainsPattern


sys.stdout.reconfigure(encoding='utf-8') # type: ignore[attr-defined]


def test_categories_per_line_failure():
    stem = "example_utf8"
    path = GetExamplesPath() / (stem + ".txt")
    options = [ "--count", "--statistics" ]

    for option in options:
        result = Run([ "--categories-per-line", f"{option}", str(path)], 1)
        EqualsPattern(result.stdout, "")
        ContainsPattern(result.stderr, "cannot be used with")


def test_line_number_failure():
    stem = "example_utf8"
    path = GetExamplesPath() / (stem + ".txt")
    options = [ "--count", "--statistics" ]

    for option in options:
        result = Run([ "--line-number", f"{option}", str(path)], 1)
        EqualsPattern(result.stdout, "")
        ContainsPattern(result.stderr, "cannot be used with")


def test_output_bom_failure():
    stem = "example_utf8"
    path = GetExamplesPath() / (stem + ".txt")
    options = [ "--output-bom", "--output-bom=no", "--output-bom=yes", "--output-bom=as_input" ]

    for option in options:
        result = Run([ f"{option}", str(path)], 1)
        EqualsPattern(result.stdout, "")
        ContainsPattern(result.stderr, "only can be used together with")

    result = Run([ "--output-file=o.txt", "--output-bom=invalid", str(path)], 1)
    EqualsPattern(result.stdout, "")
    ContainsPattern(result.stderr, "Undefined")


def test_statistics_failure():
    stem = "example_utf8"
    path = GetExamplesPath() / (stem + ".txt")
    options = [
        "--statistics-mode=brief",
        "--statistics-mode=normal",
        "--statistics-mode=full",
    ]

    for option in options:
        result = Run([ f"{option}", str(path)], 1)
        EqualsPattern(result.stdout, "")
        ContainsPattern(result.stderr, "only can be used together with")

    result = Run([ "--statistics", "--statistics-mode=undefined", str(path)], 1)
    EqualsPattern(result.stdout, "")
    ContainsPattern(result.stderr, "Undefined")
