// CStringParser::CStringParser(const CStringParser&) -- the memberwise copy constructor: copies the text pointer, base line, both strings, the comment list, the error callback and the cursor position
// Leaf: ??0CStringParser@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0046381B, 86 bytes. Callees: CCharString::CCharString(const CCharString&)
//   @ 0x0099EC30 (twice), the comment list's copy constructor @ 0x00463871.
// Names (wfr3 C07): moved off the row-local CStringParser / CBase / CStringParserCommentList models onto engine/CStringParser.h
//   (FABLE_RETAIL_CSTRINGPARSER: retail 0x28 layout, the out-of-line copy constructor declared) and stlport/fable_containers.h
//   (list<CStringParserCommentBoundaries> copy constructor visible but kept out of line: FABLE_RETAIL_STLP_LIST_CTORS_PASS22), so the
//   call binds ??0?$list@VCStringParserCommentBoundaries@@V?$allocator@VCStringParserCommentBoundaries@@@std@@@std@@QAE@ABV01@@Z.
// Shape: CBaseClass's copy is inline and empty (its dead vtable store dropped), so the derived vtable is stored first; the
//   scalar words all go through eax and the 12-byte CCursorPos is a `movsd` block copy (size-optimised TU, odd address).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_STLP_LIST_CTORS_PASS22
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_NOINLINE
#include "engine/CStringParser.h"

CStringParser::CStringParser(const CStringParser& other)
    : CBaseClass(other),
      String(other.String),
      BaseLineOffset(other.BaseLineOffset),
      Filename(other.Filename),
      TempCharString(other.TempCharString),
      Comments(other.Comments),
      ErrorCallback(other.ErrorCallback),
      CursorPos(other.CursorPos)
{
}
