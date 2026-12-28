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

inline void CParsedItem::InitAsSymbol(const char* text, unsigned long length)
{
    String.SetAsSubString(text, length);
    Type = PARSED_ITEM_SYMBOL;
}

inline void CParsedItem::InitAsString(const char* text, unsigned long length)
{
    String.SetAsSubString(text, length);
    Type = PARSED_ITEM_STRING;
}

bool CStringParser::ReadNextItemAsQuotedString(CCharString& text)
{
    SkipWhitespace();
    long end = CursorPos.StringPos;
    bool escaped = false;
    for (++end; String[end]; ++end) {
        if (escaped)
            escaped = false;
        else if (String[end] == '\\')
            escaped = true;
        else if (String[end] == '"' || String[end] == '\'') {
            CCharString quoted;
            for (long i = CursorPos.StringPos + 1; i < end; ++i) {
                if (String[i] == '\\') {
                    if (i + 1 < end && String[i + 1] == '\\') {
                        quoted += '\\';
                        ++i;
                    }
                } else
                    quoted += String[i];
            }
            MoveStringPos(end - CursorPos.StringPos + 1);
            text = quoted;
            return true;
        }
    }
    return false;
}

CCharString CStringParser::ReadLineAsString()
{
    const char* start = String + CursorPos.StringPos;
    if (SkipPastNewline())
        return CCharString(start, String + CursorPos.StringPos - start);
    return CCharString("", -1);
}

unsigned __int64 CStringParser::ReadAsUHUGE()
{
    SkipWhitespace();
    const char* p = String + GetStringPos();
    unsigned __int64 value = 0;
    while (*p && isdigit((unsigned char)*p)) {
        value = value * 10 + (*p - '0');
        ++p;
    }
    MoveStringPos((p - String) - GetStringPos());
    return value;
}

bool CStringParser::SkipUntilString(const CCharString& text)
{
    const char* p = &String[CursorPos.StringPos];
    if (!AtEnd()) {
        const char* found = strstr(p, text);
        if (!found) {
            SetStringPos(strlen(String) + 1);
            return false;
        }
        MoveStringPos((found - String) - CursorPos.StringPos);
        return true;
    }
    return false;
}

bool CStringParser::SkipUntilWholeString(const CCharString& word)
{
    long offset = CursorPos.StringPos;
    const char* found = String + offset;
    found = strstr(found, word);
    while (found) {
        offset = found - String;
        unsigned char before;
        if (offset == 0 || !(isalpha(before = String[offset - 1]) || isdigit(before) || before == '_')) {
            unsigned char after = String[word.GetLength() + offset];
            if (!(isalpha(after) || isdigit(after) || after == '_')) {
                MoveStringPos(found - (String + CursorPos.StringPos));
                return true;
            }
        }
        found = strstr(found + 1, word);
    }
    return false;
}

bool CStringParser::SkipPastString(const CCharString& text)
{
    if (SkipUntilString(text)) {
        MoveStringPos(text.GetLength());
        return true;
    }
    return false;
}

bool CStringParser::SkipPastWholeString(const CCharString& word)
{
    if (SkipUntilWholeString(word)) {
        MoveStringPos(word.GetLength());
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
    const char* pstring_start = GetStringPos() + String;
    const char* pstring_end = GetStringPos() + String;
    if (false) {} else for (; *pstring_end; ++pstring_end) {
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
    } else {
        CursorPos = old_pos;
        return false;
    }
}

void CStringParser::SetStringPos(unsigned long pos)
{
    CursorPos.StringPos = pos;
    CursorPos.InQuotes = CalcInQuotes(false, String, String + pos);
}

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
    const char* p = String + CursorPos.StringPos;
    bool isFloat = false;
    while (*p) {
        if (!(isdigit((unsigned char)*p) || (*p == '.' && !isFloat) || (*p == '-' && p == String + CursorPos.StringPos)))
            break;
        if (*p == '.')
            isFloat = true;
        ++p;
    }
    const char* start = String + CursorPos.StringPos;
    CCharString text(start, p - start);
    if (!isFloat)
        item.InitAsInteger(text, text.GetLength());
    else
        item.InitAsFloat(text, text.GetLength());
    MoveStringPos(p - (String + CursorPos.StringPos));
    return true;
}

bool CStringParser::ReadNextString(CParsedItem& item)
{
    const char* p = String + CursorPos.StringPos;
    while (*p) {
        if (!(isdigit((unsigned char)*p) || isalpha((unsigned char)*p) || *p == '_'))
            break;
        ++p;
    }
    const char* start = String + CursorPos.StringPos;
    CCharString text(start, p - start);
    item.InitAsString(text, text.GetLength());
    MoveStringPos(p - (String + CursorPos.StringPos));
    return true;
}

bool CStringParser::ReadNextSymbol(CParsedItem& item)
{
    if (String[CursorPos.StringPos]) {
        const char* text = String + CursorPos.StringPos;
        item.InitAsSymbol(text, 1);
        MoveStringPos(1);
        return true;
    }
    return false;
}
