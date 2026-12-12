<p align="center">
 <svg width="128" height="128" viewBox="0 0 128 128" xmlns="http://www.w3.org/2000/svg">
  <rect width="i128" height="128" fill="white"/>
  <image href="https://raw.githubusercontent.com/aladur/ea/main/ea.ico" width="128" height="128"/>
 </svg>
</p>

# ea - Character Encoding Analyzer

[![Windows build](https://github.com/aladur/ea/actions/workflows/windows-build.yml/badge.svg?branch=main)](https://github.com/aladur/ea/actions/workflows/windows-build.yml)
[![Linux build](https://github.com/aladur/ea/actions/workflows/linux-build.yml/badge.svg?branch=main)](https://github.com/aladur/ea/actions/workflows/linux-build.yml)
[![MacOS build](https://github.com/aladur/ea/actions/workflows/macos-build.yml/badge.svg?branch=main)](https://github.com/aladur/ea/actions/workflows/macos-build.yml)

![github commit activity](https://img.shields.io/github/commit-activity/y/aladur/ea?style=plastic)
[![Total commits](https://img.shields.io/github/commit-activity/t/aladur/ea?label=total%20commits)](https://github.com/aladur/ea/commits)
![github last commit](https://img.shields.io/github/last-commit/aladur/ea?style=plastic&color=blue)
[![license](https://img.shields.io/github/license/aladur/ea?style=plastic&color=blue)](https://github.com/aladur/ea/blob/master/LICENSE)
[![github top language](https://img.shields.io/github/languages/top/aladur/ea?style=plastic)](https://github.com/search?q=repo%3Aaladur%2Fea++language%3AC%2B%2B&type=code)
![github repo size](https://img.shields.io/github/repo-size/aladur/ea?style=plastic)
![made for fun](https://img.shields.io/badge/made_with-fun-blue?style=plastic)
![github created](https://img.shields.io/github/created-at/aladur/ea?color=blue&style=plastic)

## Overview

Analyze files or standard input for character encoding categories:

- CONTROL characters (excluding newline).
- ASCII encoded characters.
- UNICODE encoded characters.
- (optionally) Characters encoded as FALLBACK encoding.
- Characters with INDETERMINATE encoding.

Command line options

- Print file content in different colors per category.
- Alternatively print character counts per category, or per character within each category.
- Optionally print filename and/or line number with output lines.
- Optionally set a category filter to control which lines are printed.
- Optionally write an UTF-8 converted file.

For now `ea` is focused on [UTF-8](https://en.wikipedia.org/wiki/UTF-8) encoded files (or streams) optionally mixed with any second single-byte encoding, the so called fallback encoding, like [Windows-1252](https://en.wikipedia.org/wiki/Windows-1252]) or [ISO-8859-1](https://en.wikipedia.org/wiki/ISO/IEC_8859-1). By default a well encoded UTF-8 codepoint has priority over the fallback encoded one.

`ea` is not capable to resolve [Mojibake](https://en.wikipedia.org/wiki/Mojibake).

## Usage Examples

In the following screenshots the command input is printed in bright magenta. `ea` output are the original colors without theme modifications.

### Print File With Colors

Each category has a different color, `--encoding|-e` sets the fallback encoding.

* CONTROL characters in cyan as escaped hex value
* ASCII characters in black/white
* UNICODE characters in green, characters without a glyph as escaped unicode value
* FALLBACK encoding characters in yellow
* INDETERMINATE characters in red as escaped hex value

[ASCII](https://en.wikipedia.org/wiki/ASCII) and CONTROL (more precise [C0 and C1 control characters](https://en.wikipedia.org/wiki/C0_and_C1_control_codes]) plus `DEL`, `7F`) are a subset of UNICODE, for multiple reasons `ea` treats them as separate categories.

![Screenshot](docs/images/all_fb.png)

### Print File With Options

Each line starting with filename `--with-filename|-H`, linenumber `--linenumber|-n` and used categories per line `--categories-per-line|-C`. `--filter|-f` defines a filter which categories per line to print. `-f f,i` only prints lines containing (f)allback or (i)ndeterminate characters.

![Screenshot](docs/images/all_fb_opt.png)

### Print Multiple File With Options

Multiple input files can be processed. `-f f` only prints lines containing (f)allback encoded characters.

![Screenshot](docs/images/multi_fb_opt.png)

### Print EBCDIC Encoded File

Any encoding supported by ICU is available. [EBCDIC](https://en.wikipedia.org/wiki/EBCDIC) in comparison to most other encodings is not ASCII compatible (even newline or space has a different code as in ASCII). In `ea` by default a well encoded UTF-8 codepoint has priority over a fallback encoded one. This can be changed by defining a list of unicode codepoints not to be treated as UTF-8 with `--exclude-unicode <list>`. To list all codepoints identified as UTF-8 characters `--exclude-unicode list` can be used.

![Screenshot](docs/images/ebcdic_fb.png)

### Print File Summary

Prints the total count of characters in each category `--count|-c` and the total character sum `--total|-t`. CONTROL does not contain newline characters.

![Screenshot](docs/images/all_cnt.png)

### Print Character Statistics

It prints the count of each character `--statistics|-s` together with full character properties `--statistics_mode full`. It prints the Unicode block and character name together with the Unicode codepoint and UTF-8 hex representation.

![Screenshot](docs/images/all_stat.png)

### Print File BOM

It prints the file [BOM](https://en.wikipedia.org/wiki/Byte_order_mark) type `--bom|-b`.

![Screenshot](docs/images/all_utf8_bom.png)

### Output Reencoded File

If the fallback encoding has been correctly detected the file can be converted into a UTF-8 encoded file `--output-file|-o`. With `(--output-bom|-B) yes` the output file has a BOM.

![Screenshot](docs/images/cp1252_out.png)

### Output Reencoded EBCDIC File

Reencoding works with any supported encoding, for example EBCDIC. The following example is a conversion from an `cp037` EBCDIC encoding into pure ASCII.

![Screenshot](docs/images/ebcdic_out.png)
