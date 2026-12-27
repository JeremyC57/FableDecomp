// CAIStateGroup_IceTrollIcicleAttack::Update() -- with a live target: mark the target's stealth component in danger, rise up if knocked down, face the target, then post the icicle attack through a brain output for two free frames, wait out any running action and boast; terminate at the end or on any failure
// NF86 (round 7, q11115): the local CCountBlock / CCountedPointer stand-in is replaced by the shared engine/CCountedPointer.h (Reset declared
//   only: FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL), so the call at 0x00668D90 binds the explicit instantiation NF83 landed there,
//   ?Reset@?$CCountedPointer@VCCreatureActionBase@@@@QAEXPAVCCreatureActionBase@@@Z (was ?Reset@CCountedPointer@@QAEXPAX@Z); the local Clone() returns CCreatureActionBase* (its PDB type).
// Leaf: ?Update@CAIStateGroup_IceTrollIcicleAttack@@MAEXXZ
// Name fix (NF96 part 2, q11460): the local CTCStealth declared SetAsInDanger (CThing* source, long status) and bound a stand-in spelling of 0x00747B80;
//   now the Ego_r.pdb + FableWin.pdb ?SetAsInDanger@CTCStealth@@QAEXABVCThing@@W4EDangerStatus@NStealth@@@Z (engine/CTCStealth.h signature;
//   the reference and the enum push the same words).
// NF84 (round 7, q11050 binder): the local CThingCreatureBase model's IsFreeToPerformAction respelt in place to the Ego_r.pdb /
//   FableWin.pdb form ?IsFreeToPerformAction@CThingCreatureBase@@QBE_NABVCCreatureActionBase@@@Z (const, by const reference; the
//   landed self row 0x00662210 defines it), as NF83 did in 0x00662210 itself; the call passes the action by reference.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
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
// Shape: the component tests are `bool has = HasTC()` locals (shr/and stored to a frame byte); the stealth lookup is a
// direct GetTC into a named pointer; the boast result is compared against 1 and both arms terminate (the compare folds
// away, the result copy in edi stays).
// Layout: Ego_r.pdb CAIStateGroup_IceTrollIcicleAttack PTarget +0x14.
// NF175 (2026-11-20, q4968): AIAction_LookAtThing 0x0097D6F0 respelled in place on the row-local CAIStateGroupBase from the stand-in
//   ?AIAction_LookAtThing@CAIStateGroupBase@@QAEJJUCIntelligentPointerConstThing@@JM@Z to the PDB
//   ?AIAction_LookAtThing@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@V?$CIntelligentPointer@$$CBVCThing@@@@JM@Z (Ego_r.pdb
//   0x008484A0, protected); PTarget and the by-value argument are the shared CIntelligentPointer<CThing> / <const CThing> (converting
//   constructor inline), the enums engine/EAIAction.h (the empty local EAIActionReturn dropped).
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table 0x012960C4 has retail's 81 slots.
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
#define FABLE_RETAIL_CCREATUREACTION_ICETROLLICICLEATTACK_INLINE_CTOR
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
#include "engine/CAIBrain.h"

class CBrainOutput { public:                           // 0x48 bytes
    unsigned long Flags;                        // +0x00 (8: perform action)
    unsigned char _pad04[0x20 - 0x04];
    CCountedPointer<CCreatureActionBase> PAction; // +0x20
    unsigned char _pad28[0x40 - 0x28];
    CBaseIntelligentPointer PTarget;            // +0x40
    CBrainOutput();                             // 0x00835620
};
inline void SetPerformAction(CBrainOutput& output, const CCombatActionBase* action)
{
    output.Flags |= 8;
    output.PAction.Reset(action->Clone());
}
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
                CThingCreatureBase& creature = GetCreature();
                CCreatureAction_IceTrollIcicleAttack action(creature, *PTarget.Get());
                if (GetCreature().IsFreeToPerformAction(action)) {
                    CBrainOutput output;
                    SetPerformAction(output, &action);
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
