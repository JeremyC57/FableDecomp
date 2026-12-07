// CAIStateGroup_VersusEnemyBase::OnActivate() -- register the creature as a combatant against its target
// Leaf: ?OnActivate@CAIStateGroup_VersusEnemyBase@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00962A90, length 88 bytes (+ int3 padding); vftable 0x0128CBA4 slot 2.
// Callees: ?IsInMeleeAsAttacker@CThingCreatureBase@@QBE_NXZ 0x00662410 (on the brain's creature, +0x18), GetPItem 0x00A01B50 three
//   times on PTargetThing (+0x14: the inline IS_THING_ALIVE, then the argument), ?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ 0x008FCFC0,
//   the inline CWorld::GetCombatManager (+0x4C), ?RegisterCombatant@CCombatManager@@QAEXAAVCThingCreatureBase@@0_N@Z 0x006EDC50
//   (Ego_r + FableWin; by reference).
// Port (agent BEH37 uVE): the row-local CThingAICreature / CCombatManager / CWorld / CBaseIntelligentPointer / CAIBrain / CAIStateGroupBase
//   models replaced by the shared headers (the landed 0x009547D0 preamble); RegisterCombatant now binds the PDB by-reference spelling (was
//   the row-local ?RegisterCombatant@CCombatManager@@QAEXPAVCThingAICreature@@PAVCThing@@_N@Z). Self unchanged. Add-only opt-in
//   CAIStateGroup_VersusEnemyBase.h _ONACTIVATE (the slot-2 override declaration).
// Shape: the creature is read (ebx) before the GetWorld call and the combat manager (esi) before the argument pushes: named locals.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CCOMBATMANAGER
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_COMBATMANAGER
#define FABLE_RETAIL_CAISTATEGROUP_VERSUSENEMYBASE
#define FABLE_RETAIL_CAISTATEGROUP_VERSUSENEMYBASE_ONACTIVATE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CTCBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ThingAlive.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CCombatManager.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroup_VersusEnemyBase.h"

void CAIStateGroup_VersusEnemyBase::OnActivate()
{
    if (!GetCreature().IsInMeleeAsAttacker()) {
        if (IS_THING_ALIVE(PTargetThing)) {
            CThingAICreature& creature = GetCreature();
            CCombatManager& combatManager = GetWorld().GetCombatManager();
            combatManager.RegisterCombatant(creature, *PTargetThing.Get(), true);
        }
    }
}
