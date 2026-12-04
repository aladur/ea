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
#include "TypeDefinitions.h"
#include "HelperFunctions.h"
#include "EncodedOutput.h"
#include <optional>
#include <ios>
#include <vector>
#include <sstream>
#include <ostream>
#include <fstream>
#include <filesystem>
#include <iostream>
#include <unicode/ucnv.h>

namespace fs = std::filesystem;

EncodedOutput::EncodedOutput(
        std::ostream &os,
        bool printLines,
        bool printFilename,
        bool printLineNumber,
        bool printCategories,
        EncodingTypes categoryFilter,
        OutputBomMode outputBomMode,
        UConverter* conv,
        std::optional<std::string> optFilename,
        std::optional<fs::path> optOutputFilePath)
    : ostream_(os)
    , printLines_(printLines)
    , printFilename_(printFilename)
    , printLineNumber_(printLineNumber)
    , printCategories_(printCategories)
    , categoryFilter_(categoryFilter)
    , outputBomMode_(outputBomMode)
    , conv_(conv)
    , filename_(optFilename.value_or(std::string("(standard input)")))
    , optOutputFilePath_(optOutputFilePath)
    , currentColor_(Color::RESET)
{
    if (optOutputFilePath.has_value())
    {
        outputFileStream_ =
            std::ofstream(optOutputFilePath.value(), std::ios::binary);
        if (!outputFileStream_.is_open())
        {
            std::stringstream messageStream;

            messageStream << "Error opening " <<
                    optOutputFilePath.value().string();
            throw std::runtime_error(messageStream.str());
        }

        isWriteOutputFile_ = true;
    }
}

EncodedOutput::~EncodedOutput()
{
    if (isWriteOutputFile_)
    {
        if (!outputFileBuffer_.empty())
        {
#ifdef _WIN32
            outputFileStream_ << outputFileBuffer_ << "\r\n";
#else
            outputFileStream_ << outputFileBuffer_ << "\n";
#endif
        }

        outputFileStream_.close();
    }
}

void EncodedOutput::PrintLine(bool withColor, EncodingTypes categories,
        bool isLastLine)
{
    if (isWriteOutputFile_ && !isLastLine)
    {
#ifdef _WIN32
    outputFileStream_ << outputFileBuffer_ << "\r\n";
#else
    outputFileStream_ << outputFileBuffer_ << "\n";
#endif
    outputFileBuffer_.clear();
    }

    if (!printLines_)
    {
        return;
    }

    if ((categoryFilter_ & categories) != EncodingTypes::None)
    {
        if (printFilename_)
        {
            if (withColor)
            {
                ostream_ << Color::MAGENTA << filename_ <<
                    Color::BLUE << ":" << Color::RESET;
            }
            else
            {
                ostream_ << filename_ << ":";
            }
        }

        if (printLineNumber_)
        {
            if (withColor)
            {
                ostream_ << Color::GREEN << std::dec << lineNumber_ <<
                    Color::BLUE << ":" << Color::RESET;
            }
            else
            {
                ostream_ << std::dec << lineNumber_ << ":";
            }
        }

        if (printCategories_)
        {
            PrintCategories(withColor, categories);
        }

        if (withColor)
        {
            UpdateColor(Color::RESET);
        }
        ostream_ << lineBuffer_ << "\n";
    }

    lineBuffer_.clear();
    ++lineNumber_;
}

void EncodedOutput::UpdateColor(const char *color)
{
    if (currentColor_ != color)
    {
        currentColor_ = color;
        lineBuffer_.append(currentColor_);
    }
}

void EncodedOutput::PrintLine(bool withColor, const std::string &text)
{
    if (printFilename_)
    {
        if (withColor)
        {
            ostream_ << Color::MAGENTA << filename_ <<
                Color::BLUE << ":" << Color::RESET;
        }
        else
        {
            ostream_ << filename_ << ":";
        }
    }

    ostream_ << text << "\n";
}

void EncodedOutput::Output(const TypedCodepoint &tcp)
{
    if (printLines_)
    {
        lineBuffer_.append(AsUtf8String(tcp));
    }

    if (!isBomProcessed_)
    {
        isBomProcessed_ = true;

        switch (outputBomMode_)
        {
            case OutputBomMode::Yes:
                if (isWriteOutputFile_)
                {
                    outputFileBuffer_.append(Utf8::BOM);
                }
                [[fallthrough]];
            case OutputBomMode::No:
                if (tcp.codepoint == Codepoint(0xFEFF))
                {
                    return;
                }
                break;

            case OutputBomMode::AsInput:
                break;
        }
    }

    if (isWriteOutputFile_)
    {
        outputFileBuffer_.append(ConvertToUtf8(tcp));
    }
}

