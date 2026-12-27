// CMeleeCombatKnockdownEffects::Alloc() -- the factory: a new definition of 0x5C bytes
// Leaf: ?Alloc@CMeleeCombatKnockdownEffects@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00462654, 36 bytes, static, plain `ret`.
// Name: Ego_r.pdb and FableWin.pdb.
// Callees: operator new 0x00BFEA1A and CParentDefClassBase() 0x00430370; the constructor of the class (0x00458C87) is expanded.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefString.h"
#include "engine/CParentDefClassBase.h"
#pragma optimize("s", on)   // this module is compiled for size
#include "engine/CMeleeCombatKnockdownEffects.h"

CDefClassBase* FABLE_FASTCALL CMeleeCombatKnockdownEffects::Alloc()
{
    return new CMeleeCombatKnockdownEffects;
}
