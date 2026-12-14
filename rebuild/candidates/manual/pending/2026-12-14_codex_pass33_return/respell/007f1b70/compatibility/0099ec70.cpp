// Flags: /O2 /Oy /W3
// CCharString::GetSubString(start, end) const -- the characters [start, end) of this string as a new string.
// Leaf: ?GetSubString@CCharString@@QBE?AV1@KK@Z
// Naming (agent DEF73, 2026-12-09, F-DEF72-1): the self was the stand-in ?GetSubString@CCharString@@QAEPAV1@PAV1@KK@Z (the hidden result
//   pointer spelt as a parameter). Ego_r.pdb + FableWin.pdb: ?GetSubString@CCharString@@QBE?AV1@KK@Z, the spelling the landed callers
//   already bind (fable_string.h FABLE_RETAIL_CCHARSTRING_SUBSTRING declares it at 0x0099EC70).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0099EC70, length 148 bytes (hidden result pointer, `ret 0Ch`).
// Callees: CCharString::AllocStringData @ 0x0099EA60, CCharString::UnassignString @ 0x0099E9B0 (twice: the result slot's dead test and
//          the local's destructor); data: CCharString::NoStrings @ 0x013BD800, CCharString::NullChar @ 0x0129AAF4.
// Shape: `CCharString result; result.SetString(GetAsCharArray() + start, end - start); return result;` -- the default constructor,
// SetString(const char*, long), the copy constructor into the hidden result (VC7.1 has no NRVO) and the destructor are the header's
// inline bodies. The instance counter is bumped before this string's text is read, so the local is default-constructed first (a
// (text, length) constructor call reads the text first). Retail keeps the new block in edi across the UnassignString call on the
// result slot: VC7.1 does that only when the bodies of AllocStringData and UnassignString are in the translation unit (the header's
// FABLE_RETAIL_CCHARSTRING_FORMAT_PASS29 set, as the landed GetAsUpperCase 0x0099EE20), so it knows neither writes the local.
#define FABLE_RETAIL_STLP_FILL_CHAR
#define FABLE_RETAIL_CCHARSTRING_APPEND_TEXT
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCHARSTRING_FORMAT_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_NULLSTRING
#define FABLE_RETAIL_CCHARSTRING_SUBSTRING
#define FABLE_RETAIL_CCHARSTRING_SPRINTF
#define FABLE_RETAIL_CCHARSTRING_APPEND_CHAR
#define FABLE_RETAIL_CCHARSTRINGDATA_FRIEND
#define FABLE_RETAIL_SHOVE_STRING_CLEANUP_PASS23
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#include "fable_string.h"

CCharString CCharString::GetSubString(unsigned long start, unsigned long end) const
{
    CCharString result;
    result.SetString(GetAsCharArray() + start, end - start);
    return result;
}
