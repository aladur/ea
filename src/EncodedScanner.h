/*
MIT License

Copyright (c) 2026 Wolfgang Schwotzer

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

#ifndef ENCODEDSCANNER_INCLUDED
#define ENCODEDSCANNER_INCLUDED

#include "Codepoint.h"
#include "TypeDefinitions.h"
#include <cstddef>
#include <optional>
#include <string>
#include <array>
#include <unordered_set>
#include <istream>

class EncodedScanner
{
public:
    EncodedScanner(std::istream &istream,
            const std::string &fallbackEncoding,
            std::unordered_set<Codepoint> excludeUnicodeCodepoints);

    bool GetNext(unsigned &size, Codepoint &codepoint,
            EncodingType &encodingType);

protected:
    std::optional<Codepoint> TryGetUtf8CharacterFromBuffer(
            unsigned &size, bool withSingleByte);

private:
    std::istream &istream_;
    std::string fallbackEncoding_;
    std::array<char, 16384U> buffer_{};
    std::size_t size_{};
    std::size_t offset_{};
    std::unordered_set<Codepoint> excludeUnicodeCodepoints_;
    bool hasFallbackEncoding_{};
    bool hasExcludes{};
};

#endif

