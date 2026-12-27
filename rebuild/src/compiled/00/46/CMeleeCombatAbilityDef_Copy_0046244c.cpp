// CMeleeCombatAbilityDef::Copy(const CDefClassBase*) -- assign the other definition: a jump to the assignment 0x00462451
// Leaf: ?Copy@CMeleeCombatAbilityDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046244C, 5 bytes.
// Name: Ego_r.pdb and FableWin.pdb. Slot 19 of the class table 0x01234D5C.
// The assignment is only declared here, so the body is the one jump that Fable.exe has.
#define FABLE_RETAIL_CDRAWABILITYBUTTONS_WEAPONABILITIES_PASS27   // the complete class
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMELEECOMBATABILITYDEF_ASSIGN_DECL
#include "engine/CDefString.h"
#pragma optimize("s", on)   // this module is compiled for size
#include "engine/CMeleeCombatAbilityDef.h"

void CMeleeCombatAbilityDef::Copy(const CDefClassBase* other)
{
    *this = static_cast<const CMeleeCombatAbilityDef&>(*other);
}
