// operator+(const char* left, const CCharString& right) -- concatenate a C string and a CCharString into a new CCharString
// Retail: Fable.exe (TLC, VC7.1) @ 0x0099F690, 160 bytes. FableWin.pdb ??H@YI?AVCCharString@@PBDABV0@@Z: a free
// `__fastcall` returning CCharString by value (hidden result pointer in ecx, left in edx, right on the stack, `ret 4`).
// Callees: operator new @ 0x00BFEA1A (0x11-byte CCharStringData), CBasicString<char>::CBasicString(const char*) @
// 0x009A0590, CCharString::operator+=(const CCharString&) @ 0x0099F0A0, CCharString::UnassignString() @ 0x0099E9B0
// (inside the inlined copy and the local's destructor).
// Globals: CCharString::NoStrings @ 0x013BD800 (+1 per constructor, -1 per destructor).
// Shape: `CCharString result(left); result += right; return result;` -- the (const char*, long = -1) constructor is
// inlined with its AllocStringData (the landed 0x0099EA60 body; length -1 keeps only the `new CCharStringData(text)`
// arm: operator new, null test, CBasicString(text), NoRefs = 1); no NRVO, so the return copies through the inline
// copy constructor (zero, count++, self test, out-of-line UnassignString, share + NoRefs++ at +0xD) and the local's
// inline destructor calls UnassignString and decrements the count.
// Layout (landed CCharString model): CCharStringData = packed CBasicString<char> (13 bytes) + NoRefs +0xD.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NF479 (Codex pass 29 name fixes): the live-string count at 0x013BD800 is the protected static ?NoStrings@CCharString@@1JA (raw
//   Ego_r / FableWin / Ego_d PDB publics; was the free ?g_CCharStringInstanceCount@@3JA).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00677970/respell/0099f690 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ??H@YI?AVCCharString@@PBDABV0@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRINGDATA_FRIEND
#define FABLE_RETAIL_SHOP_STRING_DATA_CTORS26
#include "fable_string.h"

inline CCharStringData* CCharString::AllocStringData(const char* text,long length)
{
    if (length == -1) return new CCharStringData(text);
    return new CCharStringData(text,length);
}
inline CCharString::CCharString(const CCharString& other) : PStringData(0)
{
    ++NoStrings;
    if (&other != this) {
        if (PStringData) UnassignString();
        CCharStringData* data = other.PStringData;
        if (data) { PStringData = data; ++data->NoRefs; }
    }
}
inline CCharString::~CCharString() { UnassignString(); --NoStrings; }

inline CCharString::CCharString(const char* text,long length) : PStringData(0)
{
    ++NoStrings;
    if (PStringData) UnassignString();
    if (text && *text) PStringData=AllocStringData(text,length);
}

CCharString __fastcall operator+(const char* left,const CCharString& right)
{
    CCharString result(left);
    result += right;
    return result;
}
