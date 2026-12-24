// public: virtual void __thiscall CMeleeCombatAbilityDef::Copy(CDefClassBase const *)
// Leaf: ?Copy@CMeleeCombatAbilityDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046244C.
// Name: as in the PDB name sets; the class is the one of the shared header.
#define FABLE_RETAIL_CDRAWABILITYBUTTONS_WEAPONABILITIES_PASS27
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CMeleeCombatAbilityDef.h"

void CMeleeCombatAbilityDef::Copy(const CDefClassBase* other)
{
    *this = *(const CMeleeCombatAbilityDef*)other;
}
