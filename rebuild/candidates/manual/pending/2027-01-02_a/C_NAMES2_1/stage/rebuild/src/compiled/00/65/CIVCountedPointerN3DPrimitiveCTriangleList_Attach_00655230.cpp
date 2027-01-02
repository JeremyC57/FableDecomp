// CDefPointer<const CMeleeCombatAbilityDef>::Reset(const CMeleeCombatAbilityDef*) -- release the held definition (count down, self-delete at zero) and take the new one without a reference
// Leaf: ?Reset@?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@QAEXPBVCMeleeCombatAbilityDef@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00655230, 32 bytes, thiscall, `ret 4`; no caller and no stored address in Fable.exe.
// Name: FableWin.pdb (one PDB name set). It is the only Reset of a pointer class in player_gui_draw_modules.obj, and in FableWin.exe it calls Release and stores the pointer, without a count.
//   It was named CIVCountedPointer<N3DPrimitive::CTriangleList>::Attach before, a type that this object does not use.
// Form: as the landed 0x006ADE10, the member of engine/CDefPointer.h by explicit instantiation; the object is optimised for size (`and dword ptr [esi],0`).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CDRAWABILITYBUTTONS_WEAPONABILITIES_PASS27
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CDefPointer.h"
#include "engine/CMeleeCombatAbilityDef.h"
template void CDefPointer<const CMeleeCombatAbilityDef>::Reset(const CMeleeCombatAbilityDef*);
