// Behaviour test of 0x00EB55D0 NScript::CV_MurderTwistFinalScript::CMurderTwistAssassinGuard::Main (statement-order model: the row's
//   text against counting stand-ins for the engine calls; 13 scenarios over the assassin state, trust, handle validity, start failures
//   and the termination poll position).
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "engine/TRetVoid.h"

static void check(bool ok) { if (!ok) std::exit(1); }
static struct Scenario {
    int frames, checkNo, stop, failures, starts, trusts, asks, thanks, attacks, releases, predicates, built;
    bool valid, trust;
} scenario;
enum { SCRIPT_AI_PRIORITY_HIGHEST = 4 };
enum { ASSASSIN_STATE_0, ASSASSIN_STATE_1, ASSASSIN_STATE_2, ASSASSIN_STATE_3 };
struct CScriptThing {};
struct Handle {
    bool IsValid() const { return scenario.valid; }
    void Release() { ++scenario.releases; scenario.valid = false; }
};
static CScriptThing* currentThing;
static Handle* currentHandle;
struct GameInterface {
    void NewScriptFrame() { check(++scenario.frames < 30); }
    bool StartScriptingEntity(CScriptThing& thing, Handle& handle, int priority) {
        check(&thing == currentThing && &handle == currentHandle && priority == 4);
        return scenario.starts++ >= scenario.failures;
    }
};
namespace NScript {
struct CIsThingAlive {
    CIsThingAlive(const CScriptThing& thing) { check(&thing == currentThing); ++scenario.built; }
    ~CIsThingAlive() { --scenario.built; }
};
struct CV_MurderTwistFinalScript {
    int AssassinState;
    bool DoesAssassinTrustHero() { ++scenario.trusts; return scenario.trust; }
    struct CMurderTwistAssassinGuard {
        GameInterface Game;
        CScriptThing Me;
        Handle MyEntityHandle;
        CV_MurderTwistFinalScript& ParentClass;
        CMurderTwistAssassinGuard(CV_MurderTwistFinalScript& parent) : ParentClass(parent) {}
        bool IsActiveThreadTerminating() { return ++scenario.checkNo == scenario.stop; }
        void SetPredicate(const CIsThingAlive&) { check(scenario.built == 1); ++scenario.predicates; }
        void DoAskingHeroToTalkToAssassin() {
            ++scenario.asks;
            ParentClass.AssassinState = ParentClass.AssassinState == 0 ? 1 : 3;
        }
        void DoSayingThankYouToHero() { ++scenario.thanks; ParentClass.AssassinState = 2; }
        void AttackHero() { ++scenario.attacks; }
        void Main();
    };
};
}

void NScript::CV_MurderTwistFinalScript::CMurderTwistAssassinGuard::Main()
{
    TRetVoid _Fail_Val;
    true ? (void)0 : (void)CIsThingAlive(Me);
    SetPredicate(CIsThingAlive(Me));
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

static void run(int state, bool trust, bool valid, int failures, int stop,
                int starts, int trusts, int asks, int thanks, int attacks, int releases) {
    std::memset(&scenario, 0, sizeof(scenario));
    scenario.valid = valid;
    scenario.trust = trust;
    scenario.failures = failures;
    scenario.stop = stop;
    NScript::CV_MurderTwistFinalScript parent;
    parent.AssassinState = state;
    NScript::CV_MurderTwistFinalScript::CMurderTwistAssassinGuard guard(parent);
    currentThing = &guard.Me;
    currentHandle = &guard.MyEntityHandle;
    guard.Main();
    check(scenario.predicates == 1 && scenario.built == 0 && scenario.checkNo == stop);
    check(scenario.starts == starts && scenario.trusts == trusts && scenario.asks == asks);
    check(scenario.thanks == thanks && scenario.attacks == attacks && scenario.releases == releases);
}
int main() {
    run(0, false, true, 0, 1, 0, 0, 0, 0, 0, 0);
    run(0, false, true, 4, 2, 1, 0, 0, 0, 0, 1);
    run(0, false, false, 0, 2, 1, 0, 0, 0, 0, 0);
    run(0, false, false, 0, 3, 1, 1, 0, 0, 0, 0);
    run(0, true, false, 0, 4, 1, 1, 0, 0, 0, 0);
    run(0, false, false, 0, 4, 1, 1, 0, 0, 0, 0);
    run(1, true, false, 0, 5, 1, 1, 1, 0, 0, 0);
    run(3, false, false, 0, 4, 1, 1, 0, 0, 0, 0);
    run(3, false, false, 0, 5, 1, 1, 0, 1, 0, 0);
    run(2, false, false, 0, 5, 1, 1, 0, 0, 0, 0);
    run(4, true, false, 0, 8, 1, 1, 0, 0, 0, 0);
    run(0, true, true, 1, 15, 2, 1, 2, 1, 1, 1);
    run(0, false, false, 0, 15, 1, 1, 2, 1, 1, 0);
    std::puts("00eb55d0_TEST PASS");
    return 0;
}
