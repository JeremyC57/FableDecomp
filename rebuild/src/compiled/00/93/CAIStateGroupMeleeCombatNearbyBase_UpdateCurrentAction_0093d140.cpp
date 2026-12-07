// CAIStateGroup_MeleeCombatNearbyBase::UpdateCurrentAction() -- let the creature finish its current action once it is free to do so.
// Leaf: ?UpdateCurrentAction@CAIStateGroup_MeleeCombatNearbyBase@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0093D140, 47 bytes. Ego_r.pdb 0x00960EE0 + FableWin.pdb 0x02B8F820
//   ?UpdateCurrentAction@CAIStateGroup_MeleeCombatNearbyBase@@IAEXXZ (protected).
// Port + access respell (agent BEH35, 2026-12-07): was `QAE` on a row-local CAIStateGroupBase / CAIBrain / CThingCreatureBase model; now
//   engine/CAIStateGroup_MeleeCombatNearbyBase.h (_MOVE: the protected member), CAIStateGroupBase.h / CAIBrain.h (the inline GetCreature:
//   PBrain->PCreature, re-read for every call) and CThingCreatureBase.h (_ACTIONQUERY IsPerformingAnyAction 0x006622A0, _FREETOFINISH
//   IsFreeToFinishAction 0x006621C0, _FINISHACTION FinishCurrentAction 0x00662650, the sibling-call `jmp`).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CTHINGCREATUREBASE_FREETOFINISH
#define FABLE_RETAIL_CTHINGCREATUREBASE_FINISHACTION
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBY_MOVE
#define FABLE_RETAIL_C3DVECTOR
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_MeleeCombatNearbyBase.h"

void CAIStateGroup_MeleeCombatNearbyBase::UpdateCurrentAction()
{
    if (GetCreature().IsPerformingAnyAction() && GetCreature().IsFreeToFinishAction())
        GetCreature().FinishCurrentAction();
}
