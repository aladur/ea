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

#include "HelperFunctions.h"
#include "TypeDefinitions.h"
#include "Codepoint.h"
#include "IcuExtensions.h"
#include "config.h"
#include "version.h"
#include <cctype>
#include <cstdint>
#include <iomanip>
#include <charconv>
#include <utility>
#include <string>
#include <string_view>
#include <array>
#include <vector>
#include <sstream>
#include <ostream>
#include <iostream>
#include <algorithm>
#include <boost/version.hpp>
#include <boost/algorithm/string.hpp>
#include <unicode/uvernum.h>
#include <unicode/unistr.h>
#include <unicode/uchar.h>
#include <unicode/ucnv.h>
#include <unicode/utypes.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

namespace balgo = boost::algorithm;

std::string to_string(EncodingType type)
{
    switch (type)
    {
        case EncodingType::Control:
            return "EncodingType::Control";
        case EncodingType::Ascii:
            return "EncodingType::Ascii";
        case EncodingType::Fallback:
            return "EncodingType::Fallback";
        case EncodingType::Unicode:
            return "EncodingType::Unicode";
        case EncodingType::Indeterminate:
            return "EncodingType::Indeterminate";
        default:
            return "<unknown>";
    }
}

std::ostream& operator<<(std::ostream& os, EncodingType type)
{
    os << to_string(type);

    return os;
}

std::string to_string(BomType type)
{
    switch (type)
    {
        case BomType::None:
            return "BomType::None";
        case BomType::Utf8:
            return "BomType::Utf8";
        case BomType::Utf16BE:
            return "BomType::Utf16BE";
        case BomType::Utf16LE:
            return "BomType::Utf16LE";
        case BomType::Utf32BE:
            return "BomType::Utf32BE";
        case BomType::Utf32LE:
            return "BomType::Utf32LE";
        default:
            return "<unknown>";
    }
}

std::ostream& operator<<(std::ostream& os, BomType type)
{
    os << to_string(type);

    return os;
}

std::string AsHumanReadable(BomType type)
{
    switch (type)
    {
        case BomType::None:
            return "None";
        case BomType::Utf8:
            return "UTF-8";
        case BomType::Utf16BE:
            return "UTF-16BE";
        case BomType::Utf16LE:
            return "UTF-16LE";
        case BomType::Utf32BE:
            return "UTF-32BE";
        case BomType::Utf32LE:
            return "UTF-32LE";
        default:
            return "<unknown>";
    }
}

ColorMode ToColorMode(std::string colorString)
{
    balgo::to_lower(colorString);

    if (colorString == "auto")
    {
        return ColorMode::Auto;
    }
    else if (colorString == "always")
    {
        return ColorMode::Always;
    }
    else if (colorString == "never")
    {
        return ColorMode::Never;
    }

    return ColorMode::Never;
}

StatisticsMode ToStatisticsMode(std::string statisticsString)
{
    balgo::to_lower(statisticsString);

    if (statisticsString == "brief")
    {
        return StatisticsMode::Brief;
    }
    else if (statisticsString == "normal")
    {
        return StatisticsMode::Normal;
    }
    else if (statisticsString == "full")
    {
        return StatisticsMode::Full;
    }

    return StatisticsMode::None;
}

bool IsValidEncoding(const std::string &encoding, std::string &error)
{
    UErrorCode status = U_ZERO_ERROR;
    UConverter* conv = ucnv_open(encoding.c_str(), &status);

    if (U_SUCCESS(status) && conv != NULL)
    {
        ucnv_close(conv);
        return true;
    }

    error = u_errorName(status);
    return false;
}

bool IsValidColorMode(const std::string &colorString)
{
    const static std::array<const char *, 3> colorModes{
        "never", "auto", "always"
    };

    return std::find(colorModes.cbegin(), colorModes.cend(),
            balgo::to_lower_copy(colorString)) != colorModes.cend();
}

bool IsValidOutputBom(const std::string &outputBomString)
{
    const static std::array<const char *, 3> outputBom{
        "yes", "no", "as_input"
    };

    return std::find(outputBom.cbegin(), outputBom.cend(),
            balgo::to_lower_copy(outputBomString)) != outputBom.cend();
}

