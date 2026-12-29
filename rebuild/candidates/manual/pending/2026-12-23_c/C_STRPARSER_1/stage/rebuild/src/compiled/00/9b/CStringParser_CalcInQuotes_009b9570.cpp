// CStringParser::CalcInQuotes(in_quotes, pstart, pend) const -- in_quotes turned over once for each quote between the two pointers
// Leaf: ?CalcInQuotes@CStringParser@@IBE_N_NPBD1@Z
// Retail: Fable.exe @ 0x009B9570; lib_string_parser.cpp lines 517 to 528 (FableWin.pdb).
// This file holds the text of 16 rows of lib_string_parser.cpp in the order of their source lines:
//   0x009BA1D0 lines 105 to 153 CStringParser::ReadNextItemAsQuotedString(str)
//   0x009BA390 lines 183 to 191 CStringParser::ReadLineAsString()
//   0x009BA5B0 lines 263 to 278 CStringParser::ReadAsUHUGE()
//   0x009B9A20 lines 330 to 347 CStringParser::SkipUntilString(str)
//   0x009B9AA0 lines 351 to 376 CStringParser::SkipUntilWholeString(str)
//   0x009B9BA0 lines 380 to 387 CStringParser::SkipPastString(str)
//   0x009B9C00 lines 391 to 398 CStringParser::SkipPastWholeString(str)
//   0x009B9C60 lines 402 to 422 CStringParser::SkipWhitespace()
//   0x009B9CE0 lines 426 to 441 CStringParser::SkipUntilWhitespace()
//   0x009B9D70 lines 445 to 466 CStringParser::SkipPastNewline()
//   0x009B9E00 lines 470 to 494 CStringParser::SkipPastNextItemIfIs(str)
//   0x009B9940 lines 498 to 502 CStringParser::SetStringPos(n)
//   0x009B9570 lines 517 to 528 CStringParser::CalcInQuotes(in_quotes, pstart, pend) const
//   0x009B9EE0 lines 534 to 569 CStringParser::ReadNextNumber(item)
//   0x009B9FC0 lines 573 to 594 CStringParser::ReadNextString(item)
//   0x009B99C0 lines 598 to 611 CStringParser::ReadNextSymbol(item)
// and five short functions of the same source file that Fable.exe has without a caller, so they are no rows: ReadStringBetween 0x009B95C0,
// CharSeperatesString 0x009B96A0, CParsedItem::InitAsSymbol 0x009B96E0, CParsedItem::InitAsString(const char*, unsigned long) 0x009B9830 and
// MoveStringPos 0x009B9980.
// They stand in one file because Fable.exe expands CalcInQuotes in some of them and calls it in others, and the finders above call the
// functions below them.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_APPEND_CHAR
#define FABLE_RETAIL_CCHARSTRING_GETCHAR
#define FABLE_RETAIL_CCHARSTRING_SETASSUBSTRING_DECL
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CPARSEDITEM_INITAS_DECL
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CSTRINGPARSER_SKIPUNTILWHITESPACE
#define FABLE_RETAIL_CSTRINGPARSER_READLINE
#define FABLE_RETAIL_CSTRINGPARSER_READASUHUGE
#define FABLE_RETAIL_CSTRINGPARSER_READQUOTED
#define FABLE_RETAIL_CSTRINGPARSER_CALCINQUOTES_DECL
#define FABLE_RETAIL_CSTRINGPARSER_OWN_FILE
#include <ctype.h>
#include <string.h>
#include "engine/CStringParser.h"

bool CStringParser::ReadNextItemAsQuotedString(CCharString& str)
{
    SkipWhitespace();
    bool skip_next_item = false;
    for (long c1 = CursorPos.StringPos + 1; String[c1]; ++c1) {
        if (skip_next_item)
            skip_next_item = false;
        else if (String[c1] == '\\')
            skip_next_item = true;
        else if (String[c1] == '"' || String[c1] == '\'') {
            CCharString temp;
            for (long c2 = CursorPos.StringPos + 1; c2 < c1; ++c2) {
                if (String[c2] == '\\') {
                    if (c2 + 1 < c1) {
                        if (String[c2 + 1] == '\\') {
                            temp += '\\';
                            ++c2;
                        }
                    }
                } else
                    temp += String[c2];
            }
            MoveStringPos(c1 - CursorPos.StringPos + 1);
            str = temp;
            return true;
        }
    }
    return false;
}

