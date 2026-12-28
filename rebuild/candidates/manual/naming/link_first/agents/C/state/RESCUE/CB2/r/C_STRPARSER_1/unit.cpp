#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_APPEND_CHAR
#define FABLE_RETAIL_CCHARSTRING_GETCHAR
#define FABLE_RETAIL_CCHARSTRING_SETASSUBSTRING_DECL
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CPARSEDITEM_INITAS_TEXT
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CSTRINGPARSER_SKIPUNTILWHITESPACE
#define FABLE_RETAIL_CSTRINGPARSER_READLINE
#define FABLE_RETAIL_CSTRINGPARSER_READASUHUGE
#define FABLE_RETAIL_CSTRINGPARSER_READQUOTED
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

// FableWin.pdb: an ordinary function of lib_string_parser.cpp (line 506); no address in Fable.exe, inline here so that no definition without a home comes in.
inline void CStringParser::MoveStringPos(unsigned long n)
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
    if (!AtEnd()) {
        item.InitAsSymbol(String + GetStringPos(), 1);
        MoveStringPos(1);
        return true;
    }
    return false;
}

// FableWin.pdb: an ordinary function of lib_string_parser.cpp (line 632); no address in Fable.exe, inline here so that no definition without a home comes in.
inline CCharString CStringParser::ReadStringBetween(const char* pstring_begin, const char* pstring_end)
{
    return CCharString(pstring_begin, pstring_end - pstring_begin);
}

// FableWin.pdb: an ordinary function of lib_string_parser.cpp (line 771); no address in Fable.exe, inline here so that no definition without a home comes in.
inline bool CStringParser::CharSeperatesString(char ch)
{
    if (isalpha((unsigned char)ch) || isdigit((unsigned char)ch) || ch == '_')
        return false;
    return true;
}

// FableWin.pdb: an ordinary function of lib_string_parser.cpp (line 786); no address in Fable.exe, inline here so that no definition without a home comes in.
inline void CParsedItem::InitAsSymbol(const char* string, unsigned long size)
{
    String.SetAsSubString(string, size);
    Type = PARSED_ITEM_SYMBOL;
}

// FableWin.pdb: an ordinary function of lib_string_parser.cpp (line 872); no address in Fable.exe, inline here so that no definition without a home comes in.
inline void CParsedItem::InitAsString(const char* string, unsigned long size)
{
    String.SetAsSubString(string, size);
    Type = PARSED_ITEM_STRING;
}
