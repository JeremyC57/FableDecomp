// NScript::CQ_PrisonEscapeRescueMotherScript::CPrisonEscapeGuard::Main() -- a prison guard during the escape: whenever its alert timer has run out and it sees the hero or is hit by him (any hit except special ability 14), it raises the alarm once (take scripted control, face the hero, play ALARM, blow the race whistle, wait, then sound the bandit alarm on the quest) and shouts one of two "seen criminal" lines (picked at random once), restarting the 30-second timer
// Leaf: ?Main@CPrisonEscapeGuard@CQ_PrisonEscapeRescueMotherScript@NScript@@EAEXXZ
// Flags: /d2inlT65
// Inline-budget: /d2inlT65 -- the exits of the `guard` scope call ~ScriptedThingBase 0x007E74D0 while the class table's ??_G 0x007E7520 expands it, as retail does;
//   the default threshold expands more exits (1207 v 1116 bytes), /d2inlT60 no longer expands ??_G.
// Plan phase 5 (2026-11-05), CScriptThing wave: the local CScriptThing stand-in replaced by the shared engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT (RTTI CScriptThing : CBaseClass, vtable 0x01238C8C, PImp +0x04; ~CScriptThing 0x004AA840 and the copy 0x004ABE90 declared out of line).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Inline-split: exits wrapped individually; retail's construct is unproven
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DD6440, length 1116 bytes (+ int3 padding), plain `ret`.
// Callees: rand 0x00BFEB16, IsActiveThreadTerminating 0x00F35B30, CBaseIntelligentPointer ctor 0x0099A380, scripted-thing
//   handle IsValid 0x00CD23B9 / Release 0x00CD2770 / PlayAnimation 0x007E73D0 / IsPerformingScriptTask 0x007E7450 / dtor
//   0x007E74D0, ~CTimer 0x00CD4470, CCharString 0x0099EBF0 / 0x0099EAE0; pDSTGame 0x0143E8F8 slots 87-90 (the
//   inline CTimer); GameCalls (+0x04) slots 7, 8, 70, 364-366, 376, 475, 632, 690, 692; CScriptThing slots 21/41/42.
// Strings: "SCRIPT_NAME_HERO" 0x0125D1C8, "ALARM" 0x012737BC, "SND_RACEWHISTLE" 0x012DC0F8, "SND_BANDIT_ALARM" 0x012DC0E4,
//   "TEXT_AI_GUARD_SEEN_CRIMINAL" 0x012DC0C8, "TEXT_AI_GUARD_SEEN_CRIMINAL_2" 0x012DC0A8. Global bool 0x01375748.
// Layout: Ego_r.pdb CPrisonEscapeGuard (28 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14
//   (CQ_PrisonEscapeRescueMotherScript, retail = PDB - 0x14: AlarmSounded +0x79), PMasterData +0x18. Entity-script models
//   of the landed CGuardOutsideWoods::Main 0x00D874F0; CTimer of the landed CHobbeLeader::Main 0x00D8FA30.
// Shape: the CTimer destructor (DeregisterTimer) is inline at the exits outside the alarm block's IsPerformingScriptTask
//   wait and out of line (0x00CD4470) from that wait on: plain inline, every terminate check a do-while(0) statement except
//   the two around the StartScriptingEntity wait, and VC7.1's per-site frequency rule gives the split.
// Naming wave 35: identity reg 00dd2eee "PrisonEscapeGuard" in 00dd2ce0; Alloc 00dd6330; vtable 012dc074 slot 1; PDB ?Main@CPrisonEscapeGuard@CQ_PrisonEscapeRescueMotherScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CPrisonEscapeGuard::Main (wave3/labels_alloc.tsv); PDB ?Main@CPrisonEscapeGuard@CQ_PrisonEscapeRescueMotherScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CPrisonEscapeGuard@@QAEXXZ`; this source now defines the PDB member (outer stand-in CQ_PrisonEscapeRescueMotherScript moved into NScript); same bytes. Also: global 0x01375748 respelled NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations.
// Model: shared headers only (CScriptThing, CEntityScriptBase, CGameScriptInterfaceBase, the CBaseObject-family handle with its implicit
//   destructor, CIsThingAlive). The implicit handle destructor makes the class table's ??_G 0x007E7520 and ~ 0x007E74D0 the home's bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/C3DVector.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include <stdlib.h>
#include "engine/fable_script_animation_defaults.h"
#include "engine/EHeroAbility.h"
#include "engine/CTimer.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST = 0, SCRIPT_AI_PRIORITY_LOW = 1, SCRIPT_AI_PRIORITY_MEDIUM = 2, SCRIPT_AI_PRIORITY_HIGH = 3, SCRIPT_AI_PRIORITY_HIGHEST = 4 };
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8
inline CTimer::CTimer() { TimerIndex = pDSTGame->RegisterTimer(); }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
FABLE_FORCEINLINE CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
FABLE_FORCEINLINE long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }

namespace NScript {
class CQ_PrisonEscapeRescueMotherScript {
public:
    unsigned char _pad[0x79];
    bool AlarmSounded;                                  // +0x79 (PDB +0x8d)
public:
    class CPrisonEscapeGuard;        // the entity class below (naming wave 35)
};
}
using NScript::CQ_PrisonEscapeRescueMotherScript;
namespace NScript {
class CQ_PrisonEscapeRescueMotherScript::CPrisonEscapeGuard : public CEntityScriptBase {
public:
    virtual CScriptBase* GetParentScript() const;
    CQ_PrisonEscapeRescueMotherScript* ParentClass;     // +0x14
    void* PMasterData;                                  // +0x18
private:
    virtual void Main();                          // PDB ?Main@CPrisonEscapeGuard@CQ_PrisonEscapeRescueMotherScript@NScript@@EAEXXZ
};
}
void NScript::CQ_PrisonEscapeRescueMotherScript::CPrisonEscapeGuard::Main()
{
    long line = rand() % 2 + 1;
    CTimer timer;
    while (!IsActiveThreadTerminating()) {
        if (timer.GetTime() == 0
            && (Game->CanThingBe_Seen_ByOtherThing(Game->GetHero(), Me) || Me.MsgIsHitBy("SCRIPT_NAME_HERO")
                || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO")))) {
            do { if (IsActiveThreadTerminating()) return; } while (0);
            if (!ParentClass->AlarmSounded) {
                do { if (IsActiveThreadTerminating()) return; } while (0);
                CScriptGameResourceObjectScriptedThingBase guard;
                if (guard.IsValid())
                    guard.Release();
                while (!Game->StartScriptingEntity(Me, guard, SCRIPT_AI_PRIORITY_HIGHEST)) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return;
                }
                if (IsActiveThreadTerminating())
                    return;
                Game->EntitySetFacingAngleTowardsThing(Me, Game->GetHero(), false);
                guard.PlayAnimation("ALARM", false, false, false, true, NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false);
                Game->Pause(2.5f);
                Game->PlaySoundOnThing(Me, "SND_RACEWHISTLE");
                while (guard.IsPerformingScriptTask()) {
                    Game->NewScriptFrame();
                    do { if (IsActiveThreadTerminating()) return; } while (0);
                }
                do { if (IsActiveThreadTerminating()) return; } while (0);
                if (!ParentClass->AlarmSounded) {
                    do { if (IsActiveThreadTerminating()) return; } while (0);
                    ParentClass->AlarmSounded = true;
                    Game->Play2DSound("SND_BANDIT_ALARM");
                }
            }
            timer = 30;
            long conversation = Game->AddNewConversation(Me, false, false);
            Game->AddPersonToConversation(conversation, Game->GetHero());
            if (line == 1) {
                do { if (IsActiveThreadTerminating()) return; } while (0);
                Game->AddLineToConversation(conversation, "TEXT_AI_GUARD_SEEN_CRIMINAL", false, Me, Game->GetHero());
            } else {
                do { if (IsActiveThreadTerminating()) return; } while (0);
                Game->AddLineToConversation(conversation, "TEXT_AI_GUARD_SEEN_CRIMINAL_2", false, Me, Game->GetHero());
            }
        }
        Game->NewScriptFrame();
    }
}