CCharString CStringParser::ReadLineAsString()
{
    const char* pstring_begin = String + GetStringPos();
    if (SkipPastNewline())
        return ReadStringBetween(pstring_begin, String + GetStringPos());
    return "";
}

unsigned __int64 CStringParser::ReadAsUHUGE()
{
    SkipWhitespace();
    const char* pstring_end = String + GetStringPos();
    unsigned __int64 val = 0;
    while (*pstring_end && isdigit((unsigned char)*pstring_end)) {
        val = val * 10;
        val += *pstring_end - '0';
        ++pstring_end;
    }
    MoveStringPos(pstring_end - (String + CursorPos.StringPos));
    return val;
}

bool CStringParser::SkipUntilString(const CCharString& str)
{
    if (!AtEnd()) {
        const char* pstring_end = String + GetStringPos();
        pstring_end = strstr(pstring_end, str);
        if (!pstring_end) {
            SetStringPos(strlen(String) + 1);
            return false;
        }
        MoveStringPos(pstring_end - (String + CursorPos.StringPos));
        return true;
    }
    return false;
}

bool CStringParser::SkipUntilWholeString(const CCharString& str)
{
    const char* pstring_end = String + GetStringPos();
    while (true) {
        pstring_end = strstr(pstring_end, str);
        if (!pstring_end)
            return false;
        long pos = pstring_end - String;
        if (pos == 0 || CharSeperatesString(String[pos - 1])) {
            pos += str.GetLength();
            if (CharSeperatesString(String[pos])) {
                MoveStringPos(pstring_end - (String + CursorPos.StringPos));
                return true;
            }
        }
        ++pstring_end;
    }
    return false;
}

bool CStringParser::SkipPastString(const CCharString& str)
{
    if (SkipUntilString(str)) {
        MoveStringPos(str.GetLength());
        return true;
    }
    return false;
}

bool CStringParser::SkipPastWholeString(const CCharString& str)
{
    if (SkipUntilWholeString(str)) {
        MoveStringPos(str.GetLength());
        return true;
    }
    return false;
}

long CStringParser::SkipWhitespace()
{
    if (!AtEnd()) {
        const char* pstring_end = String + GetStringPos();
        for (; isspace((unsigned char)*pstring_end) || *pstring_end == '\n'; ++pstring_end) {
            if (!*pstring_end)
                break;
        }
        long no_chars_skipped = pstring_end - (String + GetStringPos());
        MoveStringPos(pstring_end - (String + GetStringPos()));
        return no_chars_skipped;
    }
    return 0;
}

long CStringParser::SkipUntilWhitespace()
{
    const char* pstring_end = String + GetStringPos();
    for (; !isspace((unsigned char)*pstring_end); ++pstring_end) {
        if (!*pstring_end)
            break;
    }
    long no_chars_skipped = pstring_end - (String + GetStringPos());
    MoveStringPos(pstring_end - (String + GetStringPos()));
    return no_chars_skipped;
}

long CStringParser::SkipPastNewline()
{
    const char* pstring_start = String + GetStringPos();
    const char* pstring_end = String + GetStringPos();
    for (; *pstring_end; ++pstring_end) {
        if (*pstring_end == '\n' || *pstring_end == '\r') {
            while (*pstring_end == '\n' || *pstring_end == '\r')
                ++pstring_end;
            break;
        }
    }
    long no_chars_skipped = pstring_end - pstring_start;
    MoveStringPos(no_chars_skipped);
    return no_chars_skipped;
}

bool CStringParser::SkipPastNextItemIfIs(const CCharString& str)
{
    CCursorPos old_pos = CursorPos;
    SkipWhitespace();
    long c1;
    for (c1 = 0; c1 < str.GetLength(); ++c1) {
        if (str.GetChar(c1) != String[GetStringPos() + c1])
            break;
    }
    if (c1 == str.GetLength()) {
        MoveStringPos(c1);
        return true;
    }
    CursorPos = old_pos;
    return false;
}

