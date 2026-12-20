// Member subobject types whose destructors are the two external dtors.
// Leaf: ?_Dest_val_CSymbolInfo___@@YIXPAUPair@@@Z
// Plan phase 3 (2026-11-04): the Leaf was `CSymbolInfo>_>`, the tail of this row's old display name std::_Dest_val<..CSymbolMap::CSymbolInfo>_> (renamed 2026-10-24); it named no symbol, so recheck graded the largest function (a 30/48-byte ??_G) and reported DIFFER. It now names the 27-byte stand-in helper the bytes were landed on.
// Link-first B2 (group 3): the members' destructors were local stand-ins spelt ??1B@@QAE@XZ (0x0099B510) and ??1A@@QAE@XZ (0x0099EAE0),
// each also bound at a second target by 0x00B6D4B0, so no alias could resolve them. The retail targets are ~CWideString 0x0099B510
// and ~CCharString 0x0099EAE0 (the landed selves ??1CWideString@@QAE@XZ / ??1CCharString@@QAE@XZ); the members now use the shared
// fable_string.h classes (one string-data pointer each, out-of-line destructors by default), so the calls bind those selves.
#include "fable_string.h"

// Layout of the pair as observed:
//   +0x0 : CWideString                    -> destroyed last (tail jmp to 0x0099B510)
//   +0x4 : padding / other
//   +0x8 : CWideString                    -> destroyed 2nd (0x0099B510)
//   +0xc : CCharString                    -> destroyed 1st (0x0099EAE0)
struct Pair {
    CWideString m0;  // +0
    int pad;         // +4
    CWideString m8;  // +8
    CCharString mc;  // +0xc
};

// _Dest_val: retail inlines the three subobject destructor calls in reverse
// declaration order (mc, m8, m0) with the last one tail-jumped.
void __fastcall _Dest_val_CSymbolInfo___(Pair* self)
{
    self->mc.~CCharString();
    self->m8.~CWideString();
    self->m0.~CWideString();
}
