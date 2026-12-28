// NScript::CV_MurderTwistFinalScript::CMurderTwistAssassinGuard::Main() -- the assassin guard's entity thread: predicate "guard alive",
//   take scripting control at the highest AI priority, then (by the assassin's trust in the hero) ask the hero to talk to the assassin until
//   the assassin state leaves 0 / 1, say thank you while it is 3, attack the hero when it is 2, then idle; every wait polls thread termination
// Leaf: ?Main@CMurderTwistAssassinGuard@CV_MurderTwistFinalScript@NScript@@EAEXXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EB55D0, 370 bytes, thiscall. Identity (two sources): Ego_r.pdb and FableWin.pdb PUBLIC32
//   ?Main@CMurderTwistAssassinGuard@CV_MurderTwistFinalScript@NScript@@EAEXXZ; vftable 0x012F036C slot 1.
// Callees: DoAskingHeroToTalkToAssassin 0x00EB5750, DoSayingThankYouToHero 0x00EB5D50, AttackHero 0x00EB6200 (landed), the parent's
//   DoesAssassinTrustHero 0x00EB03A0, ~CIsThingAlive 0x00E241B0, CEntityScriptBase::SetPredicate 0x00F35B10 and
//   IsActiveThreadTerminating 0x00F35B30.
// Inferred: the unread entry word and its store at 0x00EB55DF are the folded conditional-temporary flag of a dead conditional that builds a
//   CIsThingAlive (no code runs for it). Without it the body is 362 / 370 bytes and Me takes another register; the exact unexecuted
//   expression is unknown. Both live trust arms, their call sites and the local trusts_hero are visible in FableWin's record of Main.
// Text: Codex pass 32 unit (pending/2026-12-11_codex_pass32_return/t1b/00eb55d0), read as text; no scaffolding helper, no pragma.
// Pick-any: the object's ??_GCIsThingAlive@NScript@@UAEPAXI@Z copy (30 bytes, calls ~CIsThingAlive 0x00E241B0; stored in the row's
//   CIsThingAlive vftable, retail slot 2 = 0x00CDF160, 45 bytes) differs from retail and is identical (bytes, relocations, selection) to the
//   copies landed 0x00EBE620, 0x00E70460 and 0x00EED6B0 emit (2026-11-24 decision; T3 0x00CDF160 line). The three copy-EQ texts measured
//   (the header's bandit-owner forced destructor, a plain inline ~CIsThingAlive, a forced one) give the 45-byte copy but move Main to 378 bytes.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_MURDER_ASSASSIN_GUARD_PASS26
#define FABLE_RETAIL_MURDER_ASSASSIN_GUARD_MAIN_PASS32
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_CMURDERTWISTASSASSINGUARD_OVERRIDES
#define FABLE_RETAIL_CV_MURDERTWISTFINALSCRIPT_CMURDERTWISTASSASSINGUARD_CTOR
// Declared only: Alloc 0x00EB5450 calls the handle's constructor 0x007E72A0.
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#include "engine/CV_MurderTwistFinalScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/EScriptAIPriority.h"
#include "engine/TRetVoid.h"
inline CScriptThing::~CScriptThing() { }   // 0x004AA840

inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingAlive(thing); }
}
// Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
inline void NScript::CV_MurderTwistFinalScript::CMurderTwistAssassinGuard::Main()
{
    TRetVoid _Fail_Val;
    true ? (void)0 : (void)CIsThingAlive(Me);
    {
        CIsThingAlive predicate(Me);
        SetPredicate(predicate);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    if (MyEntityHandle.IsValid()) MyEntityHandle.Release();
    while (!Game.StartScriptingEntity(Me, MyEntityHandle, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    bool trusts_hero = ParentClass.DoesAssassinTrustHero();
    while (ParentClass.AssassinState == ASSASSIN_STATE_0 || ParentClass.AssassinState == ASSASSIN_STATE_1) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (trusts_hero) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            DoAskingHeroToTalkToAssassin();
        } else {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            DoAskingHeroToTalkToAssassin();
        }
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    while (ParentClass.AssassinState == ASSASSIN_STATE_3) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        DoSayingThankYouToHero();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    if (ParentClass.AssassinState == ASSASSIN_STATE_2) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        AttackHero();
    }
    while (true) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
}

void* __cdecl operator new(unsigned int size);
// The constructor and Alloc 0x00EB5450 are inline as FableWin.pdb has them; Alloc stores the class table, and with it Main is written.
inline NScript::CV_MurderTwistFinalScript::CMurderTwistAssassinGuard::CMurderTwistAssassinGuard(CV_MurderTwistFinalScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(*parent.Game, me), ParentClass(parent)
{
    PMasterData = (CQ_SunnyvaleMasterData*)data;
}
inline CCountedPointer<CEntityScriptBase> FABLE_FASTCALL NScript::CV_MurderTwistFinalScript::CMurderTwistAssassinGuard::Alloc(CV_MurderTwistFinalScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return CCountedPointer<CEntityScriptBase>(new CMurderTwistAssassinGuard(parent, data, me));
}

// Fidelity: scaffolding, not retail. In retail the script's RegisterMain takes the address of Alloc; here this helper does.
namespace {
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *EntityFactory)(NScript::CV_MurderTwistFinalScript&, CScriptDataBase*, const CScriptThing&);
EntityFactory ReferenceEntity() { return &NScript::CV_MurderTwistFinalScript::CMurderTwistAssassinGuard::Alloc; }
}