void CStringParser::SetStringPos(unsigned long n)
{
    CursorPos.StringPos = n;
    CursorPos.InQuotes = CalcInQuotes(false, String, String + GetStringPos());
}

// 0x009B9980, 53 bytes, lib_string_parser.cpp line 506 (FableWin.pdb). Fable.exe has the function, but nothing calls it: its callers here have it expanded.
void CStringParser::MoveStringPos(unsigned long n)
{
    if (n > 0) {
        CursorPos.InQuotes = CalcInQuotes(CursorPos.InQuotes, String + CursorPos.StringPos, String + (CursorPos.StringPos + n));
        CursorPos.StringPos += n;
    }
}

bool CStringParser::CalcInQuotes(bool in_quotes, const char* pstart, const char* pend) const
{
    while (pstart != pend) {
        if (*pstart == '"' || *pstart == '\'')
            in_quotes = !in_quotes;
        ++pstart;
    }
    return in_quotes;
}

bool CStringParser::ReadNextNumber(CParsedItem& item)
{
    bool is_float = false;
    const char* pstring_end = String + GetStringPos();
    while (*pstring_end && (isdigit((unsigned char)*pstring_end) || (*pstring_end == '.' && !is_float) || (*pstring_end == '-' && pstring_end == String + GetStringPos()))) {
        if (*pstring_end == '.')
            is_float = true;
        ++pstring_end;
    }
    CCharString working_string = ReadStringBetween(String + GetStringPos(), pstring_end);
    if (!is_float)
        item.InitAsInteger(working_string, working_string.GetLength());
    else
        item.InitAsFloat(working_string, working_string.GetLength());
    long no_chars_skipped = pstring_end - (String + GetStringPos());
    MoveStringPos(no_chars_skipped);
    return true;
}

bool CStringParser::ReadNextString(CParsedItem& item)
{
    const char* pstring_end = String + GetStringPos();
    while (*pstring_end && (isdigit((unsigned char)*pstring_end) || isalpha((unsigned char)*pstring_end) || *pstring_end == '_'))
        ++pstring_end;
    CCharString working_string = ReadStringBetween(String + GetStringPos(), pstring_end);
    item.InitAsString(working_string, working_string.GetLength());
    long no_chars_skipped = pstring_end - (String + GetStringPos());
    MoveStringPos(no_chars_skipped);
    return true;
}

bool CStringParser::ReadNextSymbol(CParsedItem& item)
{
    if (String[GetStringPos()]) {
        item.InitAsSymbol(String + GetStringPos(), 1);
        MoveStringPos(1);
        return true;
    }
    return false;
}

// 0x009B95C0, 30 bytes, lib_string_parser.cpp line 632 (FableWin.pdb). Fable.exe has the function, but nothing calls it: its callers here have it expanded.
CCharString CStringParser::ReadStringBetween(const char* pstring_begin, const char* pstring_end)
{
    return CCharString(pstring_begin, pstring_end - pstring_begin);
}

// 0x009B96A0, 54 bytes, lib_string_parser.cpp line 771 (FableWin.pdb). Fable.exe has the function, but nothing calls it: its callers here have it expanded.
bool CStringParser::CharSeperatesString(char ch)
{
    if (isalpha((unsigned char)ch) || isdigit((unsigned char)ch) || ch == '_')
        return false;
    return true;
}

// 0x009B96E0, 31 bytes, lib_string_parser.cpp line 786 (FableWin.pdb). Fable.exe has the function, but nothing calls it: its callers here have it expanded.
void CParsedItem::InitAsSymbol(const char* string, unsigned long size)
{
    String.SetAsSubString(string, size);
    Type = PARSED_ITEM_SYMBOL;
}

// 0x009B9830, 31 bytes, lib_string_parser.cpp line 872 (FableWin.pdb). Fable.exe has the function, but nothing calls it: its callers here have it expanded.
void CParsedItem::InitAsString(const char* string, unsigned long size)
{
    String.SetAsSubString(string, size);
    Type = PARSED_ITEM_STRING;
}
