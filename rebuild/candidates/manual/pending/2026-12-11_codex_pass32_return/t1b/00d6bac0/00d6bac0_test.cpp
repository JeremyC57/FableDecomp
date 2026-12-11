#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "engine/TRetVoid.h"

static void check(bool ok) { if (!ok) std::exit(1); }
static struct Scenario {
    int nearAt, terminateAt, polls, frames, checks, spawns, data, removals;
} scenario;
struct C3DVector {};
static C3DVector position;
struct CCharString {
    const char* text;
    CCharString(const char* value) : text(value) {}
};
struct CScriptThing {
    const C3DVector& GetPos() { return position; }
    CCharString GetDataString() {
        ++scenario.data;
        return "AMBUSH_DATA";
    }
};
static CScriptThing hero;
static CScriptThing* ambush;
static bool IsDistanceBetweenThingsUnder(const CScriptThing& point, const CScriptThing& target, float limit) {
    check(&target == &hero && &point == ambush && limit == 35.0f);
    return scenario.polls++ >= scenario.nearAt;
}
struct GameInterface {
    CScriptThing& GetHero() { return hero; }
    void NewScriptFrame() { check(++scenario.frames < 8); }
    void RemoveThing(const CScriptThing& point, bool first, bool second) {
        check(scenario.spawns == 2 && &point == ambush && !first && second);
        ++scenario.removals;
    }
};
namespace NScript {
struct CQ_HangingTreeEvilScript {
    void SpawnEnemies(const C3DVector& pos, CCharString archetype, long n) {
        check(&pos == &position);
        if (scenario.spawns == 0) check(n == 2 && !std::strcmp(archetype.text, "AMBUSH_DATA"));
        else check(scenario.spawns == 1 && n == 1 && !std::strcmp(archetype.text, "CREATURE_BS_GUARD_CROSSBOW"));
        ++scenario.spawns;
    }
    struct CHTE_AmbushPoint {
        GameInterface Game;
        CScriptThing Me;
        CQ_HangingTreeEvilScript& ParentClass;
        CHTE_AmbushPoint(CQ_HangingTreeEvilScript& parent) : ParentClass(parent) {}
        bool IsActiveThreadTerminating() { return ++scenario.checks == scenario.terminateAt; }
        void Main();
    };
};
}

void NScript::CQ_HangingTreeEvilScript::CHTE_AmbushPoint::Main()
{
    TRetVoid _Fail_Val;
    while (!IsDistanceBetweenThingsUnder(Me, Game.GetHero(), 35.0f)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    // Inferred: VC7.1's conditional temporary initializes the otherwise unread frame
    // word. Omitting this folded expression gives 174 / 187 bytes. Its original
    // spelling and position are unknown. FableWin records no extra local.
    true ? (void)0 : (void)Me.GetDataString();
    ParentClass.SpawnEnemies(Me.GetPos(), Me.GetDataString(), 2);
    ParentClass.SpawnEnemies(Me.GetPos(), "CREATURE_BS_GUARD_CROSSBOW", 1);
    Game.RemoveThing(Me, false, true);
}

static void run(int nearAt, int terminateAt, int polls, int frames, int checks, bool completed) {
    std::memset(&scenario, 0, sizeof(scenario));
    scenario.nearAt = nearAt;
    scenario.terminateAt = terminateAt;
    NScript::CQ_HangingTreeEvilScript owner;
    NScript::CQ_HangingTreeEvilScript::CHTE_AmbushPoint point(owner);
    ambush = &point.Me;
    point.Main();
    check(scenario.polls == polls && scenario.frames == frames && scenario.checks == checks);
    check(scenario.spawns == (completed ? 2 : 0) && scenario.data == (completed ? 1 : 0));
    check(scenario.removals == (completed ? 1 : 0));
}
int main() {
    run(0, 0, 1, 0, 1, true);
    run(2, 0, 3, 2, 3, true);
    run(2, 1, 1, 1, 1, false);
    run(2, 3, 3, 2, 3, false);
    std::puts("00d6bac0_TEST PASS");
    return 0;
}
