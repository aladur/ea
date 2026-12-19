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

#include "EncodedScanner.h"
#include "Codepoint.h"
#include "TypeDefinitions.h"
#include <gtest/gtest.h>
#include <memory>
#include <string>
#include <vector>
#include <sstream>
#include <unordered_set>

struct TestData
{
    Codepoint codepoint;
    EncodingType type;
    std::string asString;
};

using TestDatas = std::vector<TestData>;

class TestEncodedScanner : public ::testing::Test
{
protected:
    void SetUp() override
    {
    }

    void Scan(const std::string &input, const TestDatas &testDatas,
            const std::unordered_set<Codepoint> &excluded = {})
    {
        std::stringstream istream;
        Codepoint codepoint;
        EncodingType type;
        std::string asString;
        std::size_t idx = 0U;

        istream.str(input);
        EncodedScanner es = EncodedScanner(istream, excluded);

        while (es.GetNext(codepoint, type, asString))
        {
            EXPECT_EQ(codepoint, testDatas[idx].codepoint) << "idx=" << idx;
            EXPECT_EQ(type, testDatas[idx].type) << "idx=" << idx;
            EXPECT_EQ(asString, testDatas[idx].asString) << "idx=" << idx;
            ++idx;
        }
    }

};

TEST_F(TestEncodedScanner, GetNext_OneCharFallbackAscii)
{
    const TestDatas testData{{
        {Codepoint(0x0041), EncodingType::Fallback, "\x41"},
    }};

    Scan("\x41", testData);
}

TEST_F(TestEncodedScanner, GetNext_OneCharFallback)
{
    const TestDatas testData{{
        {Codepoint(0x00C0), EncodingType::Fallback, "\xC0"},
    }};

    Scan("\xC0", testData);
}

TEST_F(TestEncodedScanner, GetNext_TwoCharFallback)
{
    const TestDatas testData{{
        {Codepoint(0x00C0), EncodingType::Fallback, "\xC0"},
        {Codepoint(0x00C1), EncodingType::Fallback, "\xC1"},
    }};

    Scan("\xC0\xC1", testData);
}

TEST_F(TestEncodedScanner, GetNext_ThreeCharFallback)
{
    const TestDatas testData{{
        {Codepoint(0x00E0), EncodingType::Fallback, "\xE0"},
        {Codepoint(0x0090), EncodingType::Fallback, "\x90"},
        {Codepoint(0x00C0), EncodingType::Fallback, "\xC0"},
    }};

    Scan("\xE0\x90\xC0", testData);
}

TEST_F(TestEncodedScanner, GetNext_FourCharFallback)
{
    const TestDatas testData{{
        {Codepoint(0x00F0), EncodingType::Fallback, "\xF0"},
        {Codepoint(0x0080), EncodingType::Fallback, "\x80"},
        {Codepoint(0x0090), EncodingType::Fallback, "\x90"},
        {Codepoint(0x00C0), EncodingType::Fallback, "\xC0"},
    }};

    Scan("\xF0\x80\x90\xC0", testData);
}

TEST_F(TestEncodedScanner, GetNext_OneCharTwoByteUtf8)
{
    const TestDatas testData{{
        {Codepoint(0x00C0), EncodingType::Unicode, "\u00C0"},
    }};

    Scan("\u00C0", testData);
}

TEST_F(TestEncodedScanner, GetNext_OneCharThreeByteUtf8)
{
    const TestDatas testData{{
        {Codepoint(0x2665), EncodingType::Unicode, "\u2665"},
    }};

    Scan("\u2665", testData);
}

TEST_F(TestEncodedScanner, GetNext_OneCharFourByteUtf8)
{
    const TestDatas testData{{
        {Codepoint(0x1D160), EncodingType::Unicode, "\U0001D160"},
    }};

    Scan("\U0001D160", testData);
}

TEST_F(TestEncodedScanner, GetNext_OneCharFallback_OneCharUtf8)
{
    const TestDatas testData{{
        {Codepoint(0x00C0), EncodingType::Fallback, "\xC0"},
        {Codepoint(0x00C0), EncodingType::Unicode, "\u00C0"},
    }};

    Scan("\xC0\u00C0", testData);
}

