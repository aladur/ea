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

#ifndef CODEPOINT_INCLUDED
#define CODEPOINT_INCLUDED

#include <cstddef>
#include <cstdint>
#include <ios>
#include <iomanip>
#include <functional>
#include <charconv>
#include <string>
#include <array>
#include <ostream>
#include <iostream>
#include <unicode/uchar.h>

class Codepoint
{
public:
    Codepoint(std::uint32_t value = 0U) noexcept
      : value_(value)
    {
    }

    constexpr std::uint32_t Value() const noexcept
    {
        return value_;
    }

    explicit constexpr operator std::uint32_t() const noexcept
    {
        return value_;
    }

    constexpr operator UChar32() const noexcept
    {
        return value_;
    }

    bool operator< (const Codepoint &cp) const noexcept
    {
        return value_ < cp.value_;
    }

    bool operator<= (const Codepoint &cp) const noexcept
    {
        return value_ <= cp.value_;
    }

    bool operator> (const Codepoint &cp) const noexcept
    {
        return value_ > cp.value_;
    }

    bool operator>= (const Codepoint &cp) const noexcept
    {
        return value_ >= cp.value_;
    }

    bool operator== (const Codepoint &cp) const noexcept
    {
        return value_ == cp.value_;
    }

    bool operator!= (const Codepoint &cp) const noexcept
    {
        return value_ != cp.value_;
    }

    Codepoint &operator++ () noexcept
    {
        value_ += 1;
        return *this;
    }

private:
    std::uint32_t value_{};
};

inline std::ostream& operator<<(std::ostream& os, const Codepoint& cp)
{
    const auto width = (cp.Value() > 0xFFFFU) ? 6U : 4U;

    os << "U+" << std::uppercase << std::setw(width) << std::setfill('0') <<
        std::hex << cp.Value();

    return os;
}

inline std::string to_hex_string(Codepoint cp)
{
    std::string str;
    std::array<char, 10> buf{};
    const auto minDigits = (cp.Value() > 0xFFFFU) ? 6 : 4;

    const auto res =
        std::to_chars(buf.data(), buf.data() + buf.size(), cp.Value(), 16U);
    bool result = (res.ec == std::errc() && *res.ptr == '\0');

    if (result)
    {
        const auto digits = static_cast<int>(res.ptr - buf.data());
        // MSVC does not allow auto *iter
        // NOLINTNEXTLINE(readability-qualified-auto)
        for (auto iter = buf.begin(); iter != buf.begin() + digits; ++iter)
        {
            if (*iter >= 'a' && *iter <= 'z')
            {
                *iter = static_cast<char>(*iter - ('z' - 'Z'));
            }
        }

        if (minDigits > digits)
        {
            str.append(std::string(minDigits - digits, '0'));
        }

        str.append(std::string(buf.data(), digits));
    }

    return str;
}

inline std::string to_string(Codepoint cp)
{
    auto hexString = to_hex_string(cp);

    if (!hexString.empty())
    {
        std::string result("U+");
        result.append(hexString);
        return result;
    }

    return hexString;
}

namespace std {
    template <>
    struct hash<Codepoint> {
        std::size_t operator()(const Codepoint& cp) const noexcept {
            return std::hash<std::uint64_t>{}(cp.Value());
        }
    };
}

#endif

