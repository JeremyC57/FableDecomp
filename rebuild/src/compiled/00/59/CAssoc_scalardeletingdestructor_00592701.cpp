// std::pair<CCharString, CCharString>::`scalar deleting destructor'(unsigned int)
// Leaf: ??_G?$pair@VCCharString@@V1@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00592701, thiscall, `ret 4`; size-optimised unit; nothing in Fable.exe refers to it.
// Name: FableWin.pdb and Ego_d.pdb. Callee: ~pair 0x00591F62.
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "fable_string.h"
#pragma optimize("s", on)
typedef std::pair<CCharString, CCharString> TStringPair;
namespace {
// Fidelity: scaffolding, not retail: makes the compiler emit the deleting destructor.
void DeletePair(TStringPair* object) { delete object; }
}
