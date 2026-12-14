// CWideString::CWideString(const CCharString&) -- widen a narrow string (byte -> wchar_t, Latin-1)
// Retail: Fable.exe @ 0x0099B440, 135 bytes (+int3). PDB ??0CWideString@@QAE@ABVCCharString@@@Z (explicit)
// Callees: operator new 0x00BFEA1A, STLport basic_string<wchar_t>(size_type n, wchar_t c, const allocator&)
// 0x0099CA70 (label "WideString_Allocate"). Global: CWideString instance counter 0x013BCA20 (as in the landed
// 0x0099B6B0 constructor), the CCharString empty text "" 0x0129AAF4.
// Retail CWideStringData (16 bytes): +0x00 basic_string<wchar_t> {_M_start, _M_finish, _M_end_of_storage},
// +0x0C NoRefs. CCharStringData: +0x00 char* text, +0x04 long length.
// Shape: the counter is bumped first; the data is new'd as a string of `length` spaces with NoRefs = 1 (inline
// CWideStringData constructor; the default allocator temporary lives in the dead parameter slot); then every
// byte is stored through the re-read PStringData->_M_start, the source text re-fetched through the null-safe
// inline accessor each step; the conversion is `c & 0xFF` on a plain (signed) char (movsx + and).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0099b440 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0CWideString@@IAE@ABVCCharString@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_CWIDESTRING_MAKEOWNCOPYOFDATA
#define FABLE_RETAIL_WIDE_LENGTH_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCHAR
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_DESCRIPTION
#include "fable_string.h"

CWideString::CWideString(const CCharString& text)
{
    ++NoStrings;
    long length = text.GetLength();
    PStringData = AllocStringData(length);
    for (long i = 0; i < length; ++i)
        PStringData->SetChar(i, (wchar_t)(text.GetChar(i) & 255));
}
