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

#include "Definitions.h"
#include "EncodingApplication.h"
#include "EncodedScanner.h"
#include "CharacterStatistics.h"
#include "TypeDefinitions.h"
#include "Codepoint.h"
#include "HelperFunctions.h"
#include "IcuExtensions.h"
#include "EncodedOutput.h"
#include <boost/program_options.hpp>
#include <unicode/uchar.h>
#include <cassert>
#include <cstddef>
#include <stdexcept>
#include <optional>
#include <utility>
#include <sstream>
#include <string>
#include <sstream>
#include <unordered_set>
#include <iostream>

EncodingApplication::EncodingApplication(
        std::istream &is,
        const std::string &fallbackEncoding,
        bool printLines,
        bool printSummary,
        bool printBom,
        bool printTotalSum,
        bool printFilename,
        bool printLineNumber,
        bool printCategories,
        bool isPrintUnicodeCodepoints,
        StatisticsMode statisticsMode,
        ColorMode colorMode,
        EncodingTypes categoryFilter,
        OutputBomMode outputBomMode,
        std::unordered_set<Codepoint> excludeUnicodeCodepoints,
        std::optional<std::string> optFilename,
        std::optional<fs::path> optOutputFilePath)
    : istream_(is)
    , fallbackEncoding_(fallbackEncoding)
    , printSummary_(printSummary)
    , printBom_(printBom)
    , printTotalSum_(printTotalSum)
    , isPrintUnicodeCodepoints_(isPrintUnicodeCodepoints)
    , statisticsMode_(statisticsMode)
    , colorMode_(colorMode)
    , categoryFilter_(categoryFilter)
    , excludeUnicodeCodepoints_(std::move(excludeUnicodeCodepoints))
    , conv_(CreateConverter(fallbackEncoding_))
    , output_(std::cout,
                printLines,
                printFilename,
                printLineNumber,
                printCategories,
                categoryFilter_,
                outputBomMode,
                conv_,
                optFilename,
                optOutputFilePath)
{
    if (!istream_.good())
    {
        std::stringstream messageStream;

        messageStream << "Input stream is not in good state";
        throw std::runtime_error(messageStream.str());
    }
}


EncodingApplication::~EncodingApplication()
{
    CloseConverter(conv_);
    conv_ = nullptr;
}

