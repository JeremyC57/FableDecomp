// CAIStateGroup_BalverineCornered::Update() -- when the target lives: refresh the creature's volume-containment tracker; inside a volume, lunge at
//   the target, else jump into the sky towards LandPos; a finished action ends the state; then Terminate.
// Leaf: ?Update@CAIStateGroup_BalverineCornered@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0094F640, 236 bytes, plain `ret`; vftable slot 12 (protected virtual). Ego_r + FableWin
//   ?Update@CAIStateGroup_BalverineCornered@@MAEXXZ.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 (IS_THING_ALIVE / deref of PTarget, the tracker's PThingInside), the inline
//   CThing::GetTC<CTCVolumeContainmentTracker> (HasTC bit, the Components map lookup 0x0040F020; retail reads the tracker local unchecked),
//   CTCVolumeContainmentTracker::Update 0x00785620, the ctors CCreatureAction_BalverineLungeAttack 0x008CCC70 /
//   CCreatureAction_BalverineCorneredJumpIntoSky 0x008CCB80 (PDB reference forms), CAIStateGroupBase::AIAction_CombatPerformActionAndWait 0x0097DA40,
//   ~CCombatActionBase 0x0062E900, CAIStateGroupBase::Terminate 0x008FCF40.
// Port + respell (agent BEH43, run uBV): was the made-up wrapper ?Update@CCorneredMethods@@QAEXXZ over row-local action / tracker / brain / thing
//   models with the pointer-form ctors and a made-up PerformActionAndWait binder; now the shared headers (the landed BanditKingCharge Update
//   0x00961790 form).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_COMBATPERFORMACTION
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CTCVOLUMECONTAINMENTTRACKER_UPDATE
#define FABLE_RETAIL_CAISTATEGROUP_BALVERINECORNERED
#define FABLE_RETAIL_CCREATUREACTION_BALVERINELUNGEATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BALVERINELUNGEATTACK_CTOR
#define FABLE_RETAIL_CCREATUREACTION_BALVERINECORNEREDJUMPINTOSKY_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BALVERINECORNEREDJUMPINTOSKY_CTOR
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/ThingAlive.h"
#include "engine/CTCVolumeContainmentTracker.h"
#include "engine/CCreatureAction_BalverineLungeAttack.h"
#include "engine/CCreatureAction_BalverineCorneredJumpIntoSky.h"
#include "engine/CAIStateGroup_BalverineCornered.h"

void CAIStateGroup_BalverineCornered::Update()
{
    if (IS_THING_ALIVE(PTarget)) {
        CTCVolumeContainmentTracker* ptc_tracker;
        GetCreature().GetTC(&ptc_tracker);
        ptc_tracker->Update();
        EAIActionReturn result;
        if (ptc_tracker->GetPThingInside())
            result = AIAction_CombatPerformActionAndWait(CCreatureAction_BalverineLungeAttack(GetCreature(), *PTarget), false);
        else
            result = AIAction_CombatPerformActionAndWait(CCreatureAction_BalverineCorneredJumpIntoSky(GetCreature(), *PTarget, LandPos), false);
        if (result == AI_ACTION_FINISHED) {
            Terminate();
            return;
        }
    }
    Terminate();
}