void EncodedOutput::PrintCategories(bool withColor, EncodingTypes categories)
{
    struct CategoryProps_t
    {
        char id;
        EncodingTypes type;
        const char *color;
    };
    static const std::vector<CategoryProps_t> categoryProperties{
        { 'a', EncodingTypes::Ascii, Color::RESET },
        { 'u', EncodingTypes::Unicode, Color::GREEN },
        { 'f', EncodingTypes::Fallback, Color::YELLOW },
        { 'i', EncodingTypes::Indeterminate, Color::RED },
        { 'c', EncodingTypes::Control, Color::CYAN },
        { 'e', EncodingTypes::Empty, Color::RESET },
    };

    for (const auto &props : categoryProperties)
    {
        const bool isSet = ((categories & props.type) != EncodingTypes::None);

        if (withColor)
        {
            ostream_ << (isSet ? props.color : Color::RESET);
        }

        ostream_ << (isSet ? props.id : '-');
    }

    if (withColor)
    {
        ostream_ << Color::BLUE << ':' << Color::RESET;
    }
    else
    {
        ostream_ << ':';
    }
}

std::string EncodedOutput::AsUtf8String(const TypedCodepoint &tcp) const
{
    static bool isInitialized = false;
    static std::array<std::string, 128U> asciiStrings{};
    static std::array<std::string, 256U> fallbackStrings{};

    if (!isInitialized)
    {
        for (std::uint32_t ch = 0U; ch < asciiStrings.size(); ++ch)
        {
            asciiStrings[ch] = ToUtf8(ch);
        }

        for (std::uint32_t ch = 0U; ch < fallbackStrings.size(); ++ch)
        {
            fallbackStrings[ch] = ToUtf8(ch, conv_);
        }

        isInitialized = true;
    }

    const bool isCf =
        tcp.type == EncodingType::Unicode && u_iscntrl(tcp.codepoint.Value());

    switch (tcp.type)
    {
        case EncodingType::Control:
            [[fallthrough]];
        case EncodingType::Indeterminate:
            return AsControlCharacter(tcp.codepoint);

        case EncodingType::Ascii:
            return asciiStrings[tcp.codepoint];

        case EncodingType::Unicode:
            if (u_charType(tcp.codepoint) == U_CONTROL_CHAR)
            {
                std::stringstream stream;
                stream << tcp.codepoint;
                return stream.str();
            }
            else if (isCf)
            {
                std::stringstream stream;
                stream << AsEscaped(tcp.codepoint);
                return stream.str();
            }
            return ToUtf8(tcp.codepoint);

        case EncodingType::Fallback:
            return fallbackStrings[tcp.codepoint];
    }

    return {};
}

std::string EncodedOutput::ConvertToUtf8(const TypedCodepoint &tcp)
{
    static bool isInitialized = false;
    static std::array<std::string, 128U> asciiStrings{};
    static std::array<std::string, 256U> fallbackStrings{};

    if (!isInitialized)
    {
        for (std::uint8_t ch = 0U; ch < asciiStrings.size(); ++ch)
        {
            asciiStrings[ch] = std::string(1, ch);
        }

        for (std::uint32_t ch = 0U; ch < fallbackStrings.size(); ++ch)
        {
            fallbackStrings[ch] = ToUtf8(ch, conv_);
        }

        isInitialized = true;
    }

    switch (tcp.type)
    {
        case EncodingType::Control:
            return std::string(1, tcp.codepoint & '\xFF');

        case EncodingType::Ascii:
            return asciiStrings[tcp.codepoint & 0xFFU];

        case EncodingType::Unicode:
            return ToUtf8(tcp.codepoint);

        case EncodingType::Fallback:
            return fallbackStrings[tcp.codepoint & 0xFFU];

        case EncodingType::Indeterminate:
            // For unknown codepoint use UTF-8 replacement character.
            hasReplacementCharacter_ = true;
            return std::string(Utf8::REPLACEMENT_CHARACTER);
    }

    return {};
}

bool EncodedOutput::HasReplacementCharacter() const
{
    return hasReplacementCharacter_;
}

const std::optional<fs::path> &EncodedOutput::GetOptOutputFilePath() const
{
    return optOutputFilePath_;
}
