// NScript::CQ_MinionCampScript::CFadeinSummoner::Main() -- a Minion Camp summoner that fades in: take scripted control, make Me an inert neutral prop with an altar effect, wait for mission stage 2, then while the stage is 2 or 3: become the hero's ally when he hits Me, keep fading (PhaseMe), re-create the altar effect when it died, and every 20-25 seconds play one of two special idles before going back to breathing; afterwards remove the effect and idle unscripted until the thread ends
// Leaf: ?Main@CFadeinSummoner@CQ_MinionCampScript@NScript@@EAEXXZ
// Inline-budget: #pragma inline_depth(1) round the constructor and (0) round the destructor of the filter CIsThingAlive -- retail calls 0x004ABE90 and 0x004AA840 there and expands the copy at the by-value call; plain inline and /d2inlT20 to 145, /d2inlS5 to 25 do not split them so.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Revisit: inline-depth -- byte-exact, but reached with #pragma inline_depth regions retail most likely never wrote; redo pragma-free once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D9F6C0, 1720 bytes (+ int3 padding), plain `ret`; entity-script vtable slot 1 (Main).
// Callees: CScriptThing copy 0x004ABE90 / dtor 0x004AA840 / operator= 0x008AB980, RegisterFilter 0x00F35B10,
//   IsActiveThreadTerminating 0x00F35B30, CBaseIntelligentPointer ctor 0x0099A380, scripted-thing handle IsValid 0x00CD23B9 /
//   Release 0x00CD2770 / PlayAnimation 0x007E73D0 / PlayLoopingAnimation 0x007E73F0 / ClearAllActionsIncludingLoopingAnimations
//   0x007E7410 / dtor 0x007E74D0, CTimer ctor 0x00CD4450 / dtor 0x00CD4470, CFadeinSummoner::PhaseMe 0x00D9FD80, rand 0x00BFEB16,
//   CCharString 0x0099EBF0 / 0x0099EAE0; GameCalls slots 7, 8, 70, 87-90 (timers through pDSTGame 0x0143E8F8),
//   100 CreateEffect, 108 RemoveThing, 352, 469, 515-517, 526, 599, 601, 745, 844; CScriptThing slots 6, 21, 41, 42, 75 (IsAlive).
//   Global bool 0x01375748 (animation default).
// Layout: Ego_r.pdb CFadeinSummoner (40 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14 (CQ_MinionCampScript:
//   CurrentStage PDB +0x88 = retail +0x74, the usual 0x14 quest-script shift), PMasterData +0x18, MyAlpha +0x1c, AlphaGradient
//   +0x20, AlphaMax +0x24 (used by PhaseMe). CScriptThing copy is expanded inline at the by-value SetIsPushableByHero argument.
// Naming wave 35: identity reg 00d9e7e5 "FadeinSummoner" in 00d9e5e0; Alloc 00d9f5b0; vtable 012d6dc8 slot 1; PDB ?Main@CFadeinSummoner@CQ_MinionCampScript@NScript@@; refs=1; was under-qualified CFadeinSummoner::Main (wave3/labels_alloc.tsv); PDB ?Main@CFadeinSummoner@CQ_MinionCampScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CFadeinSummoner@@QAEXXZ`; this source now defines the PDB member (outer stand-in CQ_MinionCampScript moved into NScript); same bytes. Also: global 0x01375748 respelled NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations.
// Model (2026-12-22, kit B_DELDTOR_3): CScriptThing is the shared engine/CScriptThing.h with all 79 slots of the table 0x01238C8C (was a local model with 77 slots under made-up names). The local NScript::CIsThingAlive has the three slots of 0x012C32F0.
// Model (2026-12-23, kit B_CTIMER_1): the constructor and the destructor of engine/CTimer.h are `inline`, as in the units of the homes 0x00CD4450 and 0x00CD4470 (was a strong definition here); same bytes.
#include "fable_compiler.h"
namespace NScript { class CPredicateBase; }
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                    // 0x0099EAE0
};
void operator delete(void* p);                          // 0x00BFE9BC (MSVCR71)
#include "engine/CCountedPointer.h"
#include "engine/CBaseClass.h"                          // vtable 0x01231710; ~CBaseClass 0x0099A2E0 (was a row-local struct CBase)
#include "engine/C3DVector.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"                        // vtable 0x01238C8C (was a row-local model with 77 slots under made-up names)
inline CScriptThing::~CScriptThing() { }                // 0x004AA840, expanded in the deleting destructor 0x004AB170
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }   // 0x004ABE90, expanded at by-value call sites
inline bool CScriptThing::IsDead() const { return !IsAlive(); }   // 0x004AA890, expanded here
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"                       // : CBaseClass, vtable 0x0129A7D8 (~ slot 0, Validate slot 1)
#include "engine/CScriptGameResourceObjectBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
enum ETextGroupSelectionMethod { TEXT_GROUP_SELECTION_RANDOM };
namespace NScript {
class __declspec(novtable) CPredicateBase                // class table 0x012C2FF4; no unit of its own stores it here
{
public:
    virtual bool operator()() const = 0;                // slot 0
    virtual CPredicateBase* Clone() const = 0;          // slot 1
};
}
namespace NScript {
class CIsThingAlive : public NScript::CPredicateBase { public:                                  // vtable 0x012C32F0
    CScriptThing m_thing;                               // +0x04 (copied and destroyed out of line)
    CIsThingAlive(const CScriptThing& thing);
    virtual bool operator()() const;                    // slot 0  0x00CDF120
    virtual CPredicateBase* Clone() const;              // slot 1  0x00CDF130
    virtual ~CIsThingAlive();
};
}
using NScript::CIsThingAlive;
// The filter's constructor is inlined into Main, but its CScriptThing copy stays an out-of-line call (0x004ABE90) while
// the by-value SetIsPushableByHero argument expands the same copy constructor inline.
#pragma inline_depth(1)
inline CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : m_thing(thing) { }
#pragma inline_depth(0)
inline CIsThingAlive::~CIsThingAlive() { }                                    // the destructor 0x004AA840 is called here
#pragma inline_depth()
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#include "engine/CGameScriptInterface.h"
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8 ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A (ESTABLISHED_SPELLINGS: the SetDSTGame writer)
// CTimer: the retail model from engine/CTimer.h (Ego_r.pdb CTimer {long TimerIndex}, 0x4; the setter is the retail
//   operator=(long), Ego_r 0x00CCE720). Bodies the row expands inline follow the include.
#include "engine/CTimer.h"
FABLE_FORCEINLINE CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
FABLE_FORCEINLINE long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
#pragma auto_inline(off)
inline CTimer::CTimer() { TimerIndex = pDSTGame->RegisterTimer(); }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
#pragma auto_inline(on)
extern "C" int __cdecl rand(void);                    // 0x00BFEB16
namespace NGlobalConsole { extern bool GDefaultToUsingPhysicsInCutsceneAnimations; }   // 0x01375748 (established spelling; naming wave 35: was g_bScriptAnimationFlag)
namespace NScript {
class CQ_MinionCampScript {
public:
    unsigned char _pad[0x74];
    long CurrentStage;                                  // +0x74 (PDB +0x88, MissionStage)
public:
    class CFadeinSummoner;           // the entity class below (naming wave 35)
};
}
using NScript::CQ_MinionCampScript;
class CEntityScriptBase { public:
    virtual void e00();
    CGameScriptInterface* Game;                         // +0x04
    CScriptThing          Me;                           // +0x08
    bool IsActiveThreadTerminating() const;             // 0x00F35B30
public:
    void SetPredicate(const NScript::CPredicateBase&);   // 0x00F35B10
};
namespace NScript {
class CQ_MinionCampScript::CFadeinSummoner : public CEntityScriptBase {
public:
    CQ_MinionCampScript* ParentClass;                   // +0x14
    void*                PMasterData;                   // +0x18
    float                MyAlpha;                       // +0x1c
    float                AlphaGradient;                 // +0x20
    bool                 AlphaMax;                      // +0x24
    void PhaseMe();                                     // 0x00D9FD80
private:
    virtual void Main();                          // PDB ?Main@CFadeinSummoner@CQ_MinionCampScript@NScript@@EAEXXZ
};
}

