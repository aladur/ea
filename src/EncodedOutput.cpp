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
#include <string>
#include <array>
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
        bool withColor,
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
    , withColor_(withColor)
    , categoryFilter_(categoryFilter)
    , outputBomMode_(outputBomMode)
    , conv_(conv)
    , filename_(optFilename.value_or(std::string("(standard input)")))
    , optOutputFilePath_(optOutputFilePath)
    , currentColor_(Color::RESET)
    , isWithCategories_(printLines_ || printCategories_)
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

    for (std::uint32_t ch = 0U; ch < fallbackStrings_.size(); ++ch)
    {
        fallbackStrings_[ch] = ToUtf8(ch, conv_);
    }

    lineBuffer_.reserve(256U);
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

void EncodedOutput::PrintLine(bool isLastLine)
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

    if (!isLastLine && categoriesPerLine_ == EncodingTypes::None)
    {
        categoriesPerLine_ = EncodingTypes::Empty;
    }

    if ((categoryFilter_ & categoriesPerLine_) != EncodingTypes::None)
    {
        if (printFilename_)
        {
            if (withColor_)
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
            if (withColor_)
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
            PrintCategories(categoriesPerLine_);
        }

        if (withColor_)
        {
            UpdateColor(Color::RESET);
        }
        ostream_ << lineBuffer_ << "\n";
    }

    categoriesPerLine_ = EncodingTypes::None;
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

void EncodedOutput::PrintLine(const std::string &text)
{
    if (printFilename_)
    {
        if (withColor_)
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

void EncodedOutput::Output(const TypedCodepoint &tcp,
        const std::string &asString)
{
    if (printLines_)
    {
        switch(tcp.type)
        {
            case EncodingType::Ascii:
                lineBuffer_.push_back(static_cast<char>(tcp.codepoint.Value()));
                break;

            case EncodingType::Fallback:
                lineBuffer_.append(fallbackStrings_[tcp.codepoint]);
                break;

            case EncodingType::Unicode:
                lineBuffer_.append(
                        HasNoGlyph(tcp.codepoint) ?
                        AsUnicodeEscaped(tcp.codepoint) : asString);
                break;

            case EncodingType::Control:
            [[fallthrough]];
            case EncodingType::Indeterminate:
                lineBuffer_.append(AsHexEscaped(tcp.codepoint));
                break;
        }

        if (isWithCategories_)
        {
            categoriesPerLine_ |= ToEncodingTypes(tcp.type);
        }
    }

    if (isWriteOutputFile_)
    {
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

        outputFileBuffer_.append(
                (tcp.type == EncodingType::Ascii ||
                 tcp.type == EncodingType::Unicode ||
                 tcp.type == EncodingType::Control) ?
                asString : ConvertToUtf8(tcp));
    }
}

void EncodedOutput::PrintCategories(EncodingTypes categories)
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

        if (withColor_)
        {
            ostream_ << (isSet ? props.color : Color::RESET);
        }

        ostream_ << (isSet ? props.id : '-');
    }

    if (withColor_)
    {
        ostream_ << Color::BLUE << ':' << Color::RESET;
    }
    else
    {
        ostream_ << ':';
    }
}

std::string EncodedOutput::ConvertToUtf8(const TypedCodepoint &tcp)
{
    switch (tcp.type)
    {
        case EncodingType::Control:
            [[fallthrough]];
        case EncodingType::Ascii:
            return std::string(1, static_cast<char>(tcp.codepoint.Value()));

        case EncodingType::Unicode:
            return ToUtf8(tcp.codepoint);

        case EncodingType::Fallback:
            return fallbackStrings_[tcp.codepoint & 0xFFU];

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
