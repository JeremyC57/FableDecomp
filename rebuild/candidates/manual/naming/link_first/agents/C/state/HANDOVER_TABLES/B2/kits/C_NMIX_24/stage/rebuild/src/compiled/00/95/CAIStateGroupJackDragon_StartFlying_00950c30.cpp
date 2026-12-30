// CAIStateGroup_JackDragon::StartFlying(CThingCreatureBase& creature, std::vector<C3DVector>& route, C3DVector& previous_pos, CCountedPointer<CCreatureActionBase> action) -- when the own creature has a mode manager, adds a new
//   CModeDragonFlying (speed 10) over the route and idles one tick
// Leaf: ?StartFlying@CAIStateGroup_JackDragon@@AAEXAAVCThingCreatureBase@@AAV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@AAVC3DVector@@V?$CCountedPointer@VCCreatureActionBase@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00950C30, 192 bytes (+ int3 padding).
// Callees:
//   CVectorMap::LowerBound 0x0040F020 (GetTC expanded), operator new 0x00BFEA1A, the constructor of NCreatureMode::CModeDragonFlying 0x008E1150, CCountedPointer<CModeBase>(CModeBase*) 0x00718A00, CTCCreatureModeManager::AddMode 0x0073ACC0,
//   CAIStateGroupBase::AIAction_DoNothing 0x0097E200, operator delete 0x00BFE9BC.
// Classes: the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_ADDMODEPOINTER
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_JackDragon.h"
#include "engine/NCreatureMode_CModeDragonFlying.h"

void CAIStateGroup_JackDragon::StartFlying(CThingCreatureBase& creature, std::vector<C3DVector>& route, C3DVector& previous_pos, CCountedPointer<CCreatureActionBase> action)
{
    CTCCreatureModeManager* modes;
    if (PBrain->GetCreature().GetTC(TCI_ENTITY_MODE_MANAGER, &modes)) {
        modes->AddMode(CCountedPointer<CTCCreatureModeManager::CModeBase>(new NCreatureMode::CModeDragonFlying(creature, route, previous_pos, 10.0f, action)));
        AIAction_DoNothing();
    }
}
