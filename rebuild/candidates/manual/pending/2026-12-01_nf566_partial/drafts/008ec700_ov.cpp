// CCreatureAction_UndeadReturnToEarth::FinishAction() -- base FinishAction; once the action has run its full time, hand the creature a temporary CCreatureAction_UndeadIdleUnderground as its current action
// Leaf: ?FinishAction@CCreatureAction_UndeadReturnToEarth@@UAEXXZ
// PROBE (NF566, header overlay ov/f1: F566-2): onto engine/CCreatureAction_UndeadReturnToEarth.h (VIRTUAL_MODEL) over the MELEE CCombatActionBase,
//   the temporary from engine/CCreatureAction_UndeadIdleUnderground.h with the overlay's inline-constructor opt-in.
#define FABLE_RETAIL_CCREATUREACTION_UNDEADRETURNTOEARTH_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_UNDEADIDLEUNDERGROUND_INLINE_CTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_ALLOWSCOMBINATIONANIMS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_ACCESSORS
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CCombatActionBase.h"
#include "engine/CTCCreatureModeManager.h"

#include "engine/CCreatureAction_UndeadReturnToEarth.h"
#include "engine/CCreatureAction_UndeadIdleUnderground.h"

void CCreatureAction_UndeadReturnToEarth::FinishAction()
{
    CCombatActionBase::FinishAction();
    if (FramesRunning >= TotalTime)
        PCreature.Get()->SetCurrentAction(CCreatureAction_UndeadIdleUnderground(*PCreature.Get()));
}
