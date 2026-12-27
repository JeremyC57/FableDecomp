// CMeleeCombatKnockdownEffects::GetSizeofClass() -- 0x5C
// Leaf: ?GetSizeofClass@CMeleeCombatKnockdownEffects@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00458C99, 4 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Slot 20 of the class table 0x01234DC4.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefString.h"
#include "engine/CParentDefClassBase.h"
#pragma optimize("s", on)   // this module is compiled for size
#include "engine/CMeleeCombatKnockdownEffects.h"

unsigned long CMeleeCombatKnockdownEffects::GetSizeofClass()
{
    return sizeof(CMeleeCombatKnockdownEffects);
}