void NScript::CQ_MinionCampScript::CFadeinSummoner::Main()
{
    {
        CIsThingAlive filter(Me);
        SetPredicate(filter);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    CScriptGameResourceObjectScriptedThingBase summoner;
    if (summoner.IsValid())
        summoner.Release();
    while (!Game->StartScriptingEntity(Me, summoner, (EScriptAIPriority)4)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->SetIsPushableByHero(Me, false);
    Game->SetIsThingForcePushable(Me, false);
    Game->EntitySetAsRespondToHit(Me, false);
    Game->EntitySetAsDamageable(Me, false);
    Game->MiniMapRemoveMarker(Me);
    Game->EntitySetTargetable(Me, false);
    Game->EntitySetInFaction(Me, "FACTION_NEUTRAL");
    Game->EntitySetAsKillable(Me, false, false);
    Game->EntitySetAsToAddToComboMultiplierWhenHit(Me, false);
    CScriptThing effect = Game->CreateEffect("SUMMONER_ALTER_ACTIVE", Me.GetPos(), "", 0.0f, false, false);
    while (ParentClass->CurrentStage != 2) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    summoner.PlayLoopingAnimation("BREATHE_IDLE", -1, false, false, false, true, NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false);
    CTimer idleTimer;
    idleTimer = 25;
    CTimer effectTimer;
    effectTimer = 12;
    CTimer specialTimer;
    bool playingSpecial = false;
    while (ParentClass->CurrentStage == 2 || ParentClass->CurrentStage == 3) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
        if (Me.MsgIsHitBy("SCRIPT_NAME_HERO")
            || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO")
                && !Me.MsgIsHitBySpecialAbilityFrom((EHeroAbility)14, "SCRIPT_NAME_HERO"))) {
            if (IsActiveThreadTerminating())
                return;
            Game->EntitySetThingAsAllyOfThing(Me, Game->GetHero());
            Game->EntitySetThingAsAllyOfThing(Game->GetHero(), Me);
        }
        PhaseMe();
        if (effectTimer.GetTime() == 0 && effect.IsDead()) {
            if (IsActiveThreadTerminating())
                return;
            effect = Game->CreateEffect("SUMMONER_ALTAR_ACTIVE", Me.GetPos(), "", 0.0f, false, false);
            effectTimer = 8;
        }
        if (idleTimer.GetTime() == 0) {
            if (IsActiveThreadTerminating())
                return;
            summoner.ClearAllActionsIncludingLoopingAnimations();
            if (rand() % 2 == 0) {
                if (IsActiveThreadTerminating())
                    return;
                summoner.PlayAnimation("MC_SPECIAL_IDLE_1", false, true, false, false, NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false);
            } else {
                if (IsActiveThreadTerminating())
                    return;
                summoner.PlayAnimation("MC_SPECIAL_IDLE_2", false, true, false, false, NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false);
            }
            idleTimer = 20;
            playingSpecial = true;
            specialTimer = 4;
        }
        if (playingSpecial && specialTimer.GetTime() == 0) {
            if (IsActiveThreadTerminating())
                return;
            summoner.PlayLoopingAnimation("BREATHE_IDLE", -1, false, false, false, true, NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false);
            playingSpecial = false;
        }
    }
    if (IsActiveThreadTerminating())
        return;
    Game->RemoveThing(effect, false, true);
    if (summoner.IsValid())
        summoner.Release();
    for (;;) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
}