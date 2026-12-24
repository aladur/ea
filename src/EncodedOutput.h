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

#ifndef RICHLINEPRINTER_INCLUDED
#define RICHLINEPRINTER_INCLUDED

#include "TypeDefinitions.h"
#include <cstddef>
#include <string>
#include <array>
#include <ostream>
#include <fstream>
#include <optional>
#include <filesystem>
#include <unicode/ucnv.h>

namespace fs = std::filesystem;

class EncodedOutput
{
public:
    EncodedOutput() = delete;
    EncodedOutput(
            std::ostream &os,
            bool printLines,
            bool printFilename,
            bool printLineNumber,
            bool printCategories,
            bool withColor,
            EncodingTypes categoryFilter,
            OutputBomMode outputBomMode,
            UConverter* conv,
            std::optional<std::string> optFilename = std::nullopt,
            std::optional<fs::path> optOutputFilePath = std::nullopt);
    EncodedOutput(std::ostream&& stream) = delete;
    ~EncodedOutput();

    void PrintLine(bool isLastLine = false);
    void PrintLine(const std::string &text);
    void UpdateColor(const char *color);
    void Output(const TypedCodepoint &typedCodepoint,
            const std::string &asString);
    bool HasReplacementCharacter() const;
    const std::optional<fs::path> &GetOptOutputFilePath() const;

protected:
    void PrintCategories(EncodingTypes categories);
    std::string ConvertToUtf8(const TypedCodepoint &tcp);

private:
    std::ostream &ostream_;
    std::string lineBuffer_;
    std::ofstream outputFileStream_;
    std::string outputFileBuffer_;
    bool printLines_{};
    bool printFilename_{};
    bool printLineNumber_{};
    bool printCategories_{};
    bool withColor_{};
    EncodingTypes categoryFilter_{EncodingTypes::None};
    EncodingTypes categoriesPerLine_{EncodingTypes::None};
    OutputBomMode outputBomMode_{OutputBomMode::AsInput};
    UConverter* conv_;
    std::string filename_;
    std::optional<fs::path> optOutputFilePath_;
    std::array<std::string, 256U> fallbackStrings_;
    std::size_t lineNumber_{1U};
    const char *currentColor_{};
    bool hasReplacementCharacter_{};
    bool isBomProcessed_{};
    bool isWriteOutputFile_{};
    bool isWithCategories_{};
};

#endif

