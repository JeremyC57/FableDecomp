// CMeleeCombatKnockdownEffects::Copy(const CDefClassBase*) -- assign the other definition: a jump to the assignment 0x004625FD
// Leaf: ?Copy@CMeleeCombatKnockdownEffects@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004625F8, 5 bytes.
// Name: Ego_r.pdb and FableWin.pdb. Slot 19 of the class table 0x01234DC4.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefString.h"
#include "engine/CParentDefClassBase.h"
#pragma optimize("s", on)   // this module is compiled for size
#include "engine/CMeleeCombatKnockdownEffects.h"

void CMeleeCombatKnockdownEffects::Copy(const CDefClassBase* other)
{
    *this = static_cast<const CMeleeCombatKnockdownEffects&>(*other);
}
