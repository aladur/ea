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

#include "Codepoint.h"
#include "EncodedScanner.h"
#include <utility>
#include <string>
#include <unordered_set>
#include <istream>
#include <iostream>
#include <algorithm>

EncodedScanner::EncodedScanner(std::istream &istream,
            const std::string &fallbackEncoding,
            std::unordered_set<Codepoint> excludeUnicodeCodepoints)
    : istream_(istream)
    , fallbackEncoding_(fallbackEncoding)
    , excludeUnicodeCodepoints_(std::move(excludeUnicodeCodepoints))
    , hasExcludes(!excludeUnicodeCodepoints_.empty())
{
}

bool EncodedScanner::GetNext(Codepoint &codepoint, EncodingType &encodingType,
        std::string &asString)
{
    auto diff = size_ - offset_;
    unsigned size = 0U;

    if (diff < 4U)
    {
        if (diff > 0U)
        {
            std::copy(buffer_.begin() + offset_, buffer_.begin() + size_,
                      buffer_.begin());
        }
        offset_ = 0U;
        size_ = diff;
        if (!istream_.eof() && !istream_.fail())
        {
            istream_.read(buffer_.data() + diff, buffer_.size() - diff);
            size_ += istream_.gcount();
        }
    }

    // Check for UTF-8 encoded character (with min. 2-byte size)
    if (offset_ < size_ && static_cast<signed char>(buffer_[offset_]) < 0)
    {
        Codepoint cp;

        if (TryGetUtf8CharacterFromBuffer(size, cp, false))
        {
            if (!hasExcludes ||
                excludeUnicodeCodepoints_.find(cp) ==
                excludeUnicodeCodepoints_.cend())
            {
                asString = std::string(&buffer_[offset_], size);
                offset_ += size;
                codepoint = cp;
                encodingType = EncodingType::Unicode;

                return true;
            }
        }
    }

    if (offset_ < size_)
    {
        asString.clear();
        asString.push_back(static_cast<char>(buffer_[offset_++]));
        codepoint = Codepoint{static_cast<uint32_t>(asString[0] & 0xFF)};
        encodingType = EncodingType::Fallback;

        return true;
    }

    return false;
}

bool EncodedScanner::TryGetUtf8CharacterFromBuffer(
        unsigned &size, Codepoint &codepoint, bool withSingleByte)
{
    const auto diff = size_ - offset_;
    const auto ch1 = diff >= 1U ? buffer_[offset_] : '\0';

    if (withSingleByte && diff >= 1U && (ch1 & 0x80) == 0x00)
    {
        size = 1U;
        codepoint = Codepoint(ch1 & 0x7FU);
        return true;
    }

    const auto ch2 = diff >= 2U ? buffer_[offset_ + 1U] : '\0';

    if ((ch1 & 0xE0) == 0xC0 && (ch2 & 0xC0) == 0x80)
    {
        size = 2U;
        codepoint = Codepoint((static_cast<uint32_t>(ch1) & 0x1FU) << 6U |
                              (static_cast<uint32_t>(ch2) & 0x3FU));
        return true;
    }

    const auto ch3 = diff >= 3U ? buffer_[offset_ + 2U] : '\0';

    if ((ch1 & 0xF0) == 0xE0 && (ch2 & 0xC0) == 0x80 && (ch3 & 0xC0) == 0x80)
    {
        size = 3U;
        codepoint = Codepoint((static_cast<uint32_t>(ch1) & 0x0FU) << 12U |
                              (static_cast<uint32_t>(ch2) & 0x3FU) << 6U |
                              (static_cast<uint32_t>(ch3) & 0x3FU));
        return true;
    }

    const auto ch4 = diff >= 4U ? buffer_[offset_ + 3U] : '\0';

    if ((ch1 & 0xF8) == 0xF0 && (ch2 & 0xC0) == 0x80 && (ch3 & 0xC0) == 0x80 &&
        (ch4 & 0xC0) == 0x80)
    {
        size = 4U;
        const auto cp = Codepoint((static_cast<uint32_t>(ch1) & 0x07U) << 18U |
                                  (static_cast<uint32_t>(ch2) & 0x3FU) << 12U |
                                  (static_cast<uint32_t>(ch3) & 0x3FU) << 6U |
                                  (static_cast<uint32_t>(ch4) & 0x3FU));
        if (cp <= Unicode::MAX)
        {
            codepoint = cp;
            return true;
        }
    }

    return false;
}

