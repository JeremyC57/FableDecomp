// CAIStateGroup_KrakenAttack::Update() -- the kraken boss fight loop: wait for the kraken to be triggered, then rise when every tentacle has been hit, pose and strike until the head is hit or idle too long, roar and high-attack after the low strikes run out, and sink back under water when told
// Leaf: ?Update@CAIStateGroup_KrakenAttack@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00924C70, 1152 bytes (+ the 4-entry jump table 0x009250E0), protected virtual, plain ret, frame 0x584.
// Identity (proven): Ego_r.pdb / FableWin.pdb ?Update@CAIStateGroup_KrakenAttack@@MAEXXZ; RTTI .?AVCAIStateGroup_KrakenAttack@@ : CAIStateGroupBase;
//   the TU's out-of-line action ctors follow it (0x00925330 RiseUp, 0x00925440 LowPoseInto, 0x00925700 HighAttackInto, 0x009258A0 RoarInto).
// Callees: CVectorMap::LowerBound 0x0040F020 (GetTC<TCI_KRAKEN 0xE2> / <TCI_BOSS 0xAD>, expanded), CAIStateGroupBase::AIAction_DoNothing
//   0x0097E200 / Terminate 0x008FCF40 / GetWorld 0x008FCFC0 / IsStopping 0x008FD010 / AIAction_PerformActionAndWait 0x0097DB70 /
//   AIAction_CombatPerformActionAndWait 0x0097DA40, CTCBoss::SetNextBossPhase(long, bool) 0x007AEDA0, CTCKraken::HaveAllTentaclesBeenHit
//   0x007FB240 / SetMode 0x007FC730 / HeadReadyToStrike 0x007FB120 (IS_THING_ALIVE(PTarget); NF404: Ego_r.pdb + FableWin.pdb ?HeadReadyToStrike@CTCKraken@@QAE_NXZ, was the descriptive IsTargetAlive), CWorld::GetFrame 0x0049D870, _ftol
//   0x00BFEA70, CBaseIntelligentPointer::GetPItem 0x00A01B50, ~CCombatActionBase 0x0062E900, CCombatActionBase(CThingCreatureBase&, long,
//   const CSoundPair&) 0x00858030 / SetCombatAnimation 0x008574D0 (the inline KrakenReturnToWater ctor, vtable 0x012906F4), CCharString
//   0x0099EBF0 / ~ 0x0099EAE0, the brain's virtual slot 2 (CSuspendableProcessMicrothread::SuspendSuspendableProcess).
// Layout: CTCKraken = the landed SetMode 0x007FC730 model (Ego_r members at STLport sizes: PKrakenDef +0xC, PTarget +0x20, HeadTrackTarget
//   +0x51, HeadHasBeenHit +0x52, ReturnHeadToWater +0x5C, Phase +0x60); CKrakenDef (Ego_r = retail) HeadRiseDelay +0x30, HeadIdleTime +0x34,
//   LowStrikesBeforeHigh +0x38; CThingAICreature::ImmuneToAttack = bit 6 of +0x1C8; CThingPhysical::Health +0xB4. The two statics
//   0x013BB68D / 0x013BB68E are referenced only here (function-local; the registration body is compiled out in retail).
// Shape: `phase = 2` written before SetMode (else VC7.1 cross-jumps it with case 1's `phase = 2; break;`), `phase = 1` before the
//   startHealth store, and `first = false` before `phase = 0` (VC7.1 then stores the known-zero bl, `mov [esp+13h],bl`).
// Actions: the classes of the file's anonymous namespace (ai_state_group_kraken_attack.obj, ?A0xe2035276 in Ego_r, FableWin and Ego_d.pdb); their functions are the unit included below.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_COMBATPERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#include "../src/compiled/00/92/CCreatureActionKrakenLowAttackInto_OnAnimationLoaded_00923cd0.cpp"
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CTCBase.h"
#include "engine/CThingPhysical.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/CSuspendableProcessMicrothread.h"

enum EAIActionReturn { AI_ACTION_STOPPING = 1, AI_ACTION_DONE = 2, AI_ACTION_ABORTED = 3, AI_ACTION_RUNNING = 4 };

class CAIStateGroup_KrakenAttack : public CAIStateGroupBase {   // RTTI : CAIStateGroupBase
protected:
    virtual void Update();
};

