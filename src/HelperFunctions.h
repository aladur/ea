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

#ifndef HELPERFUNCTIONS_INCLUDED
#define HELPERFUNCTIONS_INCLUDED

#include "Codepoint.h"
#include "TypeDefinitions.h"
#include <type_traits>
#include <utility>
#include <string>
#include <string_view>
#include <array>
#include <vector>
#include <unordered_set>
#include <unordered_map>
#include <ostream>
#include <unicode/ucnv.h>

extern std::string to_string(EncodingType type);
extern std::ostream& operator<<(std::ostream& os, EncodingType type);
extern std::string to_string(BomType type);
extern std::ostream& operator<<(std::ostream& os, BomType type);
extern std::string AsHumanReadable(BomType type);
extern ColorMode ToColorMode(std::string colorString);
extern StatisticsMode ToStatisticsMode(std::string satisticsString);
extern bool IsValidEncoding(const std::string &encoding, std::string &error);
extern bool IsValidColorMode(const std::string &colorString);
extern bool IsValidOutputBom(const std::string &outputBomString);
extern std::string GetStandardName(UConverter* conv);
extern std::string GetName(const Codepoint &cp);
extern std::string GetBlockName(const Codepoint &cp);
extern EncodingType GetCodepointType(const Codepoint &cp, UConverter* conv);
extern bool IsSingleByteEncoding(const std::string &encoding);
extern std::string ToUtf8(const Codepoint &cp);
extern std::string ToUtf8(const Codepoint &cp, UConverter* conv);
extern std::string AsHex(const std::string &data);
extern std::string AsUnicodeEscaped(const Codepoint &cp);
extern std::vector<std::string> GetAvailableStandards();
extern std::vector<std::vector<std::string>> GetAvailableEncodings(
        const std::string &standard, bool withAliases, bool isSingleByte);
bool IsValidStandard(std::string standard);
extern std::string AsHexEscaped(const Codepoint &cp);
extern Codepoint GetUtf8Character(const char *data, int size);
extern EncodingTypes ToCategories(const std::string categoryString,
        std::string &invalidCategory);
extern std::unordered_set<Codepoint> ToUnicodeCodepoints(
        const std::string &unicodeCodepointsString,
        std::string &invalidUnicodeCodepoints);
extern EncodingTypes ToEncodingTypes(EncodingType encodingType);
extern OutputBomMode ToOutputBomMode(std::string outputBomString);
extern void PrepareConsoleForUtf8();
extern std::array<EncodingType, 256U> GetCodepointTypes(UConverter* conv);
extern UConverter* CreateConverter(const std::string &encoding);
extern void CloseConverter(UConverter *conv);
extern std::string GetCompilerWithVersion();
extern std::string_view GetBuildType();
extern std::string_view GetPlatformName();
extern std::string_view GetTargetArchitecture();
extern std::string GetBoostVersion();
extern std::string GetIcuVersion();
extern std::vector<std::pair<std::string, std::string>> GetBuildInfo();

inline EncodingTypes operator| (EncodingTypes lhs, EncodingTypes rhs)
{
    using T1 = std::underlying_type_t<EncodingTypes>;

    return static_cast<EncodingTypes>(static_cast<T1>(lhs) |
                                      static_cast<T1>(rhs));
}

inline EncodingTypes operator& (EncodingTypes lhs, EncodingTypes rhs)
{
    using T1 = std::underlying_type_t<EncodingTypes>;

    return static_cast<EncodingTypes>(static_cast<T1>(lhs) &
                                      static_cast<T1>(rhs));
}

inline bool operator== (EncodingTypes lhs, EncodingTypes rhs)
{
    using T1 = std::underlying_type_t<EncodingTypes>;

    return static_cast<T1>(lhs) == static_cast<T1>(rhs);
}

inline bool operator!= (EncodingTypes lhs, EncodingTypes rhs)
{
    using T1 = std::underlying_type_t<EncodingTypes>;

    return static_cast<T1>(lhs) != static_cast<T1>(rhs);
}

inline EncodingTypes operator|= (EncodingTypes &lhs, EncodingTypes rhs)
{
    return lhs = lhs | rhs;
}

inline EncodingTypes operator&= (EncodingTypes &lhs, EncodingTypes rhs)
{
    return lhs = lhs & rhs;
}

inline EncodingTypes operator~ (EncodingTypes rhs)
{
    using T1 = std::underlying_type_t<EncodingTypes>;

    return static_cast<EncodingTypes>(~static_cast<T1>(rhs));
}

inline bool HasNoGlyph(Codepoint cp)
{
    static std::unordered_map<std::uint32_t, bool> cache;

    const auto iter = cache.find(cp.Value());
    if (iter != cache.cend())
    {
        return iter->second;
    }

    const auto charType = u_charType(cp.Value());

    const bool result =
        // ISO control characters, Cc U+0000 .. U+001F and U+007F .. U+009F.
        charType == U_CONTROL_CHAR ||
        // Invisible codepoints, Cf and also Mn, Lo, Cn
        u_hasBinaryProperty(cp.Value(), UCHAR_DEFAULT_IGNORABLE_CODE_POINT) ||
        // Surrogates, Cs U+D800 .. U+DFFF
        U_IS_SURROGATE(cp.Value()) ||
        // Non assigned, Cn
        U_IS_UNICODE_NONCHAR(cp.Value());

    cache[cp.Value()] = result;

    return result;
}
#endif

