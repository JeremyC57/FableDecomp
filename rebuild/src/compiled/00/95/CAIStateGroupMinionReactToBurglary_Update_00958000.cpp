// CAIStateGroup_MinionReactToBurglary::Update() -- turn to face the burglar; once facing, play the ST_SURPRISED
// Leaf: ?Update@CAIStateGroup_MinionReactToBurglary@@UAEXXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// animation (sound pair 0x2B); then hand control back (0x008FCF40).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00958000, length 189 bytes (+ int3 padding).
// Callees: CAIStateGroupBase::AIAction_LookAtThing @ 0x0097D6F0 (repeat 1, the by-value CIntelligentPointer
// copy built in its argument slot: ctor @ 0x00A01B10, vtable 0x01237F1C, SetPItem(GetPItem()) @ 0x00A01B90/0x00A01B50,
// flags 0x23, turn speed 1/72), CCharString(const char*, long) @ 0x0099EBF0 ("ST_SURPRISED" @ 0x01294E38),
// CCreatureAction_PlayAnimation ctor @ 0x008424F0, CAIStateGroupBase::AIAction_PerformAction @ 0x0097D8B0,
// ~CCreatureActionBase @ 0x00693EF0, ~CCharString @ 0x0099EAE0, the state-group finish call @ 0x008FCF40
// (manifest "CXMVPlaybackInfo" is propagated and wrong).
// Shape: the `== 2 && PerformAction(&temporary...)` full expression keeps the temporaries' construction flags in ebx
// (`mov ebx,3`, `test bl,2` / `test bl,1` before each destructor); the animation name is an IMPLICIT CCharString
// conversion temporary (a literal argument), which VC7.1 builds before every other argument. Class: engine/CAIStateGroup_MinionReactToBurglary.h.
// Name fix (agentNF7 2026-11-10): the local CIntelligentPointer wrapper structs replaced by the shared CIntelligentPointer<T> (engine/CIntelligentPointer.h), so the vtables bind ??_7?$CIntelligentPointer@VCThing@@@@6B@ 0x01238C6C / ??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@ 0x01237F1C.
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
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION_IMPLICIT_DTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION_NOWAIT
#define FABLE_RETAIL_CSOUNDPAIR_ORIGINAL_CTORS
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
#include "engine/CSoundPair.h"
#include "engine/CCreatureAction_PlayAnimation.h"
#include "engine/CAIStateGroup_MinionReactToBurglary.h"

void CAIStateGroup_MinionReactToBurglary::Update()
{
    AIAction_LookAtThing(ACTION_REPEAT_UNTIL_FINISHED, PBurglar, 35, 0.013888889f) == AI_ACTION_FINISHED &&
        AIAction_PerformAction(CCreatureAction_PlayAnimation(GetCreature(), "ST_SURPRISED", CSoundPair(43, 43), false, true, false, 0, 0));
    Terminate();
}
