// CCreatureActionBase::CCreatureActionBase(CThingCreatureBase&, float, float, const CAnimationEntry&, const CSoundPair&, long, long) -- the action with a given animation
// Leaf: ??0CCreatureActionBase@@QAE@AAVCThingCreatureBase@@MMABVCAnimationEntry@@ABVCSoundPair@@JJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00693B30. Name: FableWin.pdb and Ego_r.pdb.
// Data: CCreatureActionBase::StaticCurrentActionID 0x013BA8B4. Model: 0x00693C70, the constructor with a sound pair and no animation.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE_SETANIMATION
#define FABLE_RETAIL_CCREATUREACTIONBASE_REINITIALISEACTIONID
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CANIMATIONENTRY_VALUES_CTOR
#include "fable_string.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CAnimationEntry.h"

CCreatureActionBase::CCreatureActionBase(CThingCreatureBase& creature, float duration, float actionFraction, const CAnimationEntry& animation,
    const CSoundPair& sounds, long interruptionGroupID, long interruptionPriority)
    : PCreature(&creature)
    , TotalTime(1)
    , ActionTime(1)
    , AnimDelayTime(0)
    , FramesRunning(0)
    , InterruptionGroupID(interruptionGroupID)
    , InterruptionPriority(interruptionPriority)
    , ActionID(0)
    , Sounds(sounds)
    , PlayingSoundID(0)
    , RunningTimeSeconds(0.0f)
    , LastRunningTimeSeconds(0.0f)
    , StartFrame(0)
    , PauseFrame(-1)
    , PauseTimer(-1)
    , AddedActionAnim(false)
    , Finished(false)
    , PerformedAction(false)
    , Initialised(false)
    , NextMovementPosWorldFrame(0)
{
    SetAnimation(animation, duration, actionFraction);
    ActionID = StaticCurrentActionID;
    ++StaticCurrentActionID;
}
