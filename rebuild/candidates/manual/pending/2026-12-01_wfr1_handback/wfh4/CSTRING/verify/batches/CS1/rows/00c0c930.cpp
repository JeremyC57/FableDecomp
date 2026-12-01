// CString::MakeLower() -- MFC strcore.cpp: unshare the buffer (CopyBeforeWrite) and lower-case the characters in place with _strlwr
// Leaf: ?MakeLower@CString@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0C930, 22 bytes: push esi ; mov esi,ecx ; call 0x00C0BE20 ; mov eax,[esi] ; push eax ;
// call [0x01440030] ; add esp,4 ; pop esi ; ret.
// The libpk MFC-derived CString (engine/CString.h: m_pchData at +0, CStringData {nRefs, nDataLength, nAllocLength} in front).
// Callees: CString::CopyBeforeWrite @ 0x00C0BE20 (unshares when nRefs > 1; ?CopyBeforeWrite@CString@@QAEXXZ as row 0x00C0C630
// binds it) and MSVCR71 _strlwr (IAT 0x01440030, named by Fable.exe's import directory). The sibling of the landed 0x00C0C910
// CString::MakeUpper (_strupr, IAT 0x0144002C) and of 0x00C0C950 CString::MakeReverse (_strrev). The catalog label
// (std::list<CMessageEvent const*>::~list, "DtorMsgEventList_B") misread the _strlwr import as free (T3 nf415).
// Name: MFC's public CString source (vendor-code naming rule); libpk has no PDB, so the name is descriptive.
#define FABLE_RETAIL_CSTRING_MAKEUPPER
#define FABLE_RETAIL_CSTRING_MAKELOWER
#include "engine/CString.h"

extern "C" __declspec(dllimport) char* __cdecl _strlwr(char* text);   // IAT 0x01440030

void CString::MakeLower()
{
    CopyBeforeWrite();
    _strlwr(m_pchData);
}
