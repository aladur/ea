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

#include "EncodedOutput.h"
#include "HelperFunctions.h"
#include <gtest/gtest.h>
#include <stdexcept>
#include <string>
#include <chrono>
#include <sstream>
#include <fstream>
#include <filesystem>

namespace fs = std::filesystem;

using namespace std::string_literals;

namespace
{
    fs::path CreateUniqueFilePath(const char *suffix)
    {
        const auto timestamp =
            std::chrono::steady_clock::now().time_since_epoch().count();

        return fs::temp_directory_path() /
            ("output-" + std::to_string(timestamp) + "-" + suffix);
    }

    std::string ReadFile(const fs::path &path, std::error_code &ec)
    {
        std::ifstream stream(path);
        if (!stream.is_open())
        {
            ec = std::make_error_code(std::errc::io_error);
            return {};
        }

        std::string result{
            std::istreambuf_iterator<char>(stream),
            std::istreambuf_iterator<char>()};

        if (stream.bad())
        {
            ec = std::make_error_code(std::errc::io_error);
        }

        return result;
    }
}

class TestEncodedOutput : public ::testing::Test
{
protected:
    void SetUp() override
    {
        converter_ = CreateConverter("cp1252");
        ASSERT_NE(converter_, nullptr);
    }

    void TearDown() override
    {
        CloseConverter(converter_);
        converter_ = nullptr;
    }

    UConverter *converter_{};
};

TEST_F(TestEncodedOutput, PrintFilenameLineNumberCategoriesAndText)
{
    std::ostringstream ostream;

    EncodedOutput output(
        ostream,
        true,
        true,
        true,
        true,
        false,
        EncodingTypes::All,
        OutputBomMode::No,
        converter_,
        "input.txt");

    output.Output(TypedCodepoint{Codepoint('A'), EncodingType::Ascii}, "A");
    auto tcp = TypedCodepoint{Codepoint(0x09), EncodingType::Control};
    output.Output(tcp, "\t");
    tcp = TypedCodepoint{Codepoint(0x80), EncodingType::Fallback}; // Euro
    output.Output(tcp, "\x80");
    output.PrintLine();
    EXPECT_EQ(ostream.str(), "input.txt:1:a-f-c-:A\\x09\u20AC\n");
}

TEST_F(TestEncodedOutput, PrintWithCategoryFilterNoOutput)
{
    std::ostringstream ostream;

    EncodedOutput output(
        ostream,
        true,
        true,
        false,
        false,
        false,
        EncodingTypes::Unicode,
        OutputBomMode::No,
        converter_);

    output.Output(TypedCodepoint{Codepoint('A'), EncodingType::Ascii}, "A");
    output.PrintLine();
    EXPECT_TRUE(ostream.str().empty());
}

TEST_F(TestEncodedOutput, PrintString)
{
    std::ostringstream ostream;

    EncodedOutput output(
        ostream,
        false,
        false,
        false,
        false,
        false,
        EncodingTypes::All,
        OutputBomMode::No,
        converter_,
        "data.txt");

    output.PrintLine(std::string("example"));
    EXPECT_EQ(ostream.str(), "example\n");
}

TEST_F(TestEncodedOutput, PrintStringWithFilename)
{
    std::ostringstream ostream;

    EncodedOutput output(
        ostream,
        true,
        true,
        true,
        false,
        false,
        EncodingTypes::All,
        OutputBomMode::No,
        converter_,
        "data.txt");

    output.PrintLine(std::string("example"));
    EXPECT_EQ(ostream.str(), "data.txt:example\n");
}

TEST_F(TestEncodedOutput, PrintColoredLine)
{
    std::ostringstream ostream;

    EncodedOutput output(
        ostream,
        true,
        false,
        false,
        false,
        true,
        EncodingTypes::Ascii,
        OutputBomMode::No,
        converter_);

    output.Output(TypedCodepoint{Codepoint('A'), EncodingType::Ascii}, "A");
    output.UpdateColor(Color::GREEN);
    output.Output(TypedCodepoint{Codepoint('B'), EncodingType::Ascii}, "B");
    output.PrintLine();
    const auto expected = "A"s + Color::GREEN + "B" + Color::RESET + "\n";
    EXPECT_EQ(ostream.str(), expected);
}

