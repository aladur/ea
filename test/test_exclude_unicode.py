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
    GetExpectedPath, CompareWithFile, IsPrepare, EqualsPattern
from dataclasses import dataclass


sys.stdout.reconfigure(encoding='utf-8') # type: ignore[attr-defined] 


def test_exclude_unicode_ebcdic():
    @dataclass
    class FileStemWithExcludes:
        stem: str
        excludes: str

    items = [
        FileStemWithExcludes("example_ebcdic_english_cp037", "U+0085,U+0196,U+0216"),
        FileStemWithExcludes("example_ebcdic_german_cp037",
                             "U+0053,U+0057,U+0085,U+0105,U+0193,U+01D9,U+0505,U+0707,U+0722,U+28C1,U+6159"),
    ]

    for item in items:
        encoding="cp037"
        path = GetExamplesPath() / (item.stem + ".txt")
        expected = GetExpectedPath() / "exclude_unicode" / (item.stem + "_expected.txt")
        params = [
            "--color=never",
            f"--exclude-unicode={item.excludes}",
            f"--encoding={encoding}",
            path,
        ]
        result = Run(params, 0)
        if IsPrepare() and not expected.exists():
            with open(expected, "w", encoding="utf-8") as f:
                f.write(result.stdout)

        EqualsPattern(result.stderr, "")
        CompareWithFile(result.stdout, expected)


def test_exclude_unicode_ebcdic_list():
    @dataclass
    class FileStemWithCount:
        stem: str
        count: int

    items = [
        FileStemWithCount("example_ebcdic_english_cp037", 2),
        FileStemWithCount("example_ebcdic_german_cp037", 10),
    ]

    for item in items:
        encoding="cp037"
        path = GetExamplesPath() / (item.stem + ".txt")
        params = [
            f"--exclude-unicode=list",
            f"--encoding={encoding}",
            path,
        ]
        result = Run(params, 0)

        assert(result.stdout.count(",") == item.count)
