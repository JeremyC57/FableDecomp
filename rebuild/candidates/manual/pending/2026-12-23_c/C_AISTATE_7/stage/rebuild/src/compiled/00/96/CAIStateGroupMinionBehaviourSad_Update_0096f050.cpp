// CAIStateGroup_MinionBehaviourSad::Update() -- while the sad-making thing is alive: walk up to it (1.5 units), turn
// Leaf: ?Update@CAIStateGroup_MinionBehaviourSad@@UAEXXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// to look at it, then (once) drop to the knees with the DROP_TO_KNEES animation and keep the emote going; a failed
// approach or look terminates the group.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0096F050, length 301 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (IS_THING_ALIVE + the by-value copies), ctor @ 0x00A01B10,
// SetPItem @ 0x00A01B90 (CIntelligentPointer<const CThing> vtable 0x01237F1C built in the argument slot),
// CAIStateGroupBase::AIAction_MoveToThingProximity @ 0x0097E380, AIAction_LookAtThing @ 0x0097D6F0, Terminate
// @ 0x008FCF40, CCharString(const char*, long) @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0, CCreatureAction_PlayAnimation
// @ 0x008424F0, AIAction_PerformAction @ 0x0097D8B0, ~CCreatureActionBase @ 0x00693EF0,
// CAIStateGroupBehaviourBase::UpdateEmote @ 0x00957A20.
// Shape: the landed GoToPub::SitIdle animation shape (named CCharString, CSoundPair() temporary zeroed between the
// pushes, the action a temporary inside the PerformAction call); the `reached` flag a byte local whose address goes
// to MoveToThingProximity. PSadBecauseOfThing is +0x34, WasMourning +0x3d.
// Classes: engine/CAIStateGroup_MinionBehaviourSad.h over engine/CAIStateGroupBase.h (account C, 2026-12-26); before, a local model.
// Naming (NF568, F567-4): the PlayAnimation constructor 0x008424F0 binds its PDB spelling (Ego_r 0x0051CA00 + FableWin 0x01DDEED0)
//   ??0CCreatureAction_PlayAnimation@@QAE@AAVCThingCreatureBase@@ABVCCharString@@ABVCSoundPair@@_N33JJ@Z (was the pointer stand-in); the
//   creature goes by reference as the PDB declares (R489-3).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE_GETCREATUREMODEMANAGER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION_IMPLICIT_DTOR
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION_NOWAIT
#define FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE_UPDATEEMOTE
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/ThingAlive.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureAction_PlayAnimation.h"
#include "engine/CAIStateGroup_MinionBehaviourSad.h"

void CAIStateGroup_MinionBehaviourSad::Update()
{
    if (IS_THING_ALIVE(PSadBecauseOfThing)) {
        bool reached;
        if (AIAction_MoveToThingProximity(ACTION_REPEAT_UNTIL_FINISHED, PSadBecauseOfThing, 1.5f, reached, AI_MOVEMENT_WALKING, true, false, true, true, 0.0f) != AI_ACTION_FINISHED) {
            Terminate();
            return;
        }
        if (AIAction_LookAtThing(ACTION_REPEAT_UNTIL_FINISHED, PSadBecauseOfThing, 0x11, 0.0027777f) != AI_ACTION_FINISHED) {
            Terminate();
            return;
        }
        if (!WasMourning) {
            WasMourning = true;
            CCharString animation("DROP_TO_KNEES");
            AIAction_PerformAction(CCreatureAction_PlayAnimation(GetCreature(), animation, CSoundPair(), false, true, false, 0, 0));
        }
        UpdateEmote();
    }
}