int EncodingApplication::Run()
{
    assert(GetEncodingNames().size() == GetEncodingTypes().size());
    EncodedScanner scanner(istream_, fallbackEncoding_,
            std::move(excludeUnicodeCodepoints_));
    using T = std::underlying_type_t<EncodingTypes>;
    constexpr const std::uint8_t STATISTICS_SIZE =
        static_cast<T>(EncodingType::Indeterminate) + 1U;
    std::array<CharacterStatistics, STATISTICS_SIZE> statistics{};
    const auto standardName = GetStandardName(conv_);
    const auto family = GetFamily(standardName);
    const bool isAscii = (family == "ASCII");
    const bool isEbcdic = (family == "EBCDIC");
    bool isFirst = true;
    BomType bomType{};
    bool withColor = (colorMode_ == ColorMode::Always ||
                      (colorMode_ == ColorMode::Auto && IS_ATTY(STDOUT_FD)));
    auto categories = EncodingTypes::None;
    const auto fallbackEncodingTypes = GetCodepointTypes(conv_);
    bool isCR = false;
    bool hasInput = false;
    bool isCollectStatistics = isPrintUnicodeCodepoints_ || printSummary_ ||
        statisticsMode_ != StatisticsMode::None;

    if (isCollectStatistics)
    {
        for (const auto encodingType : GetEncodingTypes())
        {
            const auto maxValue = ((encodingType == EncodingType::Unicode) ?
                 Unicode::MAX.Value() : 255U);
            statistics[static_cast<T>(encodingType)] =
                CharacterStatistics(maxValue);
        }
    }

    do
    {
        Codepoint codepoint;
        EncodingType encodingType;
        std::string asString;

        hasInput = scanner.GetNext(codepoint, encodingType, asString);

        if (hasInput)
        {
            if (encodingType == EncodingType::Fallback)
            {
                encodingType = fallbackEncodingTypes[codepoint.Value()];
            }

            const bool isNewLine = encodingType == EncodingType::Control &&
                ((isAscii && codepoint == Codepoint(0x0A)) ||
                 (isEbcdic && (codepoint == Codepoint(0x15) ||
                               codepoint == Codepoint(0x25))));
            bool wasSingleCR = (isAscii && isCR && !isNewLine);
            isCR = (encodingType == EncodingType::Control &&
                codepoint == Codepoint(0x0D));
            if (!isCR && !isNewLine)
            {
                categories |= ToEncodingTypes(encodingType);
            }

            if (wasSingleCR)
            {
                // Previous codepoint was a CR without LF.
                const TypedCodepoint typed{Codepoint(0x0D),
                                           EncodingType::Control};

                categories |= ToEncodingTypes(EncodingType::Control);
                if (isCollectStatistics)
                {
                    statistics[static_cast<T>(typed.type)].Add(typed.codepoint);
                }

                if (withColor)
                {
                    UpdateColor(encodingType);
                }
                output_.Output(typed, asString);
            }

            if (isCR)
            {
                continue;
            }

            if (isNewLine)
            {
                if (categories == EncodingTypes::None)
                {
                    categories = EncodingTypes::Empty;
                }
                output_.PrintLine(withColor, categories);
                categories = EncodingTypes::None;
                continue;
            }
            else if (isCollectStatistics)
            {
                statistics[static_cast<T>(encodingType)].Add(codepoint);
            }

            if (withColor)
            {
                UpdateColor(encodingType);
            }
            output_.Output({codepoint, encodingType}, asString);

            if (isFirst)
            {
                bomType = EvaluateBomType(codepoint,
                        static_cast<unsigned>(asString.size()));
            }
        }
        isFirst = false;

    } while (hasInput);

    output_.PrintLine(withColor, categories, true);
    categories = EncodingTypes::None;

    if (printBom_)
    {
        std::stringstream lineStream;

        lineStream << "BOM: " << AsHumanReadable(bomType);
        output_.PrintLine(withColor, lineStream.str());
    }

    if (printSummary_)
    {
        std::size_t sum = 0U;
        std::stringstream lineStream;

        for (int i = 0; i < static_cast<int>(GetEncodingNames().size()); ++i)
        {
            const auto encodingType = GetEncodingTypes()[i];

            const auto count =
                statistics[static_cast<T>(encodingType)].GetCount();
            sum += count;
            if ((categoryFilter_ & ToEncodingTypes(encodingType)) ==
                EncodingTypes::None)
            {
                continue;
            }

            lineStream.clear();
            lineStream.str("");
            lineStream << count << " " << GetEncodingNames()[i] <<
                " characters";
            output_.PrintLine(withColor, lineStream.str());
        }

        if (printTotalSum_)
        {
            lineStream.clear();
            lineStream.str("");
            lineStream << sum << " characters in total";
            output_.PrintLine(withColor, lineStream.str());
        }
    }

    if (statisticsMode_ != StatisticsMode::None)
    {
        for (int i = 0; i < static_cast<int>(GetEncodingNames().size()); ++i)
        {
            const auto encodingType = GetEncodingTypes()[i];
            if ((categoryFilter_ & ToEncodingTypes(encodingType)) ==
                EncodingTypes::None)
            {
                continue;
            }

            const auto &stat = statistics[static_cast<T>(encodingType)];
            std::stringstream lineStream;
            bool hasNoGlyph = false;

            lineStream << "List of " << GetEncodingNames()[i] << " characters";
            output_.PrintLine(withColor, lineStream.str());

            for (const auto codepoint : stat.GetCodepoints())
            {
                const auto count = stat.GetCount(codepoint);
                std::string utf8Char =
                    (encodingType == EncodingType::Fallback) ?
                        ToUtf8(codepoint, conv_) :
                        ((encodingType == EncodingType::Control ||
                          encodingType == EncodingType::Indeterminate) ?
                        "" : ToUtf8(codepoint));

                lineStream.clear();
                lineStream.str("");
                if (encodingType == EncodingType::Unicode ||
                    encodingType == EncodingType::Ascii)
                {
                    std::string hexDigits;

                    if (statisticsMode_ != StatisticsMode::Brief)
                    {
                        hexDigits = AsHex(utf8Char);
                    }

                    if (HasNoGlyph(codepoint))
                    {
                        utf8Char = Utf8::DOTTED_SQUARE;
                        hasNoGlyph = true;
                    }

                    lineStream << std::dec << count << " " << utf8Char;

                    if (statisticsMode_ != StatisticsMode::Brief)
                    {
                        lineStream << " " << codepoint << " " << hexDigits;
                    }

                    if (statisticsMode_ == StatisticsMode::Full)
                    {
                        lineStream << " " << GetBlockName(codepoint) <<
                            " [" << GetName(codepoint) << "]";
                    }
                }
                else
                {
                    lineStream << std::dec << count << " " <<
                        std::uppercase << std::setw(2) << std::setfill('0') <<
                        std::hex << codepoint.Value() << " " << utf8Char;
                }

                output_.PrintLine(withColor, lineStream.str());
            }

            if (hasNoGlyph)
            {
                lineStream.clear();
                lineStream.str("");
                lineStream <<
                    "Unicode codepoints without a glyph are displayed as " <<
                    Utf8::DOTTED_SQUARE;
                output_.PrintLine(withColor, lineStream.str());
            }
        }
    }

    if (isPrintUnicodeCodepoints_)
    {
        const auto encodingType = EncodingType::Unicode;
        const auto &stat = statistics[static_cast<T>(encodingType)];
        bool withDelimiter = false;

        for (const auto codepoint : stat.GetCodepoints())
        {
            if (withDelimiter)
            {
                std::cout << ',';
            }

            std::cout << codepoint;
            withDelimiter = true;
        }

        std::cout << "\n";
    }

    const auto &optOutputFilePath = output_.GetOptOutputFilePath();
    if (output_.HasReplacementCharacter() && optOutputFilePath.has_value())
    {
        const char *s1 =
            (optOutputFilePath.value().string().size() > 22U) ? "\n" : " ";
        const char *s2 =
            (optOutputFilePath.value().string().size() > 22U) ? " " : "\n";

        std::cerr <<
            "Warning: In the output file " << optOutputFilePath.value() <<
            s1 << "at least one codepoint has" << s2 <<
            "been converted to UTF-8 REPLACEMENT CHARACTER (" <<
            Utf8::REPLACEMENT_CHARACTER << ").\n"
            "Reason: Codepoints of category INDETERMINATE cannot be "
            "converted to UTF-8.\n";

        if (fallbackEncoding_ == "none")
        {
            std::cerr <<
                "Defining a fallback encoding with --encoding can potentially "
                "resolve this.\n";
        }
    }

    return 0;
}

