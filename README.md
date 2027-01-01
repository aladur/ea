<p align="center">
  <svg width="128" height="128" viewBox="0 0 128 128" xmlns="http://www.w3.org/2000/svg">
    <rect width="128" height="128" fill="white"/>
    <image href="https://raw.githubusercontent.com/aladur/ea/main/ea.ico" width="128" height="128"/>
  </svg>
</p>

![dashboard](docs/images/dashboard.png)

**Ever had a UTF-8 file with characters from Windows-1252 (or another widely used legacy encoding) mixed in?**

`ea` highlights those characters by category and can write a UTF-8 copy after you choose the right fallback encoding. It’s a cross-platform CLI, with a Windows installer.

----

[![Windows build](https://github.com/aladur/ea/actions/workflows/windows-build.yml/badge.svg?branch=main)](https://github.com/aladur/ea/actions/workflows/windows-build.yml)
[![Linux build](https://github.com/aladur/ea/actions/workflows/linux-build.yml/badge.svg?branch=main)](https://github.com/aladur/ea/actions/workflows/linux-build.yml)
[![macOS build](https://github.com/aladur/ea/actions/workflows/macos-build.yml/badge.svg?branch=main)](https://github.com/aladur/ea/actions/workflows/macos-build.yml)

 [![github release](https://img.shields.io/github/release/aladur/ea?style=plastic)](https://github.com/aladur/ea/releases)
![Commit activity](https://img.shields.io/github/commit-activity/y/aladur/ea?style=plastic)
[![Total commits](https://img.shields.io/github/commit-activity/t/aladur/ea?label=total%20commits)](https://github.com/aladur/ea/commits)
![Last commit](https://img.shields.io/github/last-commit/aladur/ea?style=plastic&color=blue)
[![License](https://img.shields.io/github/license/aladur/ea?style=plastic&color=blue)](https://github.com/aladur/ea/blob/master/LICENSE)
[![Top language](https://img.shields.io/github/languages/top/aladur/ea?style=plastic)](https://github.com/search?q=repo%3Aaladur%2Fea++language%3AC%2B%2B&type=code)
![Repository size](https://img.shields.io/github/repo-size/aladur/ea?style=plastic)
[![made with ICU4C](https://img.shields.io/badge/made_with-ICU4C-blue?style=plastic)](https://icu.unicode.org/)
![Made for fun](https://img.shields.io/badge/made_with-fun-blue?style=plastic)
![Repository created](https://img.shields.io/github/created-at/aladur/ea?color=blue&style=plastic)

## Installation

### Windows

* Download the newest [Windows Installer](https://github.com/aladur/ea/releases), run it and follow the installation instructions.
* Open a Command Prompt.
* Enter `ea <your-example-text-file>`
* Follow the [Usage Examples](https://github.com/aladur/ea/blob/main/README.md#usage-examples) for more details.

### Linux

* Check the [Linux build pre-requisites](https://github.com/aladur/ea/blob/main/BUILD.md#linux) based on your Linux distribution.
* Follow the [Build on UNIX like OS](https://github.com/aladur/ea/blob/main/BUILD.md#build-on-unix-like-os) instructions to build and install `ea`.
* Enter `ea <your-example-text-file>`
* Follow the [Usage Examples](https://github.com/aladur/ea/blob/main/README.md#usage-examples) for more details.

### MacOS

* Check the [MacOS build pre-requisites](https://github.com/aladur/ea/blob/main/BUILD.md#macos).
* Follow the [Build on UNIX like OS](https://github.com/aladur/ea/blob/main/BUILD.md#build-on-unix-like-os) instructions to build and install `ea`.
* Enter `ea <your-example-text-file>`
* Follow the [Usage Examples](https://github.com/aladur/ea/blob/main/README.md#usage-examples) for more details.

### BSD

* Check the [BSD build pre-requisites](https://github.com/aladur/ea/blob/main/BUILD.md#bsd) based on your BSD flavour.
* Follow the [Build on UNIX like OS](https://github.com/aladur/ea/blob/main/BUILD.md#build-on-unix-like-os) instructions to build and install `ea`.
* Enter `ea <your-example-text-file>`
* Follow the [Usage Examples](https://github.com/aladur/ea/blob/main/README.md#usage-examples) for more details.

## Overview

`ea` analyzes files or standard input and classifies characters according to their encoding:

- **CONTROL**: control characters, except newline characters
- **ASCII**: ASCII characters
- **UNICODE**: Unicode characters
- **FALLBACK**: characters decoded with the optional fallback encoding
- **INDETERMINATE**: characters whose encoding cannot be determined

The available command-line options allow you to:

- Print file content using a separate color for each character category.
- Print character counts for categories or for individual characters.
- Include file names and line numbers in the output.
- Filter output to lines containing specific categories.
- Write the analyzed content as a UTF-8 encoded file.

## Encoding Support

`ea` primarily analyzes [UTF-8](https://en.wikipedia.org/wiki/UTF-8) files or input streams. It can also analyze files that contain a mixture of UTF-8 and a second, single-byte fallback encoding, such as [Windows-1252](https://en.wikipedia.org/wiki/Windows-1252) or [ISO-8859-1](https://en.wikipedia.org/wiki/ISO/IEC_8859-1).

By default, a valid UTF-8 code point takes priority over the fallback encoding.

`ea` supports encodings available through [ICU](https://icu.unicode.org/). It cannot repair or reliably infer the original intent of incorrectly encoded text ([Mojibake](https://en.wikipedia.org/wiki/Mojibake)).

## Usage Examples

In the screenshots below, the command input is shown in bright magenta. `ea` output retains its original terminal colors without theme modifications.

### Print a File With Colors

Use `--encoding` or `-e` to specify a fallback encoding:

- **CONTROL**: cyan, displayed as escaped hexadecimal values
- **ASCII**: black or white
- **UNICODE**: green; characters without a glyph are displayed as escaped Unicode values
- **FALLBACK**: yellow
- **INDETERMINATE**: red, displayed as escaped hexadecimal values

[ASCII](https://en.wikipedia.org/wiki/ASCII) and [C0/C1 control characters](https://en.wikipedia.org/wiki/C0_and_C1_control_codes), together with `DEL` (`0x7F`), are subsets of Unicode. `ea` treats them as separate categories for analysis.

![Screenshot](docs/images/all_fb.png)

### Print a File With Additional Options

Use:

- `--with-filename` or `-H` to print the file name
- `--linenumber` or `-n` to print line numbers
- `--categories-per-line` or `-C` to print the categories found on each line
- `--filter` or `-f` to print only lines matching selected categories

For example, `-f f,i` prints only lines containing fallback (`f`) or indeterminate (`i`) characters.

![Screenshot](docs/images/all_fb_opt.png)

### Process Multiple Files

Multiple input files can be processed at once. For example, `-f f` prints only lines containing fallback-encoded characters.

![Screenshot](docs/images/multi_fb_opt.png)

### Print an EBCDIC-Encoded File

Any encoding supported by ICU can be used. [EBCDIC](https://en.wikipedia.org/wiki/EBCDIC), unlike many other encodings, is not ASCII-compatible: even characters such as newline and space have different byte values.

By default, a valid UTF-8 code point takes priority over the fallback encoding. To change this behavior, use `--exclude-unicode <list>` to specify Unicode code points that must not be interpreted as UTF-8.

Use `--exclude-unicode list` to list the Unicode code points currently identified as UTF-8 characters.

![Screenshot](docs/images/ebcdic_fb.png)

### Print a File Summary

Use `--count` or `-c` to print the total number of characters in each category. Use `--total` or `-t` to print the overall character count.

Control characters are counted separately, but newline characters are excluded.

![Screenshot](docs/images/all_cnt.png)

### Print Character Statistics

Use `--statistics` or `-s` to count each character, and set `--statistics_mode full` to include additional Unicode properties.

Full statistics include:

- Unicode block
- Character name
- Unicode code point
- UTF-8 hexadecimal representation

![Screenshot](docs/images/all_stat.png)

### Print the File BOM

Use `--bom` or `-b` to identify the byte order mark (BOM) of the file.

![Screenshot](docs/images/all_utf8_bom.png)

### Write a Reencoded UTF-8 File

If the fallback encoding has been detected correctly, use `--output-file` or `-o` to convert the file to UTF-8.

Use `--output-bom yes` or `-B yes` to add a BOM to the output file.

![Screenshot](docs/images/cp1252_out.png)

### Reencode an EBCDIC File

Reencoding supports any encoding available through ICU. For example, the following example converts a file from the `cp037` EBCDIC encoding to ASCII:

![Screenshot](docs/images/ebcdic_out.png)