TEST_F(TestEncodedScanner, GetNext_TwoCharFallback_OneCharUtf8)
{
    const TestDatas testData{{
        {Codepoint(0x00C0), EncodingType::Fallback, "\xC0"},
        {Codepoint(0x00C1), EncodingType::Fallback, "\xC1"},
        {Codepoint(0x00C0), EncodingType::Unicode, "\u00C0"},
    }};

    Scan("\xC0\xC1\u00C0", testData);
}

TEST_F(TestEncodedScanner, GetNext_ThreeCharFallback_OneCharUtf8)
{
    const TestDatas testData{{
        {Codepoint(0x00E0), EncodingType::Fallback, "\xE0"},
        {Codepoint(0x0090), EncodingType::Fallback, "\x90"},
        {Codepoint(0x00C0), EncodingType::Fallback, "\xC0"},
        {Codepoint(0x00C0), EncodingType::Unicode, "\u00C0"},
    }};

    Scan("\xE0\x90\xC0\u00C0", testData);
}


TEST_F(TestEncodedScanner, GetNext_FourCharFallback_OneCharUtf8)
{
    const TestDatas testData{{
        {Codepoint(0x00F0), EncodingType::Fallback, "\xF0"},
        {Codepoint(0x0080), EncodingType::Fallback, "\x80"},
        {Codepoint(0x0090), EncodingType::Fallback, "\x90"},
        {Codepoint(0x00C0), EncodingType::Fallback, "\xC0"},
        {Codepoint(0x00C0), EncodingType::Unicode, "\u00C0"},
    }};

    Scan("\xF0\x80\x90\xC0\u00C0", testData);
}

TEST_F(TestEncodedScanner, GetNext_OneCharFourByteUtf8_Max)
{
    const TestDatas testData{{
        {Codepoint(0x10FFFF), EncodingType::Unicode, "\U0010FFFF"},
    }};

    Scan("\U0010FFFF", testData);
}

TEST_F(TestEncodedScanner, GetNext_Mixed)
{
    const TestDatas testData{{
        {Codepoint(0x0041), EncodingType::Fallback, "\x41"},
        {Codepoint(0x00C0), EncodingType::Unicode, "\u00C0"},
        {Codepoint(0x00B0), EncodingType::Fallback, "\xB0"},
        {Codepoint(0x2665), EncodingType::Unicode, "\u2665"},
        {Codepoint(0x00B0), EncodingType::Fallback, "\xB0"},
        {Codepoint(0x1D160), EncodingType::Unicode, "\U0001D160"},
        {Codepoint(0x000D), EncodingType::Fallback, "\x0D"},
        {Codepoint(0x000A), EncodingType::Fallback, "\x0A"},
    }};

    Scan("\x41\u00C0\xB0\u2665\xB0\U0001D160\x0D\x0A", testData);
}

TEST_F(TestEncodedScanner, GetNext_OneCharTwoByteUtf8_Excluded)
{
    const TestDatas testData{{
        {Codepoint(0x00C3), EncodingType::Fallback, "\xC3"},
        {Codepoint(0x0080), EncodingType::Fallback, "\x80"},
    }};
    const std::unordered_set<Codepoint> &excluded = { 0x00C0 };

    Scan("\u00C0", testData, excluded);
}

TEST_F(TestEncodedScanner, GetNext_OneCharThreeByteUtf8_Excluded)
{
    const TestDatas testData{{
        {Codepoint(0x00E2), EncodingType::Fallback, "\xE2"},
        {Codepoint(0x0099), EncodingType::Fallback, "\x99"},
        {Codepoint(0x00A5), EncodingType::Fallback, "\xA5"},
    }};
    const std::unordered_set<Codepoint> &excluded = { 0x2665 };

    Scan("\u2665", testData, excluded);
}

TEST_F(TestEncodedScanner, GetNext_OneCharFourByteUtf8_Excluded)
{
    const TestDatas testData{{
        {Codepoint(0x00F0), EncodingType::Fallback, "\xF0"},
        {Codepoint(0x009D), EncodingType::Fallback, "\x9D"},
        {Codepoint(0x0085), EncodingType::Fallback, "\x85"},
        {Codepoint(0x00A0), EncodingType::Fallback, "\xA0"},
    }};
    const std::unordered_set<Codepoint> &excluded = { 0x1D160 };

    Scan("\U0001D160", testData, excluded);
}

