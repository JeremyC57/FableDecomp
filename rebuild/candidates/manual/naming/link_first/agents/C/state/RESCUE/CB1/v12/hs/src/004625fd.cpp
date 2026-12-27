// CMeleeCombatKnockdownEffects::operator=(const CMeleeCombatKnockdownEffects&) -- the memberwise assignment, in the order of the members
// Leaf: ??4CMeleeCombatKnockdownEffects@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004625FD, 87 bytes, thiscall, `ret 4`, returns this.
// Name: Ego_r.pdb and FableWin.pdb. Its only reference is the jump of Copy 0x004625F8.
// Callee: CParentDefClassBase::operator= 0x00431ED0.
// The class records of Ego_r.pdb and FableWin.pdb mark the assignment compiler-generated: it is not declared, and VC7.1 makes the whole body.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefString.h"
#include "engine/CParentDefClassBase.h"
#pragma optimize("s", on)   // this module is compiled for size
#include "engine/CMeleeCombatKnockdownEffects.h"

namespace {
void AssignOne(CMeleeCombatKnockdownEffects& to, const CMeleeCombatKnockdownEffects& from) { to = from; }
}
