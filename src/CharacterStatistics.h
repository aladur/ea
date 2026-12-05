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

#ifndef CHARACTERSTATISTICS_INCLUDED
#define CHARACTERSTATISTICS_INCLUDED

#include "Codepoint.h"
#include <cstddef>
#include <array>
#include <vector>
#include <optional>

class CharacterStatistics
{
public:
    CharacterStatistics() = default;
    CharacterStatistics(std::size_t maxValue);

    void Add(Codepoint codepoint);
    std::vector<Codepoint> GetCodepoints() const;
    std::size_t GetCount(Codepoint codepoint) const;
    std::size_t GetCount() const;

    // Store the count per codepoint in a sparse array, containing blocks.
    // The size of one block is fixed and a power of 2.
    static constexpr const size_t BLOCK_BASE{8U};
    static constexpr const size_t BLOCK_SIZE{1 << BLOCK_BASE};

private:
    std::size_t maxValue_{0U};
    using T = std::vector<std::optional<std::array<std::size_t, BLOCK_SIZE>>>;
    T countForCodepoint;
};

#endif

