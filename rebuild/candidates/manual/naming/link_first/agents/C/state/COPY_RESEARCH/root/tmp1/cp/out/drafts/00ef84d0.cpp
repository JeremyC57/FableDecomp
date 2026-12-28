// NScript::CPersonalScript_EmptyScript::CFollower::Main() -- Levers: inline CScriptThing model (CBaseClass + CCountedPointer, plain-inline dtor); the CAnd filter comes from an inline by-value `And(a, b)` factory (the argument address is re-taken, `lea eax,[esp+48h]`); VC7.1's per-site frequency rule (docs/pipeline/INLINE_DEPTH_REVISIT.md) keeps every ~CScriptThing after the scripted-object declaration out of line (merged with the scripted-object dtor tail), leaving the single inline expansion at the early terminate return.
// Leaf: ?Main@CFollower@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// CCham::Main() -- Cham's second entity script: filter on Me and the "Leader" marker, take Me under scripted control (priority 4), then run the scripted movement towards the leader until it finishes
// Identity (naming wave 11): ?Main@CFollower@CPersonalScript_EmptyScript@NScript@@EAEXXZ (Ego_r.pdb / FableWin.pdb name lists); retail vtable 0x012F646C slot 1 is stored by the factory 0x00EF4130 registered as "Follower"
// Naming wave 35: identity reg 00ef020a "Follower" in 00ef0090; Alloc 00ef4130; vtable 012f646c slot 1; PDB ?Main@CFollower@CPersonalScript_EmptyScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); replaces CCham::Main: current name also held by 00ef3aa0,00f14770; CCham::Main is at 00f14770 (its own vtable slot) (wave3/labels_alloc.tsv); PDB ?Main@CFollower@CPersonalScript_EmptyScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was already this symbol, with a bare `// Leaf:` line and the old file name; this source now defines the PDB member (class model unchanged); same bytes.
// Name fix (agentNF24, land1011de): the local NScript::CPredicateBase / CFilterBase / CIsThing / CAnd stand-ins replaced by the shared
//   engine/CPredicateBase.h, CIsThingConscious.h and CPredicate_And.h: 0x012C2FF4 binds ??_7CPredicateBase@NScript@@6B@ (was ??_7CFilterBase@@6B@),
//   0x012C2FE8 ??_7CIsThingConscious@NScript@@6B@ (was ??_7CIsThing@@6B@), 0x00EF7AB0 ??1CIsThingConscious@NScript@@UAE@XZ, 0x012F687C / 0x00EF8740
//   the CPredicate_And<CIsThingConscious,CIsThingConscious> vtable / ctor; the by-value And(a, b) factory is NScript::operator&&.
// Unit: COpinionMan::Main 0x00EF7800 and CFollower::Main 0x00EF84D0 in the order of Fable.exe behind the file of 0x00E20600; also 0x00EF7AB0 0x00EF7B10 0x00EF7B50 0x00EF7B90 0x00EF8700 0x00EF8740 0x00EF8780.
#include "../src/compiled/00/e2/NScriptCQREscortTraderScriptCTraderToEscort_Main_00e20600.cpp"
#include "engine/CIsThingConscious.h"
inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingConscious::~CIsThingConscious() { }
// Fidelity: scaffolding, not retail: in Fable.exe's object CGlobal_TeleportToHeroGuildScript::Main 0x00CDD6B0 uses this predicate long before the two Mains below; here this helper does.
namespace {
NScript::CPredicateBase* CreateConsciousPredicate(const CScriptThing& thing) { return new NScript::CIsThingConscious(thing); }
}
#define FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES
#define FABLE_RETAIL_OPINION_MAN_PASS33
#include "engine/CEmptyData.h"
#include "engine/CPersonalScript_EmptyScript.h"

// Fable.exe expands the constructor in Alloc; the header only declares it.
inline NScript::CPersonalScript_EmptyScript::CFollower::CFollower(CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(parent.Game, me), ParentClass(parent), PMasterData((CEmptyData*)data) { }
// Lines (jonathan_test_scripts.hpp): an inline function of the class.
inline void NScript::CPersonalScript_EmptyScript::CFollower::Main()
{
    TRetVoid _Fail_Val;
    CScriptThing leader = Game.GetThingWithScriptName("Leader");
    SetPredicate(CIsThingConscious(Me) && CIsThingConscious(leader));
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    CScriptGameResourceObjectScriptedThingBase scripted;
    if (scripted.IsValid())
        scripted.Release();
    while (!Game.StartScriptingEntity(Me, scripted, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    scripted.FollowThing(leader, 1.0f, true);
    while (scripted.IsPerformingScriptTask()) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
}

// Fidelity: scaffolding, not retail: these helpers name the factories, so that the compiler writes both class tables and both Mains, in the order of Fable.exe.
namespace {
typedef NScript::CPersonalScript_EmptyScript EmptyScript;
CEntityScriptBase* CreateOpinionMan(EmptyScript& parent, CScriptDataBase* data, const CScriptThing& me) { return new EmptyScript::COpinionMan(parent, data, me); }
CEntityScriptBase* CreateFollower(EmptyScript& parent, CScriptDataBase* data, const CScriptThing& me) { return new EmptyScript::CFollower(parent, data, me); }
}
