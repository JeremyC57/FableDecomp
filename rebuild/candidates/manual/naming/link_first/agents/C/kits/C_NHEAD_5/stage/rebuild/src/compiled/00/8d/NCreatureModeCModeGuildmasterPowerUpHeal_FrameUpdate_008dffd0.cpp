// NCreatureMode::CModeGuildmasterPowerUpHeal::FrameUpdate() -- base update; when the heal timer runs out or the boss has no living helper creatures left, set the "heal followers release" combat action
// Leaf: ?FrameUpdate@CModeGuildmasterPowerUpHeal@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008DFFD0, 140 bytes (+ int3 padding), `ret`; vtable 0x012685BC slot 3.
// Name: FableWin.pdb ?FrameUpdate@CModeGuildmasterPowerUpHeal@NCreatureMode@@UAEXXZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODEGUILDMASTERPOWERUPHEAL_MEMBERS
#define FABLE_RETAIL_VT_CCOMBATACTION_GUILDMASTER_FOLLOWERSRELEASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CTCBOSS_LIVINGHELPERS
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCombatAction_Guildmaster_FollowersRelease.h"
#include "engine/CTCBoss.h"
#include "engine/CThingAICreature.h"
#include "engine/NCreatureMode_CModeGuildmasterPowerUpHeal.h"

void NCreatureMode::CModeGuildmasterPowerUpHeal::FrameUpdate()
{
    CModeBase::FrameUpdate();
    long remaining = --Timer;
    CTCBoss* boss;
    ParentThing.GetTC(TCI_BOSS, &boss);
    if (remaining <= 0 || boss->CountLivingHelpers() == 0) {
        CThingCreatureBase& creature = static_cast<CThingCreatureBase&>(ParentThing);
        creature.SetCurrentAction(CCombatAction_Guildmaster_HealFollowersRelease(creature));
    }
}
