// CAIStateGroup_BanditGossip::OnReplace() -- the gossip ends as for any minion; a bandit that had put its weapon away draws it again
// Leaf: ?OnReplace@CAIStateGroup_BanditGossip@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0090E590.
// Name: Ego_r.pdb and FableWin.pdb.
// Callees: CAIStateGroup_MinionGossip::OnReplace 0x0090CA60, CThingCreatureBase::UnsheatheDefaultWeapon 0x00664A50 (tail jump).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_UNSHEATHEDEFAULTWEAPON
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_GOSSIP
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_BanditGossip.h"

void CAIStateGroup_BanditGossip::OnReplace()
{
    CAIStateGroup_MinionGossip::OnReplace();
    if (WasCarryingWeapon)
        GetCreature().UnsheatheDefaultWeapon();
}