std::string GetStandardName(UConverter* conv)
{
    if (conv == nullptr)
    {
        return "none";
    }

    UErrorCode status = U_ZERO_ERROR;
    const auto *sname = ucnv_getName(conv, &status);

    return sname;
}

std::string GetName(const Codepoint &cp)
{
    UErrorCode status = U_ZERO_ERROR;
    const auto nameChoice = U_UNICODE_CHAR_NAME;
    std::vector<char> buffer;

    auto length = u_charName(cp, nameChoice, buffer.data(), 0, &status);
    if (status == U_BUFFER_OVERFLOW_ERROR && length > 0)
    {
        status = U_ZERO_ERROR;
        buffer.resize(length + 1);
        length =
            u_charName(cp, nameChoice, buffer.data(), length + 1, &status);

        if (U_SUCCESS(status))
        {
            buffer.resize(length);
            return buffer.data();
        }
    }

    return {};
}

std::string GetBlockName(const Codepoint &cp)
{
    const auto block = ublock_getCode(cp.Value());

    return u_getPropertyValueName(UCHAR_BLOCK, block, U_SHORT_PROPERTY_NAME);
}

EncodingType GetCodepointType(const Codepoint &cp, UConverter* conv)
{
    if (conv == nullptr)
    {
        return EncodingType::Indeterminate;
    }

    UErrorCode status = U_ZERO_ERROR;
    const auto source = static_cast<char>(cp.Value());
    std::array<UChar, 4> target{};

    const auto byteCount = ucnv_toUChars(
        conv,
        target.data(),
        static_cast<std::int32_t>(target.size()),
        &source,
        1U,
        &status
    );

    if (byteCount == 0U || U_FAILURE(status))
    {
        return EncodingType::Indeterminate;
    }

    std::string result;
    if (U_SUCCESS(status))
    {
        icu::UnicodeString unicodeString(target.data(), byteCount);
        unicodeString.toUTF8String(result);
    }

    if (strncmp(result.c_str(), Utf8::REPLACEMENT_CHARACTER, 3U) == 0U)
    {
        // If the codepoint converts to unicode replacement character
        // it is treated as indeterminate for the given encoding.
        // Example:
        // iso-8859-3 has replacement char.: A5, AE, BE, C3, D0, E3, F0
        return EncodingType::Indeterminate;
    }

    status = U_ZERO_ERROR;
    const auto standardName = ucnv_getName(conv, &status);

    if (U_FAILURE(status))
    {
        return EncodingType::Indeterminate;
    }

    const auto hasC1Controls = HasC1ControlsDefined(standardName);
    const auto family = GetFamily(standardName);
    const bool isAscii = (family == "ASCII");
    const bool isEbcdic = (family == "EBCDIC");
    const auto invalidCodepoints = GetInvalidCodepoints(standardName);
    const auto iter = invalidCodepoints.find(cp);
    if (isAscii && cp.Value() >= 0x20U && cp.Value() < 0x7F)
    {
        return EncodingType::Ascii;
    }

    if (iter != invalidCodepoints.cend())
    {
        return EncodingType::Indeterminate;
    }

    const auto codepoint = GetUtf8Character(result.c_str(),
            static_cast<std::int32_t>(result.size()));
    // If the encoding is ASCII compatible and has C1 controls not defined
    // and the codepoint converted to utf-8 returns a codepoint >= 0x80 of
    // type control it is treated as indeterminate for the given encoding.
    // EBCDIC compatible encondings have no indeterminates.
    // Example: iso-8859-x has control: 80 - 9F (hasC1Control)
    // Example: windows-1252 has indeterminate: 81, 8D, 8F, 90, 9D.
    return (u_charType(codepoint) == U_CONTROL_CHAR) ?
        ((isAscii && (cp.Value() < 0x80U || hasC1Controls)) || isEbcdic) ?
         EncodingType::Control : EncodingType::Indeterminate
        : EncodingType::Fallback;
}

