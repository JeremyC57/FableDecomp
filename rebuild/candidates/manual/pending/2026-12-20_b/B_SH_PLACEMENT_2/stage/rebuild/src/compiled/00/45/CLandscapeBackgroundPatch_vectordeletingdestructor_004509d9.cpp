// std::pair<const long, CCharString>::`scalar deleting destructor'(unsigned int flags) -- destroy the string, then operator delete when bit 0 is set
// Leaf: ??_G?$pair@$$CBJVCCharString@@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004509D9, 31 bytes, thiscall, `ret 4`; size TU
// Identity: called with 0 by _M_erase 0x00451B4B of the map<long, CCharString> tree. Form of the landed 0x004DBE39.
// Fidelity: scaffolding, not retail: the helper below only makes this object emit the compiler-generated COMDAT. Never called.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_map.h"
namespace {
typedef std::pair<const long, CCharString> CLongStringPair;
void EmitLongStringPairDeletingDestructor(CLongStringPair* member)
{
    member->~CLongStringPair();
}
}
