// NScript::CV_HeroDuelScript::CSpectator::Main() -- hero-duel spectator: put Me in limbo until the duel is set up, take Me under scripted control, wait for the duel start, then until the duel ends: play a random cheer animation whenever Me is idle, shout a random cheering line (from the last five once the hero has been jeered) whenever the cheer timer runs out, alternately facing the hero and Thunder, and count the hero's hits on Me -- the third hit turns the crowd to jeering
// Leaf: ?Main@CSpectator@CV_HeroDuelScript@NScript@@EAEXXZ
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E998F0, 2019 bytes (+ int3 padding), plain `ret`; entity-script vtable slot 1 (Main).
// Literals "Thunder" 0x012ED164, "SCRIPT_CHEER_1/2/3" 0x01292930 / 0x01292910 / 0x01292920, "TEXT_QST_044_HERO_DUEL_CHEERING_10..100"
//   0x012ED34C..0x012ED208, "TEXT_QST_044_HERO_DUEL_JEERING_10" 0x012ED1E4, "SCRIPT_NAME_HERO" 0x0125D1C8.
// Callees: CScriptThing copy 0x004ABE90 / dtor 0x004AA840, ~CIsThingAlive 0x00E241B0, RegisterFilter 0x00F35B10, IsActiveThreadTerminating
//   0x00F35B30, CBaseIntelligentPointer ctor 0x0099A380, handle IsValid 0x00CD23B9 / Release 0x00CD2770 / PlayAnimation 0x007E73D0 /
//   IsPerformingScriptTask 0x007E7450 / dtor 0x007E74D0, CTimer ctor 0x00CD4450 / dtor 0x00CD4470, rand 0x00BFEB16, the eh vector
//   destructor iterator 0x00401400 (the ten cheering lines); GameCalls slots 7, 8, 70, 72, 87-90 timers (pDSTGame
//   0x0143E8F8), 364 AddNewConversation, 366 AddLineToConversation, 453 EntitySetInLimbo, 475 EntitySetFacingAngleTowardsThing.
// Layout: CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14 (duel quest: set-up +0x4b, started +0x4c, cheer due +0x50,
//   jeering +0x51, duel over +0x52, spectators released +0x53, hero hit count +0x54), PMasterData +0x18, facing-hero toggle +0x1c.
// Naming wave 35: identity reg 00e988a0 "Spectator" in 00e987c0; Alloc 00e997e0; vtable 012ed1c8 slot 1; PDB ?Main@CSpectator@CV_HeroDuelScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CSpectator::Main (wave3/labels_alloc.tsv); PDB ?Main@CSpectator@CV_HeroDuelScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CSpectator@@QAEXXZ`; this source now defines the PDB member (class model unchanged); same bytes. Also: global 0x01375748 respelled NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations.
// Model: the local classes are replaced by the shared headers. The members of the parent have the names of Ego_r.pdb: GotToExecutionTree +0x4b, DuelStarted, OkToCheer +0x50, SupportThunder +0x51,
//   StopSupportersCheering +0x52, SaidSurprisedLine +0x53, TimesHitSpectators +0x54; the own one is FacingThunder +0x1c. No inline control is needed.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/NScript_CV_HeroDuelScript.h"
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8
#include "engine/CTimer.h"
FABLE_FORCEINLINE CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
FABLE_FORCEINLINE long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
namespace NGlobalConsole { extern bool GDefaultToUsingPhysicsInCutsceneAnimations; }   // 0x01375748
extern "C" int __cdecl rand();                         // 0x00BFEB16 (MSVCR71)
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/EHeroAbility.h"
inline CScriptThing::~CScriptThing() { }
namespace NScript {
// Ego_r.pdb CV_HeroDuelScript::CSpectator; the overrides are those of the entity table 0x012ED1C8.
class CV_HeroDuelScript::CSpectator : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_HeroDuelScript&, CScriptDataBase*, const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;        // 0x00E99880
protected:
    CV_HeroDuelScript& ParentClass;                      // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                 // +0x18
private:
    virtual void Init();                                 // 0x00E99890
    virtual void OnPredicateFail();                      // 0x00E998C0
    bool FacingThunder;                                  // +0x1c
    virtual void Main();                                 // 0x00E998F0
};
}

inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
// Fidelity: scaffolding, not retail. In Fable.exe's object other scripts used the handle before this Main; here this helper does.
namespace {
void UseScriptedThingHandle() { CScriptGameResourceObjectScriptedThingBase handle; }
}
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingAlive(thing); }
}
// Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
inline void NScript::CV_HeroDuelScript::CSpectator::Main()
{
    {
        NScript::CIsThingAlive filter(Me);
        SetPredicate(filter);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    if (!ParentClass.GotToExecutionTree) {
        if (IsActiveThreadTerminating())
            return;
        Game->EntitySetInLimbo(Me, true, false);
    }
    CScriptGameResourceObjectScriptedThingBase face;
    if (face.IsValid())
        face.Release();
    while (!Game->StartScriptingEntity(Me, face, (EScriptAIPriority)3)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    while (!ParentClass.GotToExecutionTree) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->EntitySetInLimbo(Me, false, true);
    if (face.IsValid())
        face.Release();
    while (!Game->StartScriptingEntity(Me, face, (EScriptAIPriority)4)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    while (!ParentClass.DuelStarted) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    CTimer cheerTimer;
    cheerTimer = rand() % 60 + 2;
    Game->EntitySetFacingAngleTowardsThing(Me, Game->GetThingWithScriptName("Thunder"), true);
    while (!ParentClass.StopSupportersCheering) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
        if (cheerTimer.GetTime() <= 0) {
            if (IsActiveThreadTerminating())
                return;
            ParentClass.OkToCheer = true;
        }
        while (face.IsPerformingScriptTask()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        switch (rand() % 3) {
        case 0:
            face.PlayAnimation("SCRIPT_CHEER_1", false, false, false, true, NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false);
            break;
        case 1:
            face.PlayAnimation("SCRIPT_CHEER_2", false, false, false, true, NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false);
            break;
        case 2:
            face.PlayAnimation("SCRIPT_CHEER_3", false, false, false, true, NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false);
            break;
        default:
            face.PlayAnimation("SCRIPT_CHEER_1", false, false, false, true, NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false);
            break;
        }
        if (ParentClass.OkToCheer) {
            if (IsActiveThreadTerminating())
                return;
            ParentClass.OkToCheer = false;
            CCharString lines[10] = {
                "TEXT_QST_044_HERO_DUEL_CHEERING_10", "TEXT_QST_044_HERO_DUEL_CHEERING_20",
                "TEXT_QST_044_HERO_DUEL_CHEERING_30", "TEXT_QST_044_HERO_DUEL_CHEERING_40",
                "TEXT_QST_044_HERO_DUEL_CHEERING_50", "TEXT_QST_044_HERO_DUEL_CHEERING_60",
                "TEXT_QST_044_HERO_DUEL_CHEERING_70", "TEXT_QST_044_HERO_DUEL_CHEERING_80",
                "TEXT_QST_044_HERO_DUEL_CHEERING_90", "TEXT_QST_044_HERO_DUEL_CHEERING_100"
            };
            long line;
            if (ParentClass.SupportThunder) {
                if (IsActiveThreadTerminating())
                    return;
                line = rand() % 5 + 5;
            } else {
                if (IsActiveThreadTerminating())
                    return;
                line = rand() % 10;
            }
            long conversation = Game->AddNewConversation(Me, false, false);
            Game->AddLineToConversation(conversation, lines[line], false, Me, Game->GetHero());
            if (FacingThunder) {
                if (IsActiveThreadTerminating())
                    return;
                Game->EntitySetFacingAngleTowardsThing(Me, Game->GetHero(), true);
                FacingThunder = false;
            } else {
                if (IsActiveThreadTerminating())
                    return;
                Game->EntitySetFacingAngleTowardsThing(Me, Game->GetThingWithScriptName("Thunder"), true);
                FacingThunder = true;
            }
            cheerTimer = rand() % 60 + 2;
        }
        if (!ParentClass.SupportThunder) {
            if (IsActiveThreadTerminating())
                return;
            if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom((EHeroAbility)14, "SCRIPT_NAME_HERO"))) {
                if (IsActiveThreadTerminating())
                    return;
                ++ParentClass.TimesHitSpectators;
                if (ParentClass.TimesHitSpectators >= 3) {
                    if (IsActiveThreadTerminating())
                        return;
                    ParentClass.SupportThunder = true;
                    long conversation = Game->AddNewConversation(Me, false, false);
                    Game->AddLineToConversation(conversation, "TEXT_QST_044_HERO_DUEL_JEERING_10", false, Me, Game->GetHero());
                }
            }
        }
    }
    if (IsActiveThreadTerminating())
        return;
    if (!ParentClass.SaidSurprisedLine) {
        if (IsActiveThreadTerminating())
            return;
        ParentClass.SaidSurprisedLine = true;
    }
}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CV_HeroDuelScript::CSpectator& other) { return new NScript::CV_HeroDuelScript::CSpectator(other); }
}