bool IsSingleByteEncoding(const std::string &encoding)
{
    UErrorCode status = U_ZERO_ERROR;
    UConverter* conv = ucnv_open(encoding.c_str(), &status);

    if (U_FAILURE(status) || conv == NULL)
    {
        return false;
    }

    const auto minSize = ucnv_getMinCharSize(conv);
    const auto maxSize = ucnv_getMaxCharSize(conv);
    ucnv_close(conv);

    return (minSize == maxSize) && (minSize == 1);
}

std::string ToUtf8(const Codepoint &cp)
{
    if (cp > Unicode::MAX)
    {
        return {};
    }

    icu::UnicodeString unicodeString(static_cast<UChar32>(cp.Value()));
    std::string result;
    unicodeString.toUTF8String(result);

    return result;
}

std::string ToUtf8(const Codepoint &cp, UConverter* conv)
{
    if (conv == nullptr)
    {
        return {};
    }

    UErrorCode status = U_ZERO_ERROR;
    const auto source = static_cast<char>(cp.Value());
    std::array<UChar, 4> target{};

    const auto byteCount = ucnv_toUChars(
        conv,
        target.data(),
        static_cast<std::int32_t>(target.size()),
        &source,
        1U,
        &status
    );

    if (U_SUCCESS(status))
    {
        icu::UnicodeString unicodeString(target.data(), byteCount);
        std::string result;
        unicodeString.toUTF8String(result);

        return result;
    }

    return {};
}

std::string AsHex(const std::string &data)
{
    std::stringstream stream;

    for (const auto &ch : data)
    {
        const auto value =
            static_cast<unsigned>(static_cast<unsigned char>(ch));

        stream <<
            std::uppercase << std::setw(2) <<
            std::setfill('0') << std::hex << value;
    }

    return stream.str();
}

std::string AsUnicodeEscaped(const Codepoint &cp)
{
    const bool isBig = (cp.Value() > 0xFFFFU);
    std::string result{"\\u"};

    if (isBig)
    {
        result[1] = 'U';
        result.append(std::string(2U, '0'));
    }

    result.append(to_hex_string(cp));

    return result;
}

bool IsValidStandard(std::string standard)
{
    UErrorCode status = U_ZERO_ERROR;
    const std::uint16_t scount = ucnv_countStandards();

    boost::to_lower(standard);
    if (U_SUCCESS(status))
    {
        for (std::uint16_t i = 0; i < scount; ++i)
        {
            const char *sname = ucnv_getStandard(i, &status);
            if (sname != nullptr && U_SUCCESS(status))
            {
                std::string standardName = sname;
                boost::to_lower(standardName);
                if (standard == standardName)
                {
                    return true;
                }
            }
        }
    }

    return false;
}

std::vector<std::string> GetAvailableStandards()
{
    std::vector<std::string> result;
    UErrorCode status = U_ZERO_ERROR;
    const std::uint16_t scount = ucnv_countStandards();

    if (U_SUCCESS(status))
    {
        for (std::uint16_t i = 0; i < scount; ++i)
        {
            const char *sname = ucnv_getStandard(i, &status);
            if (sname != nullptr && U_SUCCESS(status) && sname[0] != '\0')
            {
                result.push_back(sname);
            }
        }
    }

    return result;
}

std::vector<std::vector<std::string>> GetAvailableEncodings(
        const std::string &standard, bool withAliases, bool isSingleByte)
{
    std::vector<std::vector<std::string>> result;
    const std::int32_t count = ucnv_countAvailable();

    for (std::int32_t i = 0; i < count; ++i)
    {
        const char *pname = ucnv_getAvailableName(i);
        if (pname != nullptr && (!isSingleByte || IsSingleByteEncoding(pname)))
        {
            std::vector<std::string> allNames;
            UErrorCode status = U_ZERO_ERROR;
            const char *sname = pname;
            if (!standard.empty())
            {
                sname = ucnv_getStandardName(pname, standard.c_str(), &status);
            }
            if (sname != nullptr && U_SUCCESS(status))
            {
                allNames.push_back(sname);
                const std::uint16_t acount = ucnv_countAliases(sname, &status);
                if (withAliases && U_SUCCESS(status))
                {
                    for (std::uint16_t j = 0; j < acount; ++j)
                    {
                        const char *aname = ucnv_getAlias(pname, j, &status);
                        if (U_SUCCESS(status))
                        {
                            allNames.push_back(aname);
                        }
                    }
                }
                result.emplace_back(allNames);
            }
        }
    }

    std::sort(result.begin(), result.end());

    return result;
}

std::string AsHexEscaped(const Codepoint &cp)
{
    if (cp > Unicode::MAX)
    {
        return {};
    }

    int width = 6;

    if (cp.Value() <= 0xFFU)
    {
        width = 2;
    }
    else if (cp.Value() <= 0xFFFFU)
    {
        width = 4;
    }

    std::stringstream result;

    result <<
        "\\x" << std::uppercase << std::setw(width) <<
        std::setfill('0') << std::hex << cp.Value();

    return result.str();
}

Codepoint GetUtf8Character(const char *data, int size)
{
    switch (size)
    {
        default:
            [[fallthrough]];
        case 0U:
            [[fallthrough]];
        case 1U:
            return (static_cast<uint32_t>(data[0] & 0x7FU));

        case 2U:
            return (static_cast<uint32_t>(data[0]) & 0x1FU) << 6U |
                    (static_cast<uint32_t>(data[1]) & 0x3FU);

        case 3U:
            return (static_cast<uint32_t>(data[0]) & 0x0FU) << 12U |
                    (static_cast<uint32_t>(data[1]) & 0x3FU) << 6U |
                    (static_cast<uint32_t>(data[2]) & 0x3FU);

        case 4U:
            return (static_cast<uint32_t>(data[0]) & 0x07U) << 18U |
                    (static_cast<uint32_t>(data[1]) & 0x3FU) << 12U |
                    (static_cast<uint32_t>(data[2]) & 0x3FU) << 6U |
                    (static_cast<uint32_t>(data[3]) & 0x3FU);
    }
}

EncodingTypes ToCategories(const std::string categoriesString,
        std::string &invalidCategories)
{
    using Type = std::vector<std::pair<std::string, EncodingTypes>>;

    static const Type validCategories{
        { "ascii", EncodingTypes::Ascii },
        { "control", EncodingTypes::Control },
        { "unicode", EncodingTypes::Unicode },
        { "fallback", EncodingTypes::Fallback },
        { "indeterminate", EncodingTypes::Indeterminate },
        { "empty", EncodingTypes::Empty },
    };
    auto result = EncodingTypes::None;
    std::vector<std::string> categories;

    invalidCategories.clear();
    boost::split(categories, categoriesString, boost::is_any_of(","));

    for (const auto &category : categories)
    {
        bool hasFound = false;

        if (category.empty())
        {
            continue;
        }

        for (const auto &validCategory : validCategories)
        {
            if (validCategory.first.find(category) == 0U)
            {
                result |= validCategory.second;
                hasFound = true;
                break;
            }
        }

        if (!hasFound)
        {
            if (!invalidCategories.empty())
            {
                invalidCategories += ',';
            }
            invalidCategories.append(category);
            continue;
        }
    }

    return result;
}

std::unordered_set<Codepoint> ToUnicodeCodepoints(
        const std::string &unicodeCodepointsString,
        std::string &invalidUnicodeCodepoints)
{
    std::unordered_set<Codepoint> result;
    std::vector<std::string> codepoints;

    invalidUnicodeCodepoints.clear();
    if (unicodeCodepointsString == "list")
    {
        return {};
    }

    boost::split(codepoints, unicodeCodepointsString, boost::is_any_of(","));

    for (const auto &codepoint : codepoints)
    {
        std::uint32_t value = 0U;
        bool isValid = (codepoint.substr(0, 2) == "U+" &&
            codepoint.size() >= 4U && codepoint.size() <= 8U);

        if (isValid)
        {
            const auto [ptr, ec] =
                std::from_chars(codepoint.data() + 2U,
                        codepoint.data() + codepoint.size(), value, 16);
            isValid &= (ec == std::errc() && *ptr == '\0');
        }

        if (!isValid)
        {
            if (!invalidUnicodeCodepoints.empty())
            {
                invalidUnicodeCodepoints += ',';
            }
            invalidUnicodeCodepoints.append(codepoint);
            continue;
        }

        result.insert(value);
    }

    return result;
}

EncodingTypes ToEncodingTypes(EncodingType encodingType)
{
    static const std::array<EncodingTypes, 5U> encodingTypes{
        EncodingTypes::Control,
        EncodingTypes::Ascii,
        EncodingTypes::Unicode,
        EncodingTypes::Fallback,
        EncodingTypes::Indeterminate,
    };
    using T = std::underlying_type_t<EncodingType>;
    const auto index = static_cast<T>(encodingType);

    if (index < encodingTypes.size())
    {
        return encodingTypes[index];
    }

    return EncodingTypes::None;
}

OutputBomMode ToOutputBomMode(std::string outputBomString)
{
    balgo::to_lower(outputBomString);

    if (outputBomString == "no")
    {
        return OutputBomMode::No;
    }
    else if (outputBomString == "yes")
    {
        return OutputBomMode::Yes;
    }
    else if (outputBomString == "as_input" || outputBomString.empty())
    {
        return OutputBomMode::AsInput;
    }

    return OutputBomMode::No;
}

std::array<EncodingType, 256U> GetCodepointTypes(UConverter* conv)
{
    std::array<EncodingType, 256U> result;
    static const auto max = static_cast<std::uint32_t>(result.size());

    if (conv == nullptr)
    {
        // If there is no fallback encoding only codepoints
        // U+0000 - U+00FF are treated as "fallback" under the hood
        // resulting in codepoint type ASCII, Control or Indeterminate.
        Codepoint cp = 0U;

        for (; cp < Codepoint(32U); ++cp)
        {
            result[cp.Value()] = EncodingType::Control;
        }

        for (; cp < Codepoint(0x7FU); ++cp)
        {
            result[cp.Value()] = EncodingType::Ascii;
        }

        result[cp.Value()] = EncodingType::Control;

        ++cp;
        for (; cp < Codepoint(max); ++cp)
        {
            result[cp.Value()] = EncodingType::Indeterminate;
        }
    }
    else
    {
        for (Codepoint cp = 0U; cp < Codepoint(max); ++cp)
        {
            result[cp.Value()] = GetCodepointType(cp, conv);
        }
    }

    return result;
}

void PrepareConsoleForUtf8()
{
#ifdef _WIN32
    auto hOut = GetStdHandle(STD_OUTPUT_HANDLE);

    if (hOut != INVALID_HANDLE_VALUE)
    {
        DWORD mode = 0;

        if (GetConsoleMode(hOut, &mode))
        {
            // Prepare console to support ESC sequences to set color etc.
            SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
        }
    }

    // Prepare console to use UTF-8 encoding.
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

UConverter* CreateConverter(const std::string &encoding)
{
    UConverter* conv{};

    if (encoding != "none")
    {
        UErrorCode status = U_ZERO_ERROR;
        conv = ucnv_open(encoding.c_str(), &status);
    }

    return conv;
}

std::string GetCompilerWithVersion()
{
    std::string version;

#if defined(__GNUC__)
#if defined(__clang__)
    version.append(std::to_string(__clang_major__)).append(".");
    version.append(std::to_string(__clang_minor__)).append(".");
    version.append(std::to_string(__clang_patchlevel__));
    return "clang " + version;
#else
    version.append(std::to_string(__GNUC__)).append(".");
    version.append(std::to_string(__GNUC_MINOR__)).append(".");
    version.append(std::to_string(__GNUC_PATCHLEVEL__));
    return "GCC " + version;
#endif
#else
#if defined(_MSC_VER)
    version.append(std::to_string(_MSC_VER / 100)).append(".");
    version.append(std::to_string(_MSC_VER % 100)).append(".");
    version.append(std::to_string(_MSC_FULL_VER % 100000));
    return "MSVC " + version;
#else
    return "Unknown";
#endif
#endif
}

std::string_view GetBuildType()
{
#ifdef BUILD_TYPE_DEBUG
    constexpr std::string_view buildType = "Debug";
#elif defined(BUILD_TYPE_RELEASE)
    constexpr std::string_view buildType = "Release";
#else
    constexpr std::string_view buildType = "Unknown";
#endif

    return buildType;
}

std::string_view GetPlatformName()
{
#if defined(_WIN32)
    constexpr std::string_view platformName = "Windows";
#elif defined(__linux__)
    constexpr std::string_view platformName = "Linux";
#elif defined(__APPLE__) && defined(__MACH__)
    constexpr std::string_view platformName = "macOS";
#elif defined(__OpenBSD__)
    constexpr std::string_view platformName = "OpenBSD";
#elif defined(__FreeBSD__)
    constexpr std::string_view platformName = "FreeBSD";
#elif defined(__NetBSD__)
    constexpr std::string_view platformName = "NetBSD";
#else
    constexpr std::string_view platformName = "Unknown";
#endif

    return platformName;
}

std::string_view GetTargetArchitecture()
{
#if defined(__x86_64__) || defined(_M_X64)
    constexpr std::string_view targetArchitecture = "x86_64";
#elif defined(__i386__) || defined(_M_IX86)
    constexpr std::string_view targetArchitecture = "x86";
#elif defined(__aarch64__) || defined(_M_ARM64)
    constexpr std::string_view targetArchitecture = "arm64";
#elif defined(__arm__) || defined(_M_ARM)
    constexpr std::string_view targetArchitecture = "arm";
#elif defined(__riscv)
#  if defined(__riscv_xlen) && __riscv_xlen == 64
    constexpr std::string_view targetArchitecture = "riscv64";
#  elif defined(__riscv_xlen) && __riscv_xlen == 32
    constexpr std::string_view targetArchitecture = "riscv32";
#  else
    constexpr std::string_view targetArchitecture = "riscv";
#  endif
#elif defined(__s390x__)
    constexpr std::string_view targetArchitecture = "s390x";
#elif defined(__s390__)
    constexpr std::string_view targetArchitecture = "s390";
#elif defined(__powerpc64__) || defined(__ppc64__) || defined(_ARCH_PPC64)
    constexpr std::string_view targetArchitecture = "powerpc64";
#elif defined(__powerpc__) || defined(__ppc__) || defined(_ARCH_PPC)
    constexpr std::string_view targetArchitecture = "powerpc";
#elif defined(__mips64) || defined(__mips64__)
    constexpr std::string_view targetArchitecture = "mips64";
#elif defined(__mips__)
    constexpr std::string_view targetArchitecture = "mips";
#elif defined(__wasm64__)
    constexpr std::string_view targetArchitecture = "wasm64";
#elif defined(__wasm32__)
    constexpr std::string_view targetArchitecture = "wasm32";
#elif defined(__loongarch64)
    constexpr std::string_view targetArchitecture = "loongarch64";
#else
    constexpr std::string_view targetArchitecture = "unknown";
#endif

    return targetArchitecture;
}

std::string GetBoostVersion()
{
    std::string version;

    version.append(std::to_string(BOOST_VERSION / 100000)).append(".");
    version.append(std::to_string(BOOST_VERSION / 100 % 1000)).append(".");
    version.append(std::to_string(BOOST_VERSION % 100));

    return version;
}

std::string GetIcuVersion()
{
    std::string version;

    version.append(std::to_string(U_ICU_VERSION_MAJOR_NUM)).append(".");
    version.append(std::to_string(U_ICU_VERSION_MINOR_NUM)).append(".");
    version.append(std::to_string(U_ICU_VERSION_PATCHLEVEL_NUM));

    return version;
}

void CloseConverter(UConverter* conv)
{
    if (conv != nullptr)
    {
        ucnv_close(conv);
    }
}

std::vector<std::pair<std::string, std::string>> GetBuildInfo()
{
    std::vector<std::pair<std::string, std::string>> result;

    std::string version;

    result.emplace_back("Product", PROJECT_NAME);
    result.emplace_back("Version", PROJECT_VERSION_FULL);
    result.emplace_back("Git commit", GIT_COMMIT);
    result.emplace_back("Build type", GetBuildType());
    result.emplace_back("Compiler", GetCompilerWithVersion());
    result.emplace_back("Platform", GetPlatformName());
    result.emplace_back("Architecture", GetTargetArchitecture());
    result.emplace_back("CMake", CMAKE_VERSION);
    result.emplace_back("Boost", GetBoostVersion());
    result.emplace_back("ICU", GetIcuVersion());

    return result;
}
