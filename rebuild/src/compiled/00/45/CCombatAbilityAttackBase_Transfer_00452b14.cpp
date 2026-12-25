// CCombatAbilityAttackBase::Transfer(CPersistContext& context) -- persist the combat ability data: Blockable, Knockdown, Damage, then the CCombatAbilityData part
// Leaf: ?Transfer@CCombatAbilityAttackBase@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00452B14, 57 bytes.
// Name: slot 18 of the class table 0x012324D4; Ego_r.pdb 0x00457AAE, FableWin.pdb 0x0194D0DF.
// Callees: CPersistContext::Transfer<T>, the last one for CCombatAbilityData @ 0x00452B4D.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATABILITY_INTERFACE_CTORS
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYMELEEATTACKDATA
#define FABLE_RETAIL_CCOMBATABILITYATTACKBASE
#define FABLE_RETAIL_CCOMBATABILITYATTACKBASE_TRANSFER
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#pragma optimize("s", on)
#include "engine/CCombatAbilityAttackBase.h"

class CPersistContext { public:
    template <class T> void Transfer(T& value);
};

void CCombatAbilityAttackBase::Transfer(CPersistContext& context)
{
    context.Transfer(CombatAbility.Blockable);
    context.Transfer(CombatAbility.Knockdown);
    context.Transfer(CombatAbility.Damage);
    context.Transfer<CCombatAbilityData>(CombatAbility);
}