void CAIStateGroup_KrakenAttack::Update()
{
    CThingAICreature& creature = GetCreature();
    CTCKraken* kraken;
    creature.GetTC(&kraken);
    creature.SetAsImmuneToAttack(true);
    static bool s_DebugRegistered = false;               // 0x013BB68E
    static bool s_DebugSkipPhase = false;                // 0x013BB68D
    if (!s_DebugRegistered)
        s_DebugRegistered = true;
    while (!kraken->IsTriggered()) {
        if (AIAction_DoNothing() == AI_ACTION_STOPPING) {
            Terminate();
            return;
        }
        if (s_DebugSkipPhase) {
            CTCBoss* boss;
            GetCreature().GetTC(&boss);
            boss->SetNextBossPhase(1, false);
            s_DebugSkipPhase = false;
            break;
        }
    }
    long attacksLeft = kraken->GetKrakenDef().LowStrikesBeforeHigh;
    long phase = 0;
    long startFrame = 0;
    float startHealth = 0.0f;
    bool first = true;
    for (;;) {
        switch (phase) {
        case 0:
            if (kraken->HaveAllTentaclesBeenHit()) {
                long end = GetWorld().GetFrame() + (long)(CMainGameComponent::GetConstantFPS() * kraken->GetKrakenDef().HeadRiseDelay);
                while (GetWorld().GetFrame() < end && !IsStopping())
                    reinterpret_cast<CSuspendableProcessMicrothread*>(PBrain)->SuspendSuspendableProcess();   // RTTI CAIBrain : CSuspendableProcessMicrothread@0 (slot 2)
                CThing* target = kraken->GetPTarget();
                if (target && !target->IsDead()) {
                    if (AIAction_PerformActionAndWait(CCreatureAction_KrakenRiseUp(GetCreature(), *kraken->GetPTarget()), false) != AI_ACTION_DONE) {
                        Terminate();
                        return;
                    }
                }
                phase = 2;
                kraken->StartHeadAttackPhase();
                kraken->SetHeadTracking(true);
                startFrame = CWorld::GetFrame();
                startHealth = GetCreature().GetHealth();
            } else {
                AIAction_DoNothing();
            }
            break;
        case 1:
            if (GetCreature().GetHealth() < startHealth
                || CWorld::GetFrame() - startFrame > (long)(CMainGameComponent::GetConstantFPS() * kraken->GetKrakenDef().HeadIdleTime)) {
                phase = 2;
                break;
            }
            if (AIAction_DoNothing() == AI_ACTION_STOPPING) {
                Terminate();
                return;
            }
            break;
        case 2:
            if (kraken->HeadReadyToStrike()) {
                if (!first && attacksLeft <= 0) {
                    if (AIAction_CombatPerformActionAndWait(CCreatureAction_KrakenRoarInto(GetCreature()), false) == AI_ACTION_STOPPING) {
                        Terminate();
                        return;
                    }
                    if (AIAction_CombatPerformActionAndWait(CCreatureAction_KrakenHighAttackInto(GetCreature(), *kraken->GetPTarget()), false) == AI_ACTION_STOPPING) {
                        Terminate();
                        return;
                    }
                    attacksLeft = kraken->GetKrakenDef().LowStrikesBeforeHigh;
                    startFrame = CWorld::GetFrame();
                    phase = 1;
                    startHealth = GetCreature().GetHealth();
                } else {
                    if (AIAction_CombatPerformActionAndWait(CCreatureAction_KrakenLowPoseInto(GetCreature(), *kraken->GetPTarget()), false) == AI_ACTION_STOPPING) {
                        Terminate();
                        return;
                    }
                    if (kraken->GetHeadHasBeenHit()) {
                        attacksLeft = 0;
                        kraken->SetHeadHasBeenHit(false);
                    } else {
                        startFrame = CWorld::GetFrame();
                        phase = 1;
                        startHealth = GetCreature().GetHealth();
                        --attacksLeft;
                    }
                }
                break;
            }
            if (AIAction_DoNothing() == AI_ACTION_STOPPING) {
                Terminate();
                return;
            }
            break;
        case 3:
            if (AIAction_DoNothing() == AI_ACTION_STOPPING) {
                Terminate();
                return;
            }
            break;
        }
        if (kraken->ShouldReturnHeadToWater()) {
            if (AIAction_CombatPerformActionAndWait(CCreatureAction_KrakenReturnToWater(GetCreature()), false) == AI_ACTION_STOPPING) {
                Terminate();
                return;
            }
            first = false;
            phase = 0;
            attacksLeft = 0;
        }
    }
}