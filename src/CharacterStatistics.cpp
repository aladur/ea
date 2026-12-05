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

#include "CharacterStatistics.h"
#include "Codepoint.h"
#include <cstddef>
#include <cstdint>
#include <array>
#include <vector>
#include <optional>

CharacterStatistics::CharacterStatistics(std::size_t maxValue)
  : maxValue_(maxValue)
{
    const auto blockCount = (maxValue_ % BLOCK_BASE == 0U) ?
        maxValue_ >> BLOCK_BASE :
        (maxValue_ >> BLOCK_BASE) + 1U;

    for (std::size_t i = 0U; i < blockCount; ++i)
    {
        countForCodepoint.push_back(std::nullopt);
    }
}

void CharacterStatistics::Add(Codepoint codepoint)
{
    if (codepoint.Value() <= maxValue_)
    {
        const auto blockIndex = codepoint.Value() >> BLOCK_BASE;

        auto &optBlock = countForCodepoint[blockIndex];
        if (!optBlock.has_value())
        {
            optBlock = std::array<std::size_t, BLOCK_SIZE>{};
        }

        ++optBlock.value()[codepoint.Value() % BLOCK_SIZE];
    }
}

std::vector<Codepoint> CharacterStatistics::GetCodepoints() const
{
    std::vector<Codepoint> result;
    std::uint32_t codepoint = 0U;

    for (const auto &optBlock : countForCodepoint)
    {
        if (optBlock.has_value())
        {
            for (const auto &codepointCount : optBlock.value())
            {
                if (codepointCount != 0U)
                {
                    result.push_back(codepoint);
                }
                ++codepoint;
            }
        }
        else
        {
            codepoint += BLOCK_SIZE;
        }
    }

    return result;
}

std::size_t CharacterStatistics::GetCount(Codepoint codepoint) const
{
    if (codepoint.Value() <= maxValue_)
    {
        const auto blockIndex = codepoint.Value() >> BLOCK_BASE;
        const auto &optBlock = countForCodepoint[blockIndex];

        if (optBlock.has_value())
        {
            return optBlock.value()[codepoint.Value() % BLOCK_SIZE];
        }
    }

    return 0U;
}

std::size_t CharacterStatistics::GetCount() const
{
    std::size_t count = 0U;

    for (const auto &optBlock : countForCodepoint)
    {
        if (optBlock.has_value())
        {
            for (const auto &codepointCount : optBlock.value())
            {
                count += codepointCount;
            }
        }
    }

    return count;
}
