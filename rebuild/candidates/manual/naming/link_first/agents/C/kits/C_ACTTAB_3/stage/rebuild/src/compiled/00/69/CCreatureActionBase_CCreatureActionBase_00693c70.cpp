// CCreatureActionBase::CCreatureActionBase(CThingCreatureBase&, const CSoundPair&, long, long) (0x00693C70) -- the base creature-action constructor: attach the
//   creature, one-frame total and action time, the interruption group and priority, the sound pair, no pause (-1 frame and timer), empty containers, a new default
//   animation entry, and the next action id
// Leaf: ??0CCreatureActionBase@@QAE@AAVCThingCreatureBase@@ABVCSoundPair@@JJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00693C70, 321 bytes, `ret 10h`; class table 0x01259D24. Name: Ego_r.pdb and FableWin.pdb.
// Callees: CBaseObject::CBaseObject 0x0099A380; CBaseIntelligentPointer constructor 0x00A01B10 and SetPItem 0x00A01B90 (CIntelligentPointer<CThingCreatureBase>
//   table 0x0123E7D8, CIntelligentPointer<CThing> table 0x01238C6C); malloc 0x00BFEA0E (the head node of the map); operator new 0x00BFEA1A;
//   CAnimationEntry(long, long, long, long) 0x005DED00; CCountedPointer<CAnimationEntry>::Reset 0x00696830.
// Data: CCreatureActionBase::StaticCurrentActionID 0x013BA8B4 (?StaticCurrentActionID@CCreatureActionBase@@0JA in Ego_r.pdb, FableWin.pdb and Ego_d.pdb).
// Layout: engine/CCreatureActionBase.h; ActionEvents +0x84, CutSceneEvents +0x90, DependentThings +0x9c (12-byte retail containers).
// Shape: initialisers in the order of the members; AnimMovementStep and NextMovementPos stay unset. `ActionID = StaticCurrentActionID; ++StaticCurrentActionID;`
//   reads the counter again, because the store to ActionID may change it.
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
#define FABLE_RETAIL_CCREATUREACTIONBASE_SOUNDCTOR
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

CCreatureActionBase::CCreatureActionBase(CThingCreatureBase& creature, const CSoundPair& sounds, long interruptionGroupID, long interruptionPriority)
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
    PAnimEntry.Reset(new CAnimationEntry(0, 0, 0, 2));
    ActionID = StaticCurrentActionID;
    ++StaticCurrentActionID;
}
