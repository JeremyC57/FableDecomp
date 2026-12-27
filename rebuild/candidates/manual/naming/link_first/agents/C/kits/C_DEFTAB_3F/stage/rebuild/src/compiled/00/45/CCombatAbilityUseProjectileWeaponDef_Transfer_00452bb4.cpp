// CCombatAbilityUseProjectileWeaponDef::Transfer(CPersistContext& context) -- persist the combat ability data: AbleToStrafeAndShoot, ShotAccuracyPercentage, then the CCombatAbilityData part
// Leaf: ?Transfer@CCombatAbilityUseProjectileWeaponDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00452BB4, 46 bytes.
// Name: slot 18 of the class table 0x012326DC; Ego_r.pdb 0x00457BB3, FableWin.pdb 0x0194D9C6.
// Callees: CPersistContext::Transfer<T>, the last one for CCombatAbilityData @ 0x00452B4D.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATABILITY_INTERFACE_CTORS
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYPROJECTILEATTACKDATA
#define FABLE_RETAIL_CCOMBATABILITYUSEPROJECTILEWEAPONDEF
#define FABLE_RETAIL_CCOMBATABILITYUSEPROJECTILEWEAPONDEF_ALLOC
#define FABLE_RETAIL_CCOMBATABILITYUSEPROJECTILEWEAPONDEF_COPY_DECLS
#define FABLE_RETAIL_CCOMBATABILITYUSEPROJECTILEWEAPONDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#pragma optimize("s", on)
#include "engine/CCombatAbilityUseProjectileWeaponDef.h"

class CPersistContext { public:
    template <class T> void Transfer(T& value);
};

void CCombatAbilityUseProjectileWeaponDef::Transfer(CPersistContext& context)
{
    context.Transfer(CombatAbility.AbleToStrafeAndShoot);
    context.Transfer(CombatAbility.ShotAccuracyPercentage);
    context.Transfer<CCombatAbilityData>(CombatAbility);
}
