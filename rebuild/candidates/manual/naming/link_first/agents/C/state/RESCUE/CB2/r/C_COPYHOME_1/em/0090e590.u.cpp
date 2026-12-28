// CAIStateGroup_BanditGossip::OnReplace() -- ends the gossip as every minion does, then draws the weapon again if the bandit had one in the hand before
// Leaf: ?OnReplace@CAIStateGroup_BanditGossip@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0090E590, length 29 bytes (+ int3 padding).
// Callees: CAIStateGroup_MinionGossip::OnReplace 0x0090CA60 (the base's, called directly), CThingCreatureBase::UnsheatheDefaultWeapon 0x00664A50 (a jump, last call).
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_UNSHEATHEDEFAULTWEAPON_DECL
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_GOSSIP
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#include "fable_string.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_BanditGossip.h"

void CAIStateGroup_BanditGossip::OnReplace()
{
    CAIStateGroup_MinionGossip::OnReplace();
    if (WasCarryingWeapon)
        GetCreature().UnsheatheDefaultWeapon(), WasCarryingWeapon = false;
}
