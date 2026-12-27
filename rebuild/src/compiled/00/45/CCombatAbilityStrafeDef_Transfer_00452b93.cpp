// CCombatAbilityStrafeDef::Transfer(CPersistContext& context) -- persist the strafing data: RotationSpeed, then the CCombatAbilityData part
// Leaf: ?Transfer@CCombatAbilityStrafeDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00452B93.
// Name: slot 18 of the class table; Ego_r.pdb and FableWin.pdb.
// Callees: CPersistContext::Transfer<T>, the last one for CCombatAbilityData @ 0x00452B4D.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYSTRAFINGDATA
#define FABLE_RETAIL_CCOMBATABILITYSTRAFEDEF
#define FABLE_RETAIL_CCOMBATABILITYSTRAFEDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYSTRAFEDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#pragma optimize("s", on)
#include "engine/CCombatAbilityStrafeDef.h"

class CPersistContext { public:
    template <class T> void Transfer(T& value);
};

void CCombatAbilityStrafeDef::Transfer(CPersistContext& context)
{
    context.Transfer(CombatAbility.RotationSpeed);
    context.Transfer<CCombatAbilityData>(CombatAbility);
}