void EncodingApplication::UpdateColor(EncodingType encodingType)
{
    const char *color = nullptr;

    if (encodingType == EncodingType::Ascii)
    {
        color = Color::RESET;
    }
    else if (encodingType == EncodingType::Unicode)
    {
        color = Color::GREEN;
    }
    else if (encodingType == EncodingType::Control)
    {
        color = Color::CYAN;
    }
    else if (encodingType == EncodingType::Fallback)
    {
        color = Color::YELLOW;
    }
    else if (encodingType == EncodingType::Indeterminate)
    {
        color = Color::RED;
    }

    if (color != nullptr)
    {
        output_.UpdateColor(color);
    }
}

const std::vector<EncodingType> &EncodingApplication::GetEncodingTypes()
{
    static const std::vector<EncodingType> encodingTypes{
        EncodingType::Control,
        EncodingType::Ascii,
        EncodingType::Unicode,
        EncodingType::Fallback,
        EncodingType::Indeterminate,
    };

    return encodingTypes;
}

const std::vector<std::string> &EncodingApplication::GetEncodingNames()
{
    static const std::vector<std::string> encodingNames{
        "CONTROL",
        "ASCII",
        "UNICODE",
        "FALLBACK(" + fallbackEncoding_ + ")",
        "INDETERMINATE",
    };

    return encodingNames;
}

BomType EncodingApplication::EvaluateBomType(Codepoint &cp, unsigned size)
{
    if (cp == Codepoint(0xFEFFU))
    {
        switch (size)
        {
            case 3U:
                return BomType::Utf8;
                break;
            case 2U:
                return BomType::Utf16LE;
                break;
        }
    }
    else if (cp == Codepoint(0xFFFEU))
    {
        switch (size)
        {
            case 2U:
                return BomType::Utf16BE;
                break;
        }
    }

    return BomType::None;
}

