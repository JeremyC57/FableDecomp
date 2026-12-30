// NScript::CPersonalScript_EmptyScript::CFollower::Main() -- runs only while Me and the thing "Leader" are conscious: takes Me under scripted control and follows the leader until the task ends
// Leaf: ?Main@CFollower@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EF84D0; slot 1 of the class table 0x012F646C, stored by the factory 0x00EF4130 (registered as "Follower").
// Name: Ego_r.pdb and FableWin.pdb.
// Unit: COpinionMan::Main 0x00EF7800 and CFollower::Main 0x00EF84D0 in the order of Fable.exe behind the file of 0x00E20600; also 0x00EF7B10 0x00EF7B50 0x00EF7B90 0x00EF8700 0x00EF8740 0x00EF8780.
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
