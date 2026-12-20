// CWideString::SetAsSubString(const wchar_t* text, long length) -- drop the current block and take `length` characters of text (all of it for -1); empty text leaves the string empty
// Retail: Fable.exe (TLC, VC7.1) @ 0x0099B770, 93 bytes. FableWin.pdb ?SetAsSubString@CWideString@@QAEXPB_WJ@Z:
// `__fastcall`, `ret 8`. Manifest label "CCharString_Replace" is propagated (GOTCHAS chunk 178 names it).
// Callees: free @ 0x00BFEA14 (the STLport wstring buffer), operator delete @ 0x00BFE9BC (the 16-byte block),
// CWideString::AllocStringData(const wchar_t*, long) @ 0x0099B3C0.
// Shape: UnassignString is expanded inline (the out-of-line copy is 0x0099B4D0): NoRefs-- through a LOCAL copy of the
// block pointer (the member form emits a memory dec), then the member is re-read for `delete PStringData` (its inline ~basic_string frees the buffer) and zeroed;
// then the landed CWideString(const wchar_t*) assignment tail (null/empty test, AllocStringData).
// Layout: CWideStringData = STLport basic_string<wchar_t> {_M_start, _M_finish, _M_end_of_storage} + NoRefs +0xC.
// Leaf: ?SetAsSubString@CWideString@@QAEXPBGJ@Z
// B2b (kit B_PROTACCESS_2): CWideString / CWideStringData are the shared fable_string.h models (FABLE_RETAIL_CWIDESTRING; the local-copy
//   UnassignString is the header's FABLE_RETAIL_CWIDESTRING_SPRINTFDYNAMIC spelling; SetAsSubString is declared by
//   FABLE_RETAIL_SUBTITLE_WRAP_BODY_PASS29). AllocStringData is the header's protected member (Ego_r / FableWin: IAE), so the call binds
//   ?AllocStringData@CWideString@@IAEPAVCWideStringData@@PBGJ@Z (0x0099B3C0).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_SPRINTFDYNAMIC
#define FABLE_RETAIL_SUBTITLE_WRAP_BODY_PASS29
#include "fable_string.h"

void CWideString::SetAsSubString(const wchar_t* text, long length)
{
    UnassignString();
    if (text != 0 && *text != 0)
        PStringData = AllocStringData(text, length);
}
