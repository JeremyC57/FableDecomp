// Original release and debug tc_combat.obj have the EWeaponClass specialization.
// Leaf: ?CanBlockWithWeaponClass@CCombatAbilityBlockingData@@QBE_NW4EWeaponClass@@@Z
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA
#define FABLE_RETAIL_CTCCOMBAT_ISTOBLOCK_PASS30
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_SET_FIND
#define FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE
#include "fable_string.h"
#include "engine/CCombatAbilityBlockingData.h"

bool CCombatAbilityBlockingData::CanBlockWithWeaponClass(EWeaponClass weaponClass) const
{
    std::set<EWeaponClass>::iterator found = ValidBlockWeaponTypes.find(weaponClass);
    return found != ValidBlockWeaponTypes.end();
}
