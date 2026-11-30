// CMeleeCombatAbilityDef::GetSizeofClass() -- the def's virtual class size: sizeof(CMeleeCombatAbilityDef) = 0x7C
// Leaf: ?GetSizeofClass@CMeleeCombatAbilityDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00458C46, `mov eax,0x7c; ret`. Identity: the GetSizeofClass slot of the CMeleeCombatAbilityDef vtable
//   0x01234D5C (engine/CMeleeCombatAbilityDef.h; Ego_r.pdb + FableWin.pdb ?GetSizeofClass@CMeleeCombatAbilityDef@@UAEKXZ), the spelling the
//   landed emitter 0x00458C4A's ??_7 puts at this slot.
// Name (NF531, 2026-11-30, NF530-3 I1): was ?CMeleeCombatAbilityDef_GetSizeofClass@@YIHXZ (a free function); now the header member under the
//   landed includer 0x00458C4A's opt-in set.
#define FABLE_RETAIL_CDRAWABILITYBUTTONS_WEAPONABILITIES_PASS27
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CMeleeCombatAbilityDef.h"
#pragma optimize("s", on)   // size-optimised TU, as the landed row had it
unsigned long CMeleeCombatAbilityDef::GetSizeofClass()
{
    return sizeof(CMeleeCombatAbilityDef);
}
