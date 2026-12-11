#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <set>
#include "engine/TRetVoid.h"
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#include "engine/EScriptAIPriority.h"
#include "engine/ETextGroupSelectionMethod.h"

static void check(bool condition) { if (!condition) std::exit(1); }
static struct Scenario {
    bool alive, empty, camera;
    int stop, checks, titles, lines, frames, waits, remaining, requests, speakers, ended, handleCopies;
} sc;

struct CScriptThing {
    CScriptThing() { }
    CScriptThing(const CScriptThing&) { ++sc.handleCopies; }
    ~CScriptThing() { --sc.handleCopies; }
    bool IsAlive() const { return sc.alive; }
};
static CScriptThing hero;
struct CCharString { unsigned long number; };
static CCharString GFIntToCharString(long value) { CCharString str = { value }; return str; }
static const unsigned long expected[] = { 11, 93 };
struct CScriptGameResourceObjectScriptedThingBase {
    CScriptGameResourceObjectScriptedThingBase() { check(sc.camera && !sc.speakers); ++sc.speakers; }
    ~CScriptGameResourceObjectScriptedThingBase() { --sc.speakers; }
    void Speak(const CScriptThing& target, unsigned long text, ETextGroupSelectionMethod group, bool a, bool b, bool c) {
        check(&target == &hero && group == GROUP_SELECT_NONE && !a && b && !c);
        check(sc.camera && sc.speakers == 1 && sc.lines < 2 && text == expected[sc.lines]);
        check(sc.titles == sc.lines + 1);
        ++sc.lines;
        sc.remaining = sc.waits;
    }
    bool IsPerformingScriptTask() const { return sc.remaining > 0; }
};
struct GameInterface {
    CScriptThing& GetHero() { return hero; }
    void DebugGetAllTextEntriesForTargetedThing(std::set<unsigned long>& entries) {
        check(sc.alive && entries.empty() && ++sc.requests == 1);
        if (!sc.empty) { entries.insert(93); entries.insert(11); entries.insert(93); }
    }
    void FixMovieSequenceCamera(bool active) { check(active != sc.camera); sc.camera = active; }
    void StartScriptingEntity(const CScriptThing& target, CScriptGameResourceObjectScriptedThingBase&, EScriptAIPriority priority) {
        check(&target != &hero && sc.handleCopies == 1 && sc.camera && priority == SCRIPT_AI_PRIORITY_HIGHEST);
    }
    void AddScreenTitleMessage(const CCharString& title, float time, bool flag) {
        check(sc.camera && sc.titles == sc.lines && sc.titles < 2 && title.number == expected[sc.titles]);
        check(time == 0.0f && flag); ++sc.titles;
    }
    void NewScriptFrame() { check(sc.camera && sc.remaining > 0); --sc.remaining; ++sc.frames; }
    CCharString GetActiveQuestName() { CCharString name = { 772 }; return name; }
    void DeactivateQuestLater(const CCharString& name, int when) {
        check(name.number == 772 && when == 0 && !sc.camera && !sc.speakers && sc.handleCopies == 1); ++sc.ended;
    }
};
namespace NScript { struct CGlobal_DebugCycleThroughSpeechScript {
    GameInterface Game;
    bool IsActiveThreadTerminating() { return ++sc.checks == sc.stop; }
    void Main();
}; }

void NScript::CGlobal_DebugCycleThroughSpeechScript::Main()
{
    TRetVoid _Fail_Val;
    CScriptThing targeted_thing = Game.GetHero();
    if (targeted_thing.IsAlive()) {
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        std::set<unsigned long> entries;
        Game.DebugGetAllTextEntriesForTargetedThing(entries);
        if (!entries.empty()) {
            if (IsActiveThreadTerminating())
#pragma inline_depth(0)
                return _Fail_Val.Return();
#pragma inline_depth()
            Game.FixMovieSequenceCamera(true);
            CScriptGameResourceObjectScriptedThingBase seh_target;
            Game.StartScriptingEntity(targeted_thing, seh_target, SCRIPT_AI_PRIORITY_HIGHEST);
            bool stop = false;
            if (false) { } else for (std::set<unsigned long>::iterator it = entries.begin(); it != entries.end(); ++it) {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                Game.AddScreenTitleMessage(GFIntToCharString(*it), 0.0f, true);
                seh_target.Speak(Game.GetHero(), *it, GROUP_SELECT_NONE, false, true, false);
                while (seh_target.IsPerformingScriptTask()) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            Game.FixMovieSequenceCamera(false);
        }
#pragma inline_depth(0)
    }
#pragma inline_depth()
    Game.DeactivateQuestLater(Game.GetActiveQuestName(), 0);
}

static Scenario run(bool alive, bool empty, int waits, int stop) {
    std::memset(&sc, 0, sizeof(sc));
    sc.alive = alive; sc.empty = empty; sc.waits = waits; sc.stop = stop;
    NScript::CGlobal_DebugCycleThroughSpeechScript script;
    script.Main();
    check(!sc.speakers && !sc.handleCopies);
    return sc;
}
int main() {
    Scenario dead = run(false, false, 0, 0);
    check(dead.ended == 1 && !dead.checks && !dead.requests);
    Scenario empty = run(true, true, 0, 0);
    check(empty.ended == 1 && empty.checks == 1 && empty.requests == 1 && !empty.lines);
    for (int waits = 0; waits <= 2; ++waits) {
        Scenario complete = run(true, false, waits, 0);
        check(complete.checks == 7 + 2 * waits && complete.lines == 2 && complete.titles == 2);
        check(complete.frames == 2 * waits && complete.ended == 1 && !complete.camera);
        for (int stop = 1; stop <= complete.checks; ++stop) {
            Scenario halted = run(true, false, waits, stop);
            check(halted.checks == stop && !halted.ended && halted.camera == (stop >= 3));
            check(halted.requests == (stop > 1) && halted.titles == halted.lines);
        }
    }
    std::puts("00ee91e0_TEST PASS");
    return 0;
}
