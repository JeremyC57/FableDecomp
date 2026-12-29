// Leaf: ??0CCreatureAction_HeroLoadRangedWeapon@@QAE@ABV0@@Z
#define FABLE_RETAIL_TAVERN_TABLE_POINTER_OWNER_PASS33             // 0x0065D7BA: ??_G of CIntelligentPointer<CThingObject> is size code
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CREATURE_ACTION_COPY_LIFETIME
#define FABLE_RETAIL_CCREATUREACTION_HEROLOADRANGEDWEAPON_CLASS
#define FABLE_RETAIL_CCREATUREACTION_HEROLOADRANGEDWEAPON_RTTI_DECLS
#include "engine/CCreatureAction_HeroLoadRangedWeapon.h"

CCreatureAction_HeroLoadRangedWeapon::CCreatureAction_HeroLoadRangedWeapon(const CCreatureAction_HeroLoadRangedWeapon& other)
    : CCreatureActionBase(other),
      PRangedWeapon(other.PRangedWeapon),
      PAmmo(other.PAmmo)
{
}

CCreatureActionBase* CCreatureAction_HeroLoadRangedWeapon::Clone() const
{
    return new CCreatureAction_HeroLoadRangedWeapon(*this);
}