TEST_F(TestEncodedOutput, PrintAllCharacterCategories)
{
    std::ostringstream ostream;

    EncodedOutput output(
        ostream,
        true,
        false,
        false,
        false,
        false,
        EncodingTypes::All,
        OutputBomMode::No,
        converter_);

    auto tcp = TypedCodepoint{Codepoint('A'), EncodingType::Ascii};
    output.Output(tcp, "A");
    tcp = TypedCodepoint{Codepoint(0x00E9), EncodingType::Unicode};
    output.Output(tcp, "\u00E9");
    tcp = TypedCodepoint{Codepoint(0x09), EncodingType::Control};
    output.Output(tcp, "\t");
    tcp = TypedCodepoint{Codepoint(0x80), EncodingType::Fallback}; // Euro
    output.Output(tcp, "\x80");
    tcp = TypedCodepoint{Codepoint(0x81), EncodingType::Indeterminate};
    output.Output(tcp, "\x81");
    output.PrintLine();
    EXPECT_EQ(ostream.str(), "A\u00E9\\x09\u20AC\\x81\n");
}

TEST_F(TestEncodedOutput, OutputFileBomNo)
{
    const auto path = CreateUniqueFilePath("bom-no.txt");
    std::ostringstream ostream;

    {
        EncodedOutput output(
            ostream,
            false,
            false,
            false,
            false,
            false,
            EncodingTypes::All,
            OutputBomMode::No,
            converter_,
            std::nullopt,
            path);

        auto tcp = TypedCodepoint{Codepoint(0xFEFF), EncodingType::Unicode};
        output.Output(tcp, std::string(Utf8::BOM));
        tcp = TypedCodepoint{Codepoint('A'), EncodingType::Ascii};
        output.Output(tcp, "A");
        output.PrintLine(true);
    }

    std::error_code ec;
    const auto result = ReadFile(path, ec);
    EXPECT_FALSE(ec);
    fs::remove(path);

    EXPECT_EQ(result, "A\n");
}

TEST_F(TestEncodedOutput, OutputFileBomYes)
{
    const auto path = CreateUniqueFilePath("bom-yes.txt");
    std::ostringstream ostream;

    {
        EncodedOutput output(
            ostream,
            false,
            false,
            false,
            false,
            false,
            EncodingTypes::All,
            OutputBomMode::Yes,
            converter_,
            std::nullopt,
            path);

        auto tcp = TypedCodepoint{Codepoint(0xFEFF), EncodingType::Unicode};
        output.Output(tcp, std::string(Utf8::BOM));
        tcp = TypedCodepoint{Codepoint('A'), EncodingType::Ascii};
        output.Output(tcp, "A");
        output.PrintLine(true);
    }

    std::error_code ec;
    const auto result = ReadFile(path, ec);
    EXPECT_FALSE(ec);
    fs::remove(path);

    EXPECT_EQ(result, std::string(Utf8::BOM) + "A\n");
}

TEST_F(TestEncodedOutput, OutputFileBomAsInput)
{
    const auto path = CreateUniqueFilePath("bom-as-input.txt");
    std::ostringstream ostream;

    {
        EncodedOutput output(
            ostream,
            false,
            false,
            false,
            false,
            false,
            EncodingTypes::All,
            OutputBomMode::AsInput,
            converter_,
            std::nullopt,
            path);

        auto tcp = TypedCodepoint{Codepoint(0xFEFF), EncodingType::Unicode};
        output.Output(tcp, std::string(Utf8::BOM));
        tcp = TypedCodepoint{Codepoint('A'), EncodingType::Ascii};
        output.Output(tcp, "A");
        output.PrintLine(true);
    }

    std::error_code ec;
    auto result = ReadFile(path, ec);
    EXPECT_FALSE(ec);
    fs::remove(path);

    EXPECT_EQ(result, std::string(Utf8::BOM) + "A\n");

    {
        EncodedOutput output(
            ostream,
            false,
            false,
            false,
            false,
            false,
            EncodingTypes::All,
            OutputBomMode::AsInput,
            converter_,
            std::nullopt,
            path);

        auto tcp = TypedCodepoint{Codepoint('A'), EncodingType::Ascii};
        output.Output(tcp, "A");
        output.PrintLine(true);
    }

    result = ReadFile(path, ec);
    EXPECT_FALSE(ec);
    fs::remove(path);

    EXPECT_EQ(result, "A\n");
}

