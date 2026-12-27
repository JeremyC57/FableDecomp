// CAIStateGroup_IceTrollIcicleAttack::Update() -- with a live target: mark the target's stealth component in danger, rise up if knocked down, face the target, then post the icicle attack through a brain output for two free frames, wait out any running action and boast; terminate at the end or on any failure
// Leaf: ?Update@CAIStateGroup_IceTrollIcicleAttack@@MAEXXZ
// Flags: /d2inlT160
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009621F0, length 733 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer ctor @ 0x00A01B10 / GetPItem @ 0x00A01B50 / SetPItem @ 0x00A01B90 / dtor @ 0x00A01C10,
// CVectorMap::LowerBound @ 0x0040F020, CTCStealth::SetAsInDanger @ 0x00747B80, CTCCreatureModeManager::HasMode @ 0x0073A8A0,
// CCreatureAction_RiseUp ctor @ 0x008BD880, ~CCombatActionBase @ 0x0062E900, AIAction_PerformActionAndWait @ 0x0097DB70,
// AIAction_LookAtThing @ 0x0097D6F0, IsStopping @ 0x008FD010, CCombatActionBase ctor @ 0x00857F30 (code 0x96; vtable
// CCreatureAction_IceTrollIcicleAttack 0x012960C4), CThingCreatureBase::IsFreeToPerformAction @ 0x00662210 /
// IsPerformingAnyAction @ 0x006622A0, CBrainOutput ctor @ 0x00835620, CCountedPointer::Reset @ 0x00668D90,
// CAIBrain::SetOutput @ 0x0088B8F0 / SuspendSuspendableProcess (virtual slot 2), operator delete @ 0x00BFE9BC, AIAction_DoNothing
// @ 0x0097E200, CCharString ctor @ 0x0099EBF0 / dtor @ 0x0099EAE0, CCreatureAction_PlayCombatAnimation ctor @ 0x008B7FF0,
// AIAction_CombatPerformActionAndWait @ 0x0097DA40, Terminate @ 0x008FCF40.
// Shape: both component lookups are GetTC into a named pointer (its flag stands in a frame byte); the boast result is
// compared against 1 and both arms terminate (the compare folds away, the result copy in edi stays).
// Layout: Ego_r.pdb CAIStateGroup_IceTrollIcicleAttack PTarget +0x14.
// Class (account C, 2026-12-26): every class comes from its shared header; the class table 0x012960C4 of CCreatureAction_IceTrollIcicleAttack has retail's 81 slots. The calls bind the
//   PDB names of their targets through those headers.
// Inline-budget: /d2inlT160 -- retail expands the constructor of CCreatureAction_IceTrollIcicleAttack here (class table store at 0x0096238A). With the whole classes of the
//   shared headers the compiler's default threshold leaves it a call (measured: 82, 95, 110 and 130 leave it, 160 and 200 expand it); no keyword is needed.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_INLINE
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_NSTEALTH_EDANGERSTATUS
#define FABLE_RETAIL_CTCSTEALTH
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CBRAINOUTPUT_ONLY
#define FABLE_RETAIL_CAIBRAIN
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_SUSPENDABLE_BASE
#define FABLE_RETAIL_CAIBRAIN_SETOUTPUT
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_COMBATPERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAISTATEGROUP_ICETROLLICICLEATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_ICETROLL_ICICLE_RUNNABLE_PASS32
#define FABLE_RETAIL_CCREATUREACTION_ICETROLLICICLEATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_ICETROLLICICLEATTACK_CONSTRUCTORS
#define FABLE_RETAIL_CCREATUREACTION_PLAYCOMBATANIMATION
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CThingAICreature.h"
#include "engine/ThingAlive.h"
#include "engine/CTCStealth.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/NCreatureMode.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CCombatActionBase.h"
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#include "engine/CCountedPointer.h"
#include "engine/CCreatureAction_IceTrollIcicleAttack.h"
#include "engine/CCreatureAction_RiseUp.h"
#include "engine/CCreatureAction_PlayCombatAnimation.h"
#include "engine/CAIStateGroup_IceTrollIcicleAttack.h"
#include "engine/campfire_types.h"
#include "engine/CAIBrain.h"

void CAIStateGroup_IceTrollIcicleAttack::Update()
{
    if ((PTarget.Get() != 0 && !PTarget.Get()->IsDead())) {
        CTCStealth* stealth;
        if (PTarget.Get()->GetTC(TCI_STEALTH, &stealth))
            stealth->SetAsInDanger(GetCreature(), NStealth::DANGER_STATUS_COMBAT);
        CTCCreatureModeManager* modes;
        if (GetCreature().GetTC(TCI_ENTITY_MODE_MANAGER, &modes) && modes->IsModeActive(NCreatureMode::MODE_UNDERGROUND)) {
            EAIActionReturn ret = AIAction_PerformActionAndWait(CCreatureAction_RiseUp(GetCreature()), false);
            if (ret == AI_ACTION_TERMINATE_PROCESS) {
                Terminate();
                return;
            }
        }
        if (AIAction_LookAtThing(ACTION_REPEAT_UNTIL_FINISHED, PTarget, 1, 0.01f) == AI_ACTION_FINISHED && (PTarget.Get() != 0 && !PTarget.Get()->IsDead()) && !IsStopping()) {
            long remaining = 2;
            do {
                CCreatureAction_IceTrollIcicleAttack action(GetCreature(), *PTarget.Get());
                if (GetCreature().IsFreeToPerformAction(action)) {
                    CBrainOutput output;
                    output.SetAsPerformAction(action);
                    PBrain->SetOutput(output);
                    --remaining;
                }
                PBrain->SuspendSuspendableProcess();
                if (IsStopping()) {
                    Terminate();
                    return;
                }
            } while (remaining > 0);
            while (GetCreature().IsPerformingAnyAction()) {
                if (AIAction_DoNothing() == AI_ACTION_TERMINATE_PROCESS) {
                    Terminate();
                    return;
                }
            }
            EAIActionReturn ret = AIAction_CombatPerformActionAndWait(CCreatureAction_PlayCombatAnimation(GetCreature(), "ICICLE_BOAST", true), false);
            if (ret == AI_ACTION_TERMINATE_PROCESS) {
                Terminate();
                return;
            }
        }
    }
    Terminate();
}
