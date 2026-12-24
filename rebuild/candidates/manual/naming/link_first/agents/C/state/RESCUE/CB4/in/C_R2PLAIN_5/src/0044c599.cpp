// Leaf: ?GetSizeofClass@CCombatAbilityStrafeDef@@UAEKXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYSTRAFINGDATA
#define FABLE_RETAIL_CCOMBATABILITYSTRAFEDEF
#define FABLE_RETAIL_CCOMBATABILITYSTRAFEDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYSTRAFEDEF_COPY_DECLS
#define FABLE_RETAIL_CCOMBATABILITYSTRAFEDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CCombatAbilityStrafeDef.h"
#pragma optimize("s",on)

#include "engine/CCombatAbilityStrafeDef.h"  // retyped onto the PDB layout; byte parity re-verified
unsigned long CCombatAbilityStrafeDef::GetSizeofClass()
{
    (void)this;
    return 0x44;
}
