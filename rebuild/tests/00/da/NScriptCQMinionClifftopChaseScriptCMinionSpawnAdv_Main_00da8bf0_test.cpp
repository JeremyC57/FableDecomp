#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include "engine/TRetVoid.h"

static void check(bool ok) { if (!ok) std::exit(1); }
static struct Scenario {
    int stop, checks, frames, nearAt, freeAt, wave, effects, creatures, pauses, removal, hits, capacity;
    bool empty;
} sc;
struct Def { long MCC_MinionCounter; };
static Def definition;
static Def* pGlobalScriptDef = &definition;
class C3DVector { public: int id; };
struct ThingText {
    const char* text;
    ThingText(const char* v) : text(v) {}
    bool operator==(const ThingText& other) const { return !std::strcmp(text, other.text); }
};
class CScriptThing { public:
    int id;
    const char* tag;
    C3DVector pos;
    ThingText GetDataString() const { return ThingText(tag); }
    const C3DVector& GetPos() const { return pos; }
};
static CScriptThing hero, point;
static long* count;
static bool IsDistanceBetweenThingsUnder(const CScriptThing& me, const CScriptThing& other, float distance) {
    check(me.id == point.id && other.id == hero.id && distance == 4.0f);
    return sc.frames >= sc.nearAt;
}
struct GameInterface {
    CScriptThing& GetHero() { return hero; }
    void NewScriptFrame() {
        check(++sc.frames < 8);
        if (sc.frames >= sc.freeAt) *count = 0;
    }
    void GetAllThingsWithScriptName(const char* name, std::vector<CScriptThing>& points) {
        check(points.empty() && sc.wave < 2);
        check(!std::strcmp(name, sc.wave == 0 ? "MinionHere" : "MinionSummonerHere"));
        ++sc.wave;
        if (sc.empty) return;
        for (int i = 0; i < 3; ++i) {
            CScriptThing marker = { 10 * sc.wave + i, i == 0 ? "other" : "ambush", { 10 * sc.wave + i } };
            points.push_back(marker);
        }
    }
    CScriptThing CreateEffect(const char* effect, const C3DVector& pos, const char* name, float rot, bool a, bool b) {
        check(!std::strcmp(effect, "SUMMON_CREATURE_SUMMON_EVIL") && !*name && rot == 0.0f && !a && !b);
        check(pos.id / 10 == sc.wave && pos.id % 10 != 0 && sc.creatures == sc.effects && sc.creatures == sc.pauses);
        ++sc.effects;
        return point;
    }
    void Pause(float duration) { check(duration == 0.1f && sc.effects == sc.pauses + 1); ++sc.pauses; }
    CScriptThing CreateCreature(const char* type, const C3DVector& pos, const char* name, bool active) {
        check(!std::strcmp(type, sc.wave == 1 ? "CREATURE_MINION_WARDOG" : "CREATURE_MINION_DREADWINGS"));
        check(!std::strcmp(name, "MinionEscort") && active && sc.pauses == sc.creatures + 1);
        check(pos.id / 10 == sc.wave && pos.id % 10 != 0);
        ++sc.creatures;
        ++*count;
        return point;
    }
    void RemoveThing(const CScriptThing& me, bool a, bool b) {
        check(me.id == point.id && !a && b && sc.wave == 2);
        ++sc.removal;
    }
};
namespace NScript {
class CQ_MinionClifftopChaseScript { public:
    long MinionCount;
    struct CMinionSpawnAdv {
        GameInterface Game;
        CScriptThing Me;
        CQ_MinionClifftopChaseScript& ParentClass;
        CMinionSpawnAdv(CQ_MinionClifftopChaseScript& parent) : ParentClass(parent) { Me = point; }
        bool IsActiveThreadTerminating() { return ++sc.checks == sc.stop; }
        void Main();
    };
};
}

void NScript::CQ_MinionClifftopChaseScript::CMinionSpawnAdv::Main()
{
    TRetVoid _Fail_Val;
    while (!(IsDistanceBetweenThingsUnder(Me, Game.GetHero(), 4.0f) && ParentClass.MinionCount < pGlobalScriptDef->MCC_MinionCounter)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    std::vector<CScriptThing> SpawnPoints;
    Game.GetAllThingsWithScriptName("MinionHere", SpawnPoints);
    if (false) {} else for (long i = 0; i < SpawnPoints.size(); ++i) {
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        if (SpawnPoints[i].GetDataString() == Me.GetDataString() && ParentClass.MinionCount < pGlobalScriptDef->MCC_MinionCounter) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            Game.CreateEffect("SUMMON_CREATURE_SUMMON_EVIL", SpawnPoints[i].GetPos(), "", 0.0f, false, false);
            Game.Pause(0.1f);
            Game.CreateCreature("CREATURE_MINION_WARDOG", SpawnPoints[i].GetPos(), "MinionEscort", true);
        }
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    SpawnPoints.clear();
    Game.GetAllThingsWithScriptName("MinionSummonerHere", SpawnPoints);
    if (false) {} else for (long i = 0; i < SpawnPoints.size(); ++i) {
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        if (SpawnPoints[i].GetDataString() == Me.GetDataString() && ParentClass.MinionCount < pGlobalScriptDef->MCC_MinionCounter) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            Game.CreateEffect("SUMMON_CREATURE_SUMMON_EVIL", SpawnPoints[i].GetPos(), "", 0.0f, false, false);
            Game.Pause(0.1f);
            Game.CreateCreature("CREATURE_MINION_DREADWINGS", SpawnPoints[i].GetPos(), "MinionEscort", true);
        }
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    Game.RemoveThing(Me, false, true);
}

struct Result { int checks, frames, waves, creatures, removals; };
static Result run(int delay, int freeAt, int capacity, bool empty, int stop) {
    std::memset(&sc, 0, sizeof(sc));
    sc.nearAt = delay; sc.freeAt = freeAt; sc.empty = empty; sc.stop = stop;
    definition.MCC_MinionCounter = capacity;
    NScript::CQ_MinionClifftopChaseScript parent;
    parent.MinionCount = freeAt ? capacity : 0;
    count = &parent.MinionCount;
    NScript::CQ_MinionClifftopChaseScript::CMinionSpawnAdv entity(parent);
    entity.Main();
    check(sc.effects == sc.pauses && sc.pauses == sc.creatures);
    Result result = { sc.checks, sc.frames, sc.wave, sc.creatures, sc.removal };
    return result;
}
int main() {
    point.id = 5; point.tag = "ambush"; hero.id = 6;
    Result full = run(1, 2, 8, false, 0);
    check(full.checks == 15 && full.frames == 2 && full.waves == 2 && full.creatures == 4 && full.removals == 1);
    for (int stop = 1; stop <= full.checks; ++stop) {
        Result partial = run(1, 2, 8, false, stop);
        check(partial.checks == stop && partial.removals == 0);
        int expectedWaves = stop <= 3 ? 0 : (stop <= 9 ? 1 : 2);
        int expectedCreatures = (stop > 6) + (stop > 8) + (stop > 12) + (stop > 14);
        check(partial.waves == expectedWaves && partial.creatures == expectedCreatures);
    }
    Result limited = run(0, 0, 1, false, 0);
    check(limited.frames == 0 && limited.creatures == 1 && limited.removals == 1);
    Result none = run(0, 0, 3, true, 0);
    check(none.waves == 2 && none.checks == 3 && none.creatures == 0 && none.removals == 1);
    std::puts("00da8bf0_TEST PASS");
    return 0;
}