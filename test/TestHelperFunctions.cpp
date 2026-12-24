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
#include <gtest/gtest.h>
#include <cstring>
#include <string>
#include <array>
#include <vector>
#include <regex>
#include <sstream>
#include <algorithm>

TEST(TestHelperFunctions, EncodingType_to_string)
{
    EXPECT_EQ(to_string(EncodingType::Control), "EncodingType::Control");
    EXPECT_EQ(to_string(EncodingType::Ascii), "EncodingType::Ascii");
    EXPECT_EQ(to_string(EncodingType::Fallback), "EncodingType::Fallback");
    EXPECT_EQ(to_string(EncodingType::Unicode), "EncodingType::Unicode");
    EXPECT_EQ(to_string(EncodingType::Indeterminate),
              "EncodingType::Indeterminate");
    EXPECT_EQ(to_string(static_cast<EncodingType>(5)), "<unknown>");
}

TEST(TestHelperFunctions, EncodingType_stream_output)
{
    std::ostringstream stream;

    stream << EncodingType::Control;
    EXPECT_EQ(stream.str(), "EncodingType::Control");
    stream.str("");
    stream << EncodingType::Ascii;
    EXPECT_EQ(stream.str(), "EncodingType::Ascii");
    stream.str("");
    stream << EncodingType::Unicode;
    EXPECT_EQ(stream.str(), "EncodingType::Unicode");
    stream.str("");
    stream << EncodingType::Fallback;
    EXPECT_EQ(stream.str(), "EncodingType::Fallback");
    stream.str("");
    stream << EncodingType::Indeterminate;
    EXPECT_EQ(stream.str(), "EncodingType::Indeterminate");
    stream.str("");
    stream << static_cast<EncodingType>(5);
    EXPECT_EQ(stream.str(), "<unknown>");
}

TEST(TestHelperFunctions, BomType_to_string)
{
    EXPECT_EQ(to_string(BomType::None), "BomType::None");
    EXPECT_EQ(to_string(BomType::Utf8), "BomType::Utf8");
    EXPECT_EQ(to_string(BomType::Utf16BE), "BomType::Utf16BE");
    EXPECT_EQ(to_string(BomType::Utf16LE), "BomType::Utf16LE");
    EXPECT_EQ(to_string(BomType::Utf32BE), "BomType::Utf32BE");
    EXPECT_EQ(to_string(BomType::Utf32LE), "BomType::Utf32LE");
    EXPECT_EQ(to_string(static_cast<BomType>(6)), "<unknown>");
}

TEST(TestHelperFunctions, BomType_stream_output)
{
    std::ostringstream stream;

    stream << BomType::None;
    EXPECT_EQ(stream.str(), "BomType::None");
    stream.str("");
    stream << BomType::Utf8;
    EXPECT_EQ(stream.str(), "BomType::Utf8");
    stream.str("");
    stream << BomType::Utf16LE;
    EXPECT_EQ(stream.str(), "BomType::Utf16LE");
    stream.str("");
    stream << BomType::Utf16BE;
    EXPECT_EQ(stream.str(), "BomType::Utf16BE");
    stream.str("");
    stream << BomType::Utf32LE;
    EXPECT_EQ(stream.str(), "BomType::Utf32LE");
    stream.str("");
    stream << BomType::Utf32BE;
    EXPECT_EQ(stream.str(), "BomType::Utf32BE");
    stream.str("");
    stream << static_cast<BomType>(6);
    EXPECT_EQ(stream.str(), "<unknown>");
}

TEST(TestHelperFunctions, BomType_AsHumanReadable)
{
    EXPECT_EQ(AsHumanReadable(BomType::None), "None");
    EXPECT_EQ(AsHumanReadable(BomType::Utf8), "UTF-8");
    EXPECT_EQ(AsHumanReadable(BomType::Utf16LE), "UTF-16LE");
    EXPECT_EQ(AsHumanReadable(BomType::Utf16BE), "UTF-16BE");
    EXPECT_EQ(AsHumanReadable(BomType::Utf32LE), "UTF-32LE");
    EXPECT_EQ(AsHumanReadable(BomType::Utf32BE), "UTF-32BE");
    EXPECT_EQ(AsHumanReadable(static_cast<BomType>(6)), "<unknown>");
}

TEST(TestHelperFunctions, ColorMode_ToColorMode)
{
    EXPECT_EQ(ToColorMode("never"), ColorMode::Never);
    EXPECT_EQ(ToColorMode("auto"), ColorMode::Auto);
    EXPECT_EQ(ToColorMode("always"), ColorMode::Always);
    EXPECT_EQ(ToColorMode("NEVER"), ColorMode::Never);
    EXPECT_EQ(ToColorMode("AUTO"), ColorMode::Auto);
    EXPECT_EQ(ToColorMode("ALWAYS"), ColorMode::Always);
    EXPECT_EQ(ToColorMode("invalid"), ColorMode::Never);
    EXPECT_EQ(ToColorMode(""), ColorMode::Never);
}

TEST(TestHelperFunctions, ColorMode_IsValidColorMode)
{
    EXPECT_TRUE(IsValidColorMode("never"));
    EXPECT_TRUE(IsValidColorMode("auto"));
    EXPECT_TRUE(IsValidColorMode("always"));
    EXPECT_TRUE(IsValidColorMode("NEVER"));
    EXPECT_TRUE(IsValidColorMode("AUTO"));
    EXPECT_TRUE(IsValidColorMode("ALWAYS"));
    EXPECT_FALSE(IsValidColorMode("sometimes"));
    EXPECT_FALSE(IsValidColorMode(""));
}

TEST(TestHelperFunctions, StatisticsMode_ToStatisticsMode)
{
    EXPECT_EQ(ToStatisticsMode("none"), StatisticsMode::None);
    EXPECT_EQ(ToStatisticsMode("brief"), StatisticsMode::Brief);
    EXPECT_EQ(ToStatisticsMode("normal"), StatisticsMode::Normal);
    EXPECT_EQ(ToStatisticsMode("full"), StatisticsMode::Full);
    EXPECT_EQ(ToStatisticsMode("NONE"), StatisticsMode::None);
    EXPECT_EQ(ToStatisticsMode("BRIEF"), StatisticsMode::Brief);
    EXPECT_EQ(ToStatisticsMode("NORMAL"), StatisticsMode::Normal);
    EXPECT_EQ(ToStatisticsMode("FULL"), StatisticsMode::Full);
    EXPECT_EQ(ToStatisticsMode("invalid"), StatisticsMode::None);
    EXPECT_EQ(ToStatisticsMode(""), StatisticsMode::None);
}

TEST(TestHelperFunctions, BomMode_ToOutputBomMode)
{
    EXPECT_EQ(ToOutputBomMode("no"), OutputBomMode::No);
    EXPECT_EQ(ToOutputBomMode("yes"), OutputBomMode::Yes);
    EXPECT_EQ(ToOutputBomMode("as_input"), OutputBomMode::AsInput);
    EXPECT_EQ(ToOutputBomMode("NO"), OutputBomMode::No);
    EXPECT_EQ(ToOutputBomMode("YES"), OutputBomMode::Yes);
    EXPECT_EQ(ToOutputBomMode("AS_INPUT"), OutputBomMode::AsInput);
    EXPECT_EQ(ToOutputBomMode("invalid"), OutputBomMode::No);
    EXPECT_EQ(ToOutputBomMode(""), OutputBomMode::AsInput);
}

TEST(TestHelperFunctions, IsValidEncoding)
{
    std::string error;

    EXPECT_TRUE(IsValidEncoding("UTF-8", error));
    EXPECT_TRUE(IsValidEncoding("ISO-8859-1", error));
    EXPECT_TRUE(IsValidEncoding("utf-8", error));
    EXPECT_TRUE(IsValidEncoding("iso-8859-1", error));
    EXPECT_TRUE(error.empty());
    EXPECT_FALSE(IsValidEncoding("invalid-encoding", error));
    EXPECT_FALSE(error.empty());
    EXPECT_FALSE(IsValidEncoding("", error));
    EXPECT_FALSE(error.empty());
}

TEST(TestHelperFunctions, BomMode_IsValidOutputBom)
{
    EXPECT_TRUE(IsValidOutputBom("no"));
    EXPECT_TRUE(IsValidOutputBom("yes"));
    EXPECT_TRUE(IsValidOutputBom("as_input"));
    EXPECT_TRUE(IsValidOutputBom("NO"));
    EXPECT_TRUE(IsValidOutputBom("YES"));
    EXPECT_TRUE(IsValidOutputBom("AS_INPUT"));
    EXPECT_FALSE(IsValidOutputBom("invalid"));
    EXPECT_FALSE(IsValidOutputBom(""));
}

TEST(TestHelperFunctions, IsValidStandard)
{
    EXPECT_TRUE(IsValidStandard("UTR22"));
    EXPECT_TRUE(IsValidStandard("IBM"));
    EXPECT_TRUE(IsValidStandard("WINDOWS"));
    EXPECT_TRUE(IsValidStandard("JAVA"));
    EXPECT_TRUE(IsValidStandard("IANA"));
    EXPECT_TRUE(IsValidStandard("MIME"));
    EXPECT_TRUE(IsValidStandard("")); // Means "all standards"
    EXPECT_FALSE(IsValidStandard("invalid-standard"));
}

TEST(TestHelperFunctions, GetAvailableStandards)
{
    const auto standards = GetAvailableStandards();
    EXPECT_FALSE(standards.empty());
    auto iter = std::find(standards.cbegin(), standards.cend(), "IANA");
    EXPECT_TRUE(iter != standards.cend());
    iter = std::find(standards.cbegin(), standards.cend(), "MIME");
    EXPECT_TRUE(iter != standards.cend());
}

TEST(TestHelperFunctions, GetAvailableEncodings)
{
    static const std::vector<const char *> encodingStrings =
        {"cp1252", "windows-1252"};
    const auto encodingLists1 = GetAvailableEncodings("IANA", true, false);
    EXPECT_FALSE(encodingLists1.empty());
    std::array<bool, 2> hasFound{};
    std::size_t max = 0U;
    const auto CP1252 = 0U;
    const auto WIN1252 = 1U;

    for (const auto &list : encodingLists1)
    {
        std::size_t index = 0U;

        max = 0U;
        for (const auto *str : encodingStrings)
        {
            max = std::max(max, list.size());
            if (std::find(list.cbegin(), list.cend(), std::string(str)) != list.cend())
            {
                hasFound[index] = true;
            }
            ++index;
        }
    }
    EXPECT_TRUE(hasFound[CP1252]); // alias name
    EXPECT_TRUE(hasFound[WIN1252]); // standard name
    EXPECT_GT(max, 1U);

    hasFound = {};
    const auto encodingLists2 = GetAvailableEncodings("IANA", false, true);
    EXPECT_FALSE(encodingLists2.empty());
    for (const auto &list : encodingLists2)
    {
        std::size_t index = 0U;

        max = 0U;
        for (const auto *str : encodingStrings)
        {
            max = std::max(max, list.size());
            if (std::find(list.cbegin(), list.cend(), str) != list.cend())
            {
                hasFound[index] = true;
            }
            ++index;
        }
    }
    EXPECT_FALSE(hasFound[CP1252]); // alias name
    EXPECT_TRUE(hasFound[WIN1252]); // standard name
    EXPECT_EQ(max, 1U);
}

TEST(TestHelperFunctions, Converter_Create_Close)
{
    auto* utf8 = CreateConverter("utf-8");
    ASSERT_NE(utf8, nullptr);
    EXPECT_EQ(GetStandardName(utf8), "UTF-8");
    CloseConverter(utf8);

    utf8 = CreateConverter("UTF-8");
    ASSERT_NE(utf8, nullptr);
    EXPECT_EQ(GetStandardName(utf8), "UTF-8");
    CloseConverter(utf8);

    auto* latin1 = CreateConverter("iso-8859-1");
    ASSERT_NE(latin1, nullptr);
    EXPECT_EQ(GetStandardName(latin1), "ISO-8859-1");
    CloseConverter(latin1);

    latin1 = CreateConverter("ISO-8859-1");
    ASSERT_NE(latin1, nullptr);
    EXPECT_EQ(GetStandardName(latin1), "ISO-8859-1");
    CloseConverter(latin1);

    auto* win1252 = CreateConverter("windows-1252");
    ASSERT_NE(win1252, nullptr);
    EXPECT_EQ(GetStandardName(win1252), "ibm-5348_P100-1997");
    CloseConverter(win1252);

    win1252 = CreateConverter("WINDOWS-1252");
    ASSERT_NE(win1252, nullptr);
    EXPECT_EQ(GetStandardName(win1252), "ibm-5348_P100-1997");
    CloseConverter(win1252);

    auto* cp037 = CreateConverter("cp037");
    ASSERT_NE(cp037, nullptr);
    EXPECT_EQ(GetStandardName(cp037), "ibm-37_P100-1995");
    CloseConverter(cp037);

    cp037 = CreateConverter("CP037");
    ASSERT_NE(cp037, nullptr);
    EXPECT_EQ(GetStandardName(cp037), "ibm-37_P100-1995");
    CloseConverter(cp037);

    EXPECT_EQ(CreateConverter("none"), nullptr);
    EXPECT_EQ(CreateConverter("undefined-encoding"), nullptr);
    EXPECT_EQ(GetStandardName(nullptr), "none");
    CloseConverter(nullptr);
}

TEST(TestHelperFunctions, Converter_GetCodepointType)
{
    auto expected = EncodingType::Indeterminate;
    EXPECT_EQ(GetCodepointType(Codepoint(0x00U), nullptr), expected);
    EXPECT_EQ(GetCodepointType(Codepoint(0x7FU), nullptr), expected);
    EXPECT_EQ(GetCodepointType(Codepoint(0x80U), nullptr), expected);
    EXPECT_EQ(GetCodepointType(Codepoint(0xFFU), nullptr), expected);

    auto* latin1 = CreateConverter("ISO-8859-1");
    expected = EncodingType::Control;
    EXPECT_EQ(GetCodepointType(Codepoint(0x00U), latin1), expected);
    EXPECT_EQ(GetCodepointType(Codepoint(0x1CU), latin1), expected);
    EXPECT_EQ(GetCodepointType(Codepoint(0x1FU), latin1), expected);
    EXPECT_EQ(GetCodepointType(Codepoint(0x7FU), latin1), expected);
    expected = EncodingType::Ascii;
    EXPECT_EQ(GetCodepointType(Codepoint(' '), latin1), expected);
    EXPECT_EQ(GetCodepointType(Codepoint('A'), latin1), expected);
    EXPECT_EQ(GetCodepointType(Codepoint('a'), latin1), expected);
    EXPECT_EQ(GetCodepointType(Codepoint('~'), latin1), expected);
    expected = EncodingType::Control;
    EXPECT_EQ(GetCodepointType(Codepoint(0x80U), latin1), expected);
    EXPECT_EQ(GetCodepointType(Codepoint(0x8FU), latin1), expected);
    EXPECT_EQ(GetCodepointType(Codepoint(0x90U), latin1), expected);
    EXPECT_EQ(GetCodepointType(Codepoint(0x9FU), latin1), expected);
    expected = EncodingType::Fallback;
    EXPECT_EQ(GetCodepointType(Codepoint(0xA0U), latin1), expected);
    EXPECT_EQ(GetCodepointType(Codepoint(0xFFU), latin1), expected);
    CloseConverter(latin1);

    auto* win1252 = CreateConverter("windows-1252");
    expected = EncodingType::Control;
    EXPECT_EQ(GetCodepointType(Codepoint(0x00U), win1252), expected);
    EXPECT_EQ(GetCodepointType(Codepoint(0x1CU), win1252), expected);
    EXPECT_EQ(GetCodepointType(Codepoint(0x1FU), win1252), expected);
    EXPECT_EQ(GetCodepointType(Codepoint(0x7FU), win1252), expected);
    expected = EncodingType::Ascii;
    EXPECT_EQ(GetCodepointType(Codepoint(' '), win1252), expected);
    EXPECT_EQ(GetCodepointType(Codepoint('A'), win1252), expected);
    EXPECT_EQ(GetCodepointType(Codepoint('a'), win1252), expected);
    EXPECT_EQ(GetCodepointType(Codepoint('~'), win1252), expected);
    expected = EncodingType::Fallback;
    EXPECT_EQ(GetCodepointType(Codepoint(0x80U), win1252), expected);
    EXPECT_EQ(GetCodepointType(Codepoint(0x82U), win1252), expected);
    EXPECT_EQ(GetCodepointType(Codepoint(0x8CU), win1252), expected);
    EXPECT_EQ(GetCodepointType(Codepoint(0x8EU), win1252), expected);
    EXPECT_EQ(GetCodepointType(Codepoint(0x91U), win1252), expected);
    EXPECT_EQ(GetCodepointType(Codepoint(0x9CU), win1252), expected);
    EXPECT_EQ(GetCodepointType(Codepoint(0x9EU), win1252), expected);
    EXPECT_EQ(GetCodepointType(Codepoint(0x9FU), win1252), expected);
    EXPECT_EQ(GetCodepointType(Codepoint(0xA0U), win1252), expected);
    EXPECT_EQ(GetCodepointType(Codepoint(0xFFU), win1252), expected);
    expected = EncodingType::Indeterminate;
    EXPECT_EQ(GetCodepointType(Codepoint(0x81U), win1252), expected);
    EXPECT_EQ(GetCodepointType(Codepoint(0x8DU), win1252), expected);
    EXPECT_EQ(GetCodepointType(Codepoint(0x8FU), win1252), expected);
    EXPECT_EQ(GetCodepointType(Codepoint(0x90U), win1252), expected);
    EXPECT_EQ(GetCodepointType(Codepoint(0x9DU), win1252), expected);
    CloseConverter(win1252);
}

TEST(TestHelperFunctions, IsSingleByteEncoding)
{
    EXPECT_FALSE(IsSingleByteEncoding("UTF-8"));
    EXPECT_TRUE(IsSingleByteEncoding("ISO-8859-1"));
    EXPECT_FALSE(IsSingleByteEncoding("utf-8"));
    EXPECT_TRUE(IsSingleByteEncoding("iso-8859-1"));
    EXPECT_FALSE(IsSingleByteEncoding("invalid-encoding"));
    EXPECT_FALSE(IsSingleByteEncoding(""));
}

TEST(TestHelperFunctions, Codepoint_GetName)
{
    EXPECT_EQ(GetName(Codepoint('A')), "LATIN CAPITAL LETTER A");
    EXPECT_EQ(GetName(Codepoint(0xB0U)), "DEGREE SIGN");
    EXPECT_EQ(GetName(Codepoint(0x2665U)), "BLACK HEART SUIT");
    EXPECT_EQ(GetName(Codepoint(0x1D160U)), "MUSICAL SYMBOL EIGHTH NOTE");
}

TEST(TestHelperFunctions, Codepoint_GetBlockName)
{
    EXPECT_EQ(GetBlockName(Codepoint('A')), "ASCII");
    EXPECT_EQ(GetBlockName(Codepoint(0xB0U)), "Latin_1_Sup");
    EXPECT_EQ(GetBlockName(Codepoint(0x2665U)), "Misc_Symbols");
    EXPECT_EQ(GetBlockName(Codepoint(0x1D160U)), "Music");
}

TEST(TestHelperFunctions, Codepoint_ToUtf8)
{
    EXPECT_EQ(ToUtf8(Codepoint('A')), "A");
    EXPECT_EQ(ToUtf8(Codepoint(0xB0U)), "\u00B0");
    EXPECT_EQ(ToUtf8(Codepoint(0x2665U)), "\u2665");
    EXPECT_EQ(ToUtf8(Codepoint(0x1D160U)), "\U0001D160");
    EXPECT_TRUE(ToUtf8(Codepoint(Unicode::MAX.Value() + 1U)).empty());

    auto* win1252 = CreateConverter("windows-1252");
    EXPECT_EQ(ToUtf8(Codepoint('A'), win1252), "A");
    EXPECT_EQ(ToUtf8(Codepoint(0x80U), win1252), "\u20AC");
    EXPECT_EQ(ToUtf8(Codepoint(0x83U), win1252), "\u0192");
    EXPECT_EQ(ToUtf8(Codepoint(0xC5U), win1252), "\u00C5");
    EXPECT_EQ(ToUtf8(Codepoint(0xE5U), win1252), "\u00E5");
    CloseConverter(win1252);
}

TEST(TestHelperFunctions, AsHex)
{
    EXPECT_EQ(AsHex(std::string("")), "");
    EXPECT_EQ(AsHex(std::string("\x01")), "01");
    EXPECT_EQ(AsHex(std::string("\x01")), "01");
    EXPECT_EQ(AsHex(std::string("\xFF")), "FF");
    EXPECT_EQ(AsHex(std::string("\x01\x22")), "0122");
    EXPECT_EQ(AsHex(std::string("\x01\x22\x33")), "012233");
    EXPECT_EQ(AsHex(std::string("\x01\x22\x33\x44")), "01223344");
    EXPECT_EQ(AsHex(std::string("\x01\x22\x33\x44\x55")), "0122334455");
    EXPECT_EQ(AsHex(std::string("\x01\x22\x33\x44\x55\x66")), "012233445566");
}

TEST(TestHelperFunctions, AsUnicodeEscaped)
{
    EXPECT_EQ(AsUnicodeEscaped(Codepoint('A')), "\\u0041");
    EXPECT_EQ(AsUnicodeEscaped(Codepoint(0xB0U)), "\\u00B0");
    EXPECT_EQ(AsUnicodeEscaped(Codepoint(0x2665U)), "\\u2665");
    EXPECT_EQ(AsUnicodeEscaped(Codepoint(0x1D160U)), "\\U0001D160");
}

TEST(TestHelperFunctions, AsHexEscaped)
{
    EXPECT_EQ(AsHexEscaped(Codepoint('A')), "\\x41");
    EXPECT_EQ(AsHexEscaped(Codepoint(0xB0U)), "\\xB0");
    EXPECT_EQ(AsHexEscaped(Codepoint(0x2665U)), "\\x2665");
    EXPECT_EQ(AsHexEscaped(Codepoint(0x1D160U)), "\\x01D160");
    EXPECT_TRUE(AsHexEscaped(Codepoint(Unicode::MAX.Value() + 1U)).empty());
}

TEST(TestHelperFunctions, GetUtf8Character)
{
    struct testData_t
    {
        const char *str;
        Codepoint expected;
    };
    static const std::array<testData_t, 4> testData{{
        {"\u0041", Codepoint(0x41U)},
        {"\u00B0", Codepoint(0xB0U)},
        {"\u2665", Codepoint(0x2665U)},
        {"\U0001D160", Codepoint(0x1D160U)},
    }};

    for (const auto data : testData)
    {
        const auto size = static_cast<int>(std::strlen(data.str));

        EXPECT_EQ(GetUtf8Character(data.str, size), data.expected);
    }
}

TEST(TestHelperFunctions, ToCategories)
{
    std::string invalid;

    auto expected = EncodingTypes::Ascii | EncodingTypes::Control |
                    EncodingTypes::Unicode;
    EXPECT_EQ(ToCategories("ascii,control,unicode", invalid), expected);
    EXPECT_TRUE(invalid.empty());

    expected = EncodingTypes::Fallback | EncodingTypes::Indeterminate |
               EncodingTypes::Empty;
    EXPECT_EQ(ToCategories("fallback,indeterminate,empty", invalid), expected);
    EXPECT_TRUE(invalid.empty());

    expected = EncodingTypes::Ascii | EncodingTypes::Empty;
    EXPECT_EQ(ToCategories("as,emp", invalid), expected);
    EXPECT_TRUE(invalid.empty());

    expected = EncodingTypes::Ascii | EncodingTypes::Control |
               EncodingTypes::Unicode | EncodingTypes::Fallback |
               EncodingTypes::Indeterminate | EncodingTypes::Empty;
    EXPECT_EQ(ToCategories("a,c,u,f,i,e", invalid), expected);
    EXPECT_TRUE(invalid.empty());

    expected = EncodingTypes::Ascii;
    EXPECT_EQ(ToCategories("ascii,", invalid), expected);
    EXPECT_TRUE(invalid.empty());

    expected = EncodingTypes::Ascii;
    EXPECT_EQ(ToCategories("ascii,invalid", invalid), expected);
    EXPECT_EQ(invalid, "invalid");

    EXPECT_EQ(ToCategories("ascii, ", invalid), expected);
    EXPECT_EQ(invalid, " ");

    EXPECT_EQ(ToCategories("ascii,", invalid), expected);
    EXPECT_TRUE(invalid.empty());

    EXPECT_EQ(ToCategories(",ascii", invalid), expected);
    EXPECT_TRUE(invalid.empty());

    EXPECT_EQ(ToCategories("invalid1,ascii,invalid2", invalid), expected);
    EXPECT_EQ(invalid, "invalid1,invalid2");

    expected = EncodingTypes::None;
    EXPECT_EQ(ToCategories("", invalid), expected);
    EXPECT_TRUE(invalid.empty());
}

TEST(TestHelperFunctions, ToUnicodeCodepoints)
{
    std::string invalid = "unchanged";

    auto codepoints = ToUnicodeCodepoints("U+41,U+B0,U+2665,U+1D160", invalid);
    EXPECT_EQ(codepoints.size(), 4U);
    EXPECT_TRUE(codepoints.count(Codepoint(0x0041U)) == 1U);
    EXPECT_TRUE(codepoints.count(Codepoint(0x00B0U)) == 1U);
    EXPECT_TRUE(codepoints.count(Codepoint(0x2665U)) == 1U);
    EXPECT_TRUE(codepoints.count(Codepoint(0x1D160U)) == 1U);
    EXPECT_TRUE(invalid.empty());

    codepoints = ToUnicodeCodepoints("U+41,U-B0,U+041,U+ZZ,ABC, ", invalid);
    EXPECT_EQ(codepoints.size(), 1U);
    EXPECT_TRUE(codepoints.count(Codepoint(0x0041U)) == 1U);
    EXPECT_EQ(invalid, "U-B0,U+ZZ,ABC, ");

    invalid = "unchanged";
    EXPECT_TRUE(ToUnicodeCodepoints("list", invalid).empty());
    EXPECT_TRUE(invalid.empty());

    codepoints = ToUnicodeCodepoints(",", invalid);
    EXPECT_TRUE(codepoints.empty());
    EXPECT_TRUE(invalid.empty());

    invalid = "unchanged";
    EXPECT_TRUE(ToUnicodeCodepoints("", invalid).empty());
    EXPECT_TRUE(invalid.empty());
}

TEST(TestHelperFunctions, EncodingTypes_BitOperators)
{
    EXPECT_EQ(ToEncodingTypes(EncodingType::Control), EncodingTypes::Control);
    EXPECT_EQ(ToEncodingTypes(EncodingType::Ascii), EncodingTypes::Ascii);
    EXPECT_EQ(ToEncodingTypes(EncodingType::Unicode), EncodingTypes::Unicode);
    EXPECT_EQ(ToEncodingTypes(EncodingType::Fallback), EncodingTypes::Fallback);
    EXPECT_EQ(ToEncodingTypes(EncodingType::Indeterminate),
              EncodingTypes::Indeterminate);
    EXPECT_EQ(ToEncodingTypes(static_cast<EncodingType>(5)),
              EncodingTypes::None);
    EncodingTypes types = EncodingTypes::Ascii | EncodingTypes::Control;
    EXPECT_TRUE((types & EncodingTypes::Ascii) == EncodingTypes::Ascii);
    types |= EncodingTypes::Unicode;
    EXPECT_TRUE((types & EncodingTypes::Unicode) == EncodingTypes::Unicode);
    types &= EncodingTypes::Ascii;
    EXPECT_TRUE(types == EncodingTypes::Ascii);
    EXPECT_TRUE(~EncodingTypes::None != EncodingTypes::None);
    EXPECT_TRUE((EncodingTypes::Ascii != EncodingTypes::Control));
}

TEST(TestHelperFunctions, GetCodepointTypes)
{
    const auto none = GetCodepointTypes(nullptr);
    EXPECT_EQ(none[0], EncodingType::Control);
    EXPECT_EQ(none[0x1F], EncodingType::Control);
    EXPECT_EQ(none[0x20], EncodingType::Ascii);
    EXPECT_EQ(none[0x7E], EncodingType::Ascii);
    EXPECT_EQ(none[0x7F], EncodingType::Control);
    for (std::size_t i = 128U; i < none.size(); ++i)
    {
        EXPECT_EQ(none[i], EncodingType::Indeterminate);
    }

    auto* latin1 = CreateConverter("ISO-8859-1");
    ASSERT_NE(latin1, nullptr);
    const auto latin1Types = GetCodepointTypes(latin1);
    CloseConverter(latin1);
    auto expected = EncodingType::Control;
    EXPECT_EQ(latin1Types[0x00], expected);
    EXPECT_EQ(latin1Types[0x1C], expected);
    EXPECT_EQ(latin1Types[0x1F], expected);
    EXPECT_EQ(latin1Types[0x7F], expected);
    expected = EncodingType::Ascii;
    EXPECT_EQ(latin1Types[' '], expected);
    EXPECT_EQ(latin1Types['A'], expected);
    EXPECT_EQ(latin1Types['a'], expected);
    EXPECT_EQ(latin1Types['~'], expected);
    expected = EncodingType::Control;
    EXPECT_EQ(latin1Types[0x80], expected);
    EXPECT_EQ(latin1Types[0x8F], expected);
    EXPECT_EQ(latin1Types[0x90], expected);
    EXPECT_EQ(latin1Types[0x9F], expected);
    expected = EncodingType::Fallback;
    EXPECT_EQ(latin1Types[0xA0], expected);
    EXPECT_EQ(latin1Types[0xFF], expected);

    auto* cp037 = CreateConverter("CP037");
    ASSERT_NE(cp037, nullptr);
    const auto cp037Types = GetCodepointTypes(cp037);
    CloseConverter(cp037);
    for (std::size_t i = 0U; i < 64U; ++i)
    {
        EXPECT_EQ(cp037Types[i], EncodingType::Control) << "i=" << i;
    }
    EXPECT_EQ(cp037Types[0xFF], EncodingType::Control);
    for (std::size_t i = 64U; i < none.size() - 1U; ++i)
    {
        EXPECT_EQ(cp037Types[i], EncodingType::Fallback) << "i=" << i;
    }
}

TEST(TestHelperFunctions, GetBuildInfo)
{
    const auto info = GetBuildInfo();

    ASSERT_EQ(info.size(), 10U);
    EXPECT_EQ(info[0].first, "Product");
    EXPECT_FALSE(info[0].second.empty());
    EXPECT_EQ(info[1].first, "Version");
    EXPECT_EQ(info[2].first, "Git commit");
    EXPECT_EQ(info[3].first, "Build type");
    EXPECT_EQ(info[4].first, "Compiler");
    EXPECT_EQ(info[5].first, "Platform");
    EXPECT_EQ(info[6].first, "Architecture");
    EXPECT_EQ(info[7].first, "CMake");
    EXPECT_EQ(info[8].first, "Boost");
    EXPECT_EQ(info[9].first, "ICU");
}

TEST(TestHelperFunctions, GetMiscBuildInfo)
{
    const std::regex semanticVersionPattern(R"(^[0-9]+\.[0-9]+\.[0-9]+$)");

    EXPECT_FALSE(GetCompilerWithVersion().empty());
    EXPECT_FALSE(GetBuildType().empty());
    EXPECT_FALSE(GetPlatformName().empty());
    EXPECT_FALSE(GetTargetArchitecture().empty());
    EXPECT_TRUE(std::regex_match(GetBoostVersion(), semanticVersionPattern));
    EXPECT_TRUE(std::regex_match(GetIcuVersion(), semanticVersionPattern));
}

TEST(TestHelperFunctions, HasNoGlyph)
{
    EXPECT_TRUE(HasNoGlyph(Codepoint(0U)));
    EXPECT_TRUE(HasNoGlyph(Codepoint(0x1FU)));
    EXPECT_TRUE(HasNoGlyph(Codepoint(0x7FU)));
    EXPECT_TRUE(HasNoGlyph(Codepoint(0x200BU)));
    EXPECT_TRUE(HasNoGlyph(Codepoint(0xD800U)));
    EXPECT_TRUE(HasNoGlyph(Codepoint(0xFFFFU)));
    EXPECT_FALSE(HasNoGlyph(Codepoint('A')));
}

TEST(TestHelperFunctions, PrepareConsoleForUtf8)
{
    EXPECT_NO_THROW(PrepareConsoleForUtf8());
}

