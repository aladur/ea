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

#ifndef TYPEDEFINITIONS_INCLUDED
#define TYPEDEFINITIONS_INCLUDED

#include "Codepoint.h"
#include <cstdint>

namespace Color
{
    extern const char* RESET;
    extern const char* RED;
    extern const char* GREEN;
    extern const char* YELLOW;
    extern const char* BLUE;
    extern const char* MAGENTA;
    extern const char* CYAN;
    extern const char* BOLD;
}

namespace Utf8
{
    extern const char* BOM;
    extern const char* DOTTED_CIRCLE;
    extern const char* DOTTED_SQUARE;
    extern const char* REPLACEMENT_CHARACTER;
}

namespace Unicode
{
    extern const Codepoint MAX;
}

enum class EncodingType : std::uint8_t
{
    Control,
    Ascii,
    Unicode,
    Fallback,
    Indeterminate,
};

// Bitfield enum to store multiple encoding types.
enum class EncodingTypes : std::uint8_t
{
    None = 0U,
    Control = 1U,
    Ascii = 2U,
    Unicode = 4U,
    Fallback = 8U,
    Indeterminate = 16U,
    Empty = 32U,
    All = Control | Ascii | Unicode | Fallback | Indeterminate | Empty,
};

enum class ColorMode : std::uint8_t
{
    Never,
    Auto,
    Always,
};

enum class BomType : std::uint8_t
{
    None,
    Utf8,
    Utf16LE,
    Utf16BE,
    Utf32LE,
    Utf32BE,
};

enum class OutputBomMode : std::uint8_t
{
    No,
    Yes,
    AsInput,
};

enum class StatisticsMode : std::uint8_t
{
    None,
    Brief,
    Normal,
    Full,
};

struct TypedCodepoint
{
    Codepoint codepoint{};
    EncodingType type{};
};

#endif

