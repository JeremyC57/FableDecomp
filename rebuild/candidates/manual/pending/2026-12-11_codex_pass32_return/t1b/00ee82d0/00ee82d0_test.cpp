#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "engine/TRetVoid.h"

static void check(bool ok) { if (!ok) std::exit(1); }
static struct Scenario {
    int loadedAt, terminateAt, phase, queries, frames, checks, constructions, destructions;
} scenario;
struct CCharString {
    const char* text;
    CCharString(const char* s) : text(s) { ++scenario.constructions; }
    ~CCharString() { ++scenario.destructions; }
};
struct GameInterface {
    void PostAddScriptedEntities() { check(scenario.phase++ == 1); }
    bool IsRegionLoaded(const CCharString& region) {
        check(scenario.phase == 2 && !std::strcmp(region.text, "OakBay"));
        check(scenario.frames == scenario.queries);
        return scenario.queries++ >= scenario.loadedAt;
    }
    void NewScriptFrame() {
        check(scenario.phase == 2 && scenario.constructions == scenario.destructions);
        check(++scenario.frames < 8);
    }
};
namespace NScript {
struct CCS_OakValeRevisitedScript {
    GameInterface Game;
    void PostAddScriptedEntities() { check(scenario.phase++ == 0); }
    bool IsActiveThreadTerminating() { return ++scenario.checks == scenario.terminateAt; }
    void OakVale() { check(scenario.phase++ == 3); }
    void Main();
};
}
static void AddLogbookStoryEntry(long entry) { check(entry == 100 && scenario.phase++ == 2); }

void NScript::CCS_OakValeRevisitedScript::Main()
{
    TRetVoid _Fail_Val;
    PostAddScriptedEntities();
    Game.PostAddScriptedEntities();
    // Inferred: a discarded conditional temporary leaves the entry zero and
    // loop alignment. Removing it gives 172 / 181 bytes. FableWin bounds the
    // live statements, but does not identify the original folded expression.
    true ? (void)0 : (void)Game.IsRegionLoaded("OakBay");
    while (!Game.IsRegionLoaded("OakBay")) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    AddLogbookStoryEntry(100);
    OakVale();
}

static void run(int loadedAt, int terminateAt, int queries, int frames, int checks, bool completed) {
    std::memset(&scenario, 0, sizeof(scenario));
    scenario.loadedAt = loadedAt;
    scenario.terminateAt = terminateAt;
    NScript::CCS_OakValeRevisitedScript script;
    script.Main();
    check(scenario.phase == (completed ? 4 : 2));
    check(scenario.queries == queries && scenario.frames == frames && scenario.checks == checks);
    check(scenario.constructions == queries && scenario.destructions == queries);
}
int main() {
    run(0, 0, 1, 0, 1, true);
    run(2, 0, 3, 2, 3, true);
    run(2, 1, 1, 1, 1, false);
    run(2, 3, 3, 2, 3, false);
    std::puts("00ee82d0_TEST PASS");
    return 0;
}
