// CMeleeCombatKnockdownEffects::CMeleeCombatKnockdownEffects() -- the base, then the class table
// Leaf: ??0CMeleeCombatKnockdownEffects@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00458C87, 18 bytes, thiscall, plain `ret`, returns this.
// Name: FableWin.pdb and Ego_d.pdb. The class table 0x01234DC4 (RTTI .?AVCMeleeCombatKnockdownEffects@@) that it stores proves the class.
// Callee: CParentDefClassBase() 0x00430370.
// The class records of Ego_r.pdb and FableWin.pdb mark the default constructor compiler-generated: it is not declared, and VC7.1 makes the whole body.
// Model: the shared engine/CMeleeCombatKnockdownEffects.h; the class table has the 25 slots of Fable.exe.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefString.h"
#include "engine/CParentDefClassBase.h"
#pragma optimize("s", on)   // this module is compiled for size
#include "engine/CMeleeCombatKnockdownEffects.h"

namespace {
void ConstructOne(CMeleeCombatKnockdownEffects* effects) { effects->CMeleeCombatKnockdownEffects::CMeleeCombatKnockdownEffects(); }
}
