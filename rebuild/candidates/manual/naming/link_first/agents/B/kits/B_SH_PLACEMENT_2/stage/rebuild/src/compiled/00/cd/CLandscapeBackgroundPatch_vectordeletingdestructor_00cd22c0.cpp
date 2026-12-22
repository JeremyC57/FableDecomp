// std::pair<const int, CCharString>::`scalar deleting destructor'(unsigned int flags) -- destroy the string, then operator delete when bit 0 is set
// Leaf: ??_G?$pair@$$CBHVCCharString@@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CD22C0, 31 bytes, thiscall, `ret 4`; size TU
// Identity: called with 0 by _M_erase 0x00CD29F0 of the map<int, CCharString> tree of RunCutsceneMacro 0x00CBFB7D. Form of the landed 0x004DBE39.
// Fidelity: scaffolding, not retail: the helper below only makes this object emit the compiler-generated COMDAT. Never called.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_map.h"
namespace {
typedef std::pair<const int, CCharString> CIntStringPair;
void EmitIntStringPairDeletingDestructor(CIntStringPair* member)
{
    member->~CIntStringPair();
}
}
