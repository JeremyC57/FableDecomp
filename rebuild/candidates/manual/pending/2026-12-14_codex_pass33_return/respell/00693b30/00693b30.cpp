// Leaf: ??0CCreatureActionBase@@QAE@AAVCThingCreatureBase@@MMABVCAnimationEntry@@ABVCSoundPair@@JJ@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_SETANIMATION
#define FABLE_RETAIL_CCREATUREACTIONBASE_REINITIALISEACTIONID
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureActionBase.h"

CCreatureActionBase::CCreatureActionBase(CThingCreatureBase& creature, float speed, float blendTime,
    const CAnimationEntry& animation, const CSoundPair& sound, long group, long priority)
    : PCreature(&creature), TotalTime(1), ActionTime(1), AnimDelayTime(0), FramesRunning(0),
      InterruptionGroupID(group), InterruptionPriority(priority), ActionID(0), Sounds(sound),
      PlayingSoundID(0), RunningTimeSeconds(0), LastRunningTimeSeconds(0),
      StartFrame(0), PauseFrame(-1), PauseTimer(-1), AddedActionAnim(false),
      Finished(false), PerformedAction(false), Initialised(false), NextMovementPosWorldFrame(0)
{
    SetAnimation(animation, speed, blendTime);
    ActionID = StaticCurrentActionID;
    ++StaticCurrentActionID;
}