TEST_F(TestEncodedOutput, OutputFileConvertsToUtf8OrReplacementCharacter)
{
    const auto path = CreateUniqueFilePath("utf8.txt");
    std::ostringstream ostream;

    {
        auto output = EncodedOutput(
            ostream,
            false,
            false,
            false,
            false,
            false,
            EncodingTypes::All,
            OutputBomMode::No,
            converter_,
            std::nullopt,
            path);

        auto tcp = TypedCodepoint{Codepoint('A'), EncodingType::Ascii};
        output.Output(tcp, "A");
        tcp = TypedCodepoint{Codepoint(0x00E9), EncodingType::Unicode};
        output.Output(tcp, "\u00E9");
        tcp = TypedCodepoint{Codepoint(0x09), EncodingType::Control};
        output.Output(tcp, "\t");
        tcp = TypedCodepoint{Codepoint(0x80), EncodingType::Fallback}; // Euro
        output.Output(tcp, "\x80");
        tcp = TypedCodepoint{Codepoint(0x81), EncodingType::Indeterminate};
        output.Output(tcp, "\x81");
        output.PrintLine();
    }

    std::error_code ec;
    const auto result = ReadFile(path, ec);
    EXPECT_FALSE(ec);
    fs::remove(path);

    EXPECT_EQ(result, std::string("A\u00E9\x09\u20AC") +
              Utf8::REPLACEMENT_CHARACTER + "\n");
}

TEST_F(TestEncodedOutput, OutputFileSetReplacementCharacterFlag)
{
    const auto path = CreateUniqueFilePath("replacement-char-flag.txt");
    std::ostringstream ostream;

    {
        EncodedOutput output(
            ostream,
            false,
            false,
            false,
            false,
            false,
            EncodingTypes::None,
            OutputBomMode::No,
            converter_,
            std::nullopt,
            path);

        EXPECT_FALSE(output.HasReplacementCharacter());
        auto tcp = TypedCodepoint{Codepoint(0xFF), EncodingType::Indeterminate};
        output.Output(tcp, "");
        EXPECT_TRUE(output.HasReplacementCharacter());
        tcp = TypedCodepoint{Codepoint('A'), EncodingType::Ascii};
        output.Output(tcp, "");
        EXPECT_TRUE(output.HasReplacementCharacter());
        tcp = TypedCodepoint{Codepoint(0x0C), EncodingType::Control};
        output.Output(tcp, "");
        EXPECT_TRUE(output.HasReplacementCharacter());
    }

    fs::remove(path);
}

TEST_F(TestEncodedOutput, OutputFileGetOutputFilePath)
{
    const auto path = CreateUniqueFilePath("getter.txt");
    std::ostringstream ostream;

    {
        EncodedOutput output(
            ostream,
            false,
            false,
            false,
            false,
            false,
            EncodingTypes::None,
            OutputBomMode::No,
            converter_,
            std::nullopt,
            path);

        if (output.GetOptOutputFilePath().has_value())
        {
            EXPECT_EQ(output.GetOptOutputFilePath().value(), path);
        }
        else
        {
            EXPECT_TRUE(false) << "Output file path is expected to be set";
        }
    }

    fs::remove(path);
}

TEST_F(TestEncodedOutput, UnopenableOutputFileThrows)
{
    const auto path =
        fs::temp_directory_path() / "missing-dir" / "file.txt";
    std::ostringstream ostream;

    std::error_code ec;
    fs::remove_all(path.parent_path(), ec);

    EXPECT_THROW(
        {
            EncodedOutput output(
                ostream,
                false,
                false,
                false,
                false,
                false,
                EncodingTypes::None,
                OutputBomMode::No,
                converter_,
                std::nullopt,
                path);
        },
        std::runtime_error);
}

