// CAIStateGroup_SummonerLightningAttack::Update() -- with a live target and the summoner free to act: mark the target's stealth as in danger, sheathe any live weapon in the primary slot, turn to face the target, play the lightning-orb-into action, wait out any running action, play the lightning-idle action and schedule the next preemptive use from the def's delay; always terminates
// Leaf: ?Update@CAIStateGroup_SummonerLightningAttack@@UAEXXZ
// Actions: the classes of the file's anonymous namespace (?A0x0ef6cb01 in Ego_r, FableWin and Ego_d.pdb); their functions are the unit included below.
// Link-first (strong-copy rows, 2026-12-22): IS_THING_ALIVE is the shared engine/ThingAlive.h template under its PDB name (FableWin.pdb), kept out
//   of line (_NOINLINE), where the row had a non-template declaration on a local pointer struct.
//   CThing and its component lookup come from engine/CThing.h; AIAction_LookAtThing 0x0097D6F0 and the converting constructor 0x007C2930 take their PDB names.
// Naming wave 18: the global stand-in g_FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0096FCD0, length 568 bytes (0x128 frame: three action temporaries share it).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CVectorMap::LowerBound @ 0x0040F020 (0x36 stealth, ternary
//   pick) / const @ 0x004365B0 (0x46 carrying), CTCStealth::SetAsInDanger @ 0x00747B80, CTCCarrying::GetThingInPrimarySlot
//   @ 0x006A1440, CCreatureAction_SummonerSheatheWeapon ctor @ 0x008CBF00, CCreatureAction_SummonerLightningOrbInto ctor
//   @ 0x008CBD90 / dtor @ 0x00719C30, CCreatureAction_SummonerLightningIdle ctor @ 0x00970240, ~CCombatActionBase
//   @ 0x0062E900, AIAction_CombatPerformActionAndWait @ 0x0097DA40, AIAction_LookAtThing @ 0x0097D6F0 (the target passed
//   by value through CIntelligentPointer<const CThing>(const CIntelligentPointer<CThing>&) @ 0x007C2930),
//   IS_THING_ALIVE<CIntelligentPointer<CThing>> @ 0x004CC340 (__fastcall), IsPerformingAnyAction @ 0x006622A0,
//   AIAction_DoNothing @ 0x0097E200, GetWorld @ 0x008FCFC0 (evaluated for the static CWorld::GetFrame @ 0x0049D870),
//   Terminate @ 0x008FCF40; frame rate global 0x01375550, ftol 0x00BFEA70.
// Layout: Ego_r.pdb CAIStateGroup_SummonerLightningAttack (PTarget +0x14, PDef +0x1c, NextFrameForPreemptiveUse +0x20) over
//   the landed CAIStateGroupBase model (the generated header flattens the vptr into __vftable/_pad bytes); creature flag
//   byte +0x1c8 bit 1 AISuspended, CSummonerDef +0x38 LightningSecondsToWaitBeforeReuse.
// Shape: the sheathe loop is `for (;;)` with `break`/`continue` exits and `if (result != AI_ACTION_TERMINATE_PROCESS) continue; Terminate(); return;`
//   (keeps retail's unrotated loop and the in-loop Terminate epilogue); every perform result is a NAMED EAIActionReturn (an inline
//   `== 1` on the call materialises a bool because of the temporary's destructor); the delay and the frame rate are read
//   into locals before the GetFrame call.
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_ITEM_NE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE_OUTOFLINE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CTCSTEALTH
#define FABLE_RETAIL_CTCSTEALTH_STATTYPE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_NSTEALTH_EDANGERSTATUS
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERLIGHTNINGORBINTO_CLASS
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERLIGHTNINGORBINTO_DTOR_CALLED
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CTHINGAICREATURE_ISAISUSPENDED
#include "engine/fable_ai_action_enums.h"
#include "../src/compiled/00/97/CCreatureActionSummonerLightningIdle_CCreatureActionSummonerLightningIdle_00970240.cpp"
#include "engine/CTCStealth.h"
#include "engine/CTCCarrying.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/ThingAlive.h"
#include "engine/CCreatureAction_SummonerSheatheWeapon.h"
#include "engine/CCreatureAction_SummonerLightningOrbInto.h"

static inline bool IsTargetAlive(const CIntelligentPointer<CThing>& p)
{
    if (p.Get() != 0) {
        if (!p->IsDead())
            return true;
    }
    return false;
}

void CAIStateGroup_SummonerLightningAttack::Update()
{
    if (IsTargetAlive(PTarget) && !GetCreature().IsAISuspended()) {
        CTCStealth* stealth;
        if (PTarget->GetTC(&stealth))
            stealth->SetAsInDanger(GetCreature(), NStealth::DANGER_STATUS_RANGED_COMBAT);
        const CTCCarrying* carrying;
        if (GetCreature().PeekTC(TCI_CARRYING, &carrying)) {
            for (;;) {
                CThing* weapon = carrying->GetThingInPrimarySlot();
                if (!weapon)
                    break;
                if (weapon->IsDead())
                    continue;
                EAIActionReturn result = AIAction_CombatPerformActionAndWait(CCreatureAction_SummonerSheatheWeapon(GetCreature()), false);
                if (result != AI_ACTION_TERMINATE_PROCESS)
                    continue;
                Terminate();
                return;
            }
        }
        if (IsTargetAlive(PTarget)) {
            if (AIAction_LookAtThing(ACTION_REPEAT_UNTIL_FINISHED, PTarget, 1, 0.013888889f) != AI_ACTION_TERMINATE_PROCESS) {
                if (IS_THING_ALIVE(PTarget)) {
                    CThingAICreature& creature = GetCreature();
                    EAIActionReturn result = AIAction_CombatPerformActionAndWait(CCreatureAction_SummonerLightningOrbInto(creature, *PTarget), false);
                    if (result == AI_ACTION_TERMINATE_PROCESS) {
                        Terminate();
                        return;
                    }
                }
                while (GetCreature().IsPerformingAnyAction()) {
                    if (AIAction_DoNothing() == AI_ACTION_TERMINATE_PROCESS) {
                        Terminate();
                        return;
                    }
                }
                EAIActionReturn result = AIAction_CombatPerformActionAndWait(CCreatureAction_SummonerLightningIdle(GetCreature()), false);
                if (result != AI_ACTION_TERMINATE_PROCESS) {
                    float delay = PDef->LightningSecondsToWaitBeforeReuse;
                    CWorld* world = &GetWorld();
                    long fps = CMainGameComponent::GetConstantFPS();
                    NextFrameForPreemptiveUse = (long)((float)world->GetFrame() + (float)fps * delay);
                }
            }
        }
    }
    Terminate();
}
