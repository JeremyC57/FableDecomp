// CStringParser::ReadLineAsString() -- returns the text from the cursor through the end of the line and its newline characters (the cursor moves past them), or an empty string when the cursor is at the end of the text
// Leaf: ReadLineAsString
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009BA390, 71 bytes (+9 int3 padding). Callees:
// CStringParser::SkipPastNewline @ 0x009B9D70 (long), CCharString::CCharString(const char*, long) @ 0x0099EBF0.
// Layout: engine/CStringParser.h under FABLE_RETAIL_CSTRINGPARSER (retail 0x28 bytes).
// Shape: the result is returned through the hidden pointer; the start is String + StringPos taken before the skip; `this`
// stays in ecx across SkipPastNewline because the callee's body is in the same TU (callee register-usage knowledge).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CSTRINGPARSER_MOVESTRINGPOS
#define FABLE_RETAIL_CSTRINGPARSER_MOVESTRINGPOS_EGOD
#define FABLE_RETAIL_CSTRINGPARSER_READLINE
#include "engine/CStringParser.h"

// 0x009B9D70, the text of its home row: with it above the caller VC7.1 knows the call leaves ecx alone, as retail's codegen does
// (an `inline` definition is compiled after the caller and does not give that: 76 v 71 bytes; the row held a strong body before too).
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
CCharString CStringParser::ReadLineAsString()
{
    const char* start = String + CursorPos.StringPos;
    if (SkipPastNewline())
        return CCharString(start, String + CursorPos.StringPos - start);
    return CCharString("", -1);
}
