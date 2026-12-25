// CCombatAbilityStrafeDef::GetSizeofClass() -- the size of the class
// Leaf: ?GetSizeofClass@CCombatAbilityStrafeDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044C599.
// Name: slot 20 of the class table 0x01232674; FableWin.pdb 0x0194D6DB (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATABILITY_INTERFACE_CTORS
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYSTRAFINGDATA
#define FABLE_RETAIL_CCOMBATABILITYSTRAFEDEF
#define FABLE_RETAIL_CCOMBATABILITYSTRAFEDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYSTRAFEDEF_COPY_DECLS
#define FABLE_RETAIL_CCOMBATABILITYSTRAFEDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CCombatAbilityStrafeDef.h"
#pragma optimize("s", on)

unsigned long CCombatAbilityStrafeDef::GetSizeofClass()
{
    return sizeof(CCombatAbilityStrafeDef);
}
