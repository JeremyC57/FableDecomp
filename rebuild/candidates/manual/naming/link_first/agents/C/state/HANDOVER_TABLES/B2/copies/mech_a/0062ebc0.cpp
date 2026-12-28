// Leaf: ??0CCreatureActionBase@@QAE@ABV0@@Z
#define FABLE_RETAIL_INTERRUPTABLE_AUTOTURN_PASS30
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_MAP_COPY_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CTORS_PASS22
#define FABLE_RETAIL_STLP_LIST_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32   // 0x004D6915 as in Fable.exe
#include "engine/CThingCreatureBase.h"
#include "engine/CMeleeCombatAbilityDef.h"
#include "engine/CCombatActionBase.h"

CCreatureActionBase::CCreatureActionBase(const CCreatureActionBase& other)
    : CBaseObject(other)
    , PCreature(other.PCreature)
    , TotalTime(other.TotalTime)
    , ActionTime(other.ActionTime)
    , AnimDelayTime(other.AnimDelayTime)
    , FramesRunning(other.FramesRunning)
    , InterruptionGroupID(other.InterruptionGroupID)
    , InterruptionPriority(other.InterruptionPriority)
    , ActionID(other.ActionID)
    , PItemRemoved(other.PItemRemoved)
    , Sounds(other.Sounds)
    , PlayingSoundID(other.PlayingSoundID)
    , RunningTimeSeconds(other.RunningTimeSeconds)
    , LastRunningTimeSeconds(other.LastRunningTimeSeconds)
    , StartFrame(other.StartFrame)
    , PauseFrame(other.PauseFrame)
    , PauseTimer(other.PauseTimer)
    , AnimMovementStep(other.AnimMovementStep)
    , AddedActionAnim(other.AddedActionAnim)
    , Finished(other.Finished)
    , PerformedAction(other.PerformedAction)
    , Initialised(other.Initialised)
    , NextMovementPosWorldFrame(other.NextMovementPosWorldFrame)
    , NextMovementPos(other.NextMovementPos)
    , PAnimEntry(other.PAnimEntry)
    , PPreceedingPAnimEntry(other.PPreceedingPAnimEntry)
    , ActionEvents(other.ActionEvents)
    , CutSceneEvents(other.CutSceneEvents)
    , DependentThings(other.DependentThings)
{
}
