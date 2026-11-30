// CAIStateGroup_Guildmaster::Cleanup() -- take the Guildmaster out of the combat manager if he is attacking in melee.
// Leaf: ?Cleanup@CAIStateGroup_Guildmaster@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00977770, length 44 bytes, `ret`.
// Callees: CThingCreatureBase::IsInMeleeAsAttacker @ 0x00662410, CAIStateGroupBase::GetWorld @ 0x008FCFC0, CCombatManager::DeregisterCombatant
//   @ 0x006ED9C0 on the world's combat manager (CWorld::GetCombatManager, inline: +0x4c).
// NF559 (2026-11-30, NF554-1 slot-named row, slot 9 of vftable 0x0128D444): onto engine/CAIStateGroup_Guildmaster.h
//   (FABLE_RETAIL_CAISTATEGROUP_GUILDMASTER_VIRTUAL_MODEL declares the public virtual Cleanup, slot 9) as the landed sibling 0x00977760;
//   Ego_r.pdb / FableWin.pdb ?Cleanup@CAIStateGroup_Guildmaster@@UAEXXZ. Second check (NF542-2): the Ego_r twin 0x0099CBC0 calls
//   IsInMeleeAsAttacker, GetWorld, DeregisterCombatant (`ret`), FableWin's 0x02BFE670 the same through GetCreature / GetCombatManager.
//   Was the row-local public non-virtual ?Cleanup@CAIStateGroup_Guildmaster@@QAEXXZ.
// Shape: the creature is read into a named local before the GetWorld call (it is pushed after it, as retail).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CAISTATEGROUP_GUILDMASTER_VIRTUAL_MODEL
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_COMBATMANAGER
#include "fable_string.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CWorld.h"
#include "engine/CCombatManager.h"
#include "engine/CAIStateGroup_Guildmaster.h"
#include "engine/CAIBrain.h"

void CAIStateGroup_Guildmaster::Cleanup()
{
    if (GetCreature().IsInMeleeAsAttacker()) {
        CThingAICreature& creature = GetCreature();
        GetWorld().GetCombatManager().DeregisterCombatant(creature);
    }
}
