#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "engine/TRetVoid.h"
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"

static void check(bool value) { if (!value) std::exit(1); }
static char trace[80];
static unsigned int steps;
static void record(char event) { check(steps < sizeof(trace)-1); trace[steps++] = event; trace[steps] = 0; }
struct CScriptThing {
    bool alive;
    unsigned int id;
    bool IsAlive() const { record('A'); return alive; }
};
struct CScriptGameResourceObjectScriptedThingBase {
    CScriptGameResourceObjectScriptedThingBase() { record('C'); }
    ~CScriptGameResourceObjectScriptedThingBase() { record('D'); }
    void FollowThing(const CScriptThing& hero, float distance, bool follow) {
        check(hero.id == 73 && distance == 1.0f && follow); record('F');
    }
};
struct GameInterface {
    CScriptThing target, hero;
    bool startResult;
    CScriptThing GetHeroTargetedThing() { record('T'); return target; }
    bool StartScriptingEntity(const CScriptThing& thing, CScriptGameResourceObjectScriptedThingBase&, EScriptAIPriority priority) {
        check(thing.id == target.id && priority == SCRIPT_AI_PRIORITY_HIGHEST); record('S');
        return startResult;
    }
    const CScriptThing& GetHero() { record('H'); return hero; }
    void NewScriptFrame() { record('N'); }
    const char* GetActiveQuestName() { record('Q'); return "Expression_Follow"; }
    void DeactivateQuestLater(const char* name, int delay) {
        check(std::strcmp(name, "Expression_Follow") == 0 && delay == 0); record('X');
    }
};
namespace NScript {
struct CExpression_FollowScript {
    GameInterface* Game;
    int stop, checks;
    bool IsActiveThreadTerminating() { record('t'); return ++checks == stop; }
    void FollowThread();
};
}
void NScript::CExpression_FollowScript::FollowThread()
{
    TRetVoid _Fail_Val;
    CScriptThing TargetedThing = Game->GetHeroTargetedThing();
    if (TargetedThing.IsAlive()) {
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        CScriptGameResourceObjectScriptedThingBase seh_target;
        Game->StartScriptingEntity(TargetedThing, seh_target, SCRIPT_AI_PRIORITY_HIGHEST);
        seh_target.FollowThing(Game->GetHero(), 1.0f, true);
        if (false) {} else for (;; Game->NewScriptFrame()) {
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        }
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
    } else {
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        Game->DeactivateQuestLater(Game->GetActiveQuestName(), 0);
    }
}

static void run(bool alive, bool startResult, int stop, const char* expected) {
    steps = 0;
    GameInterface game = {{alive,15},{true,73},startResult};
    NScript::CExpression_FollowScript script = {&game,stop,0};
    script.FollowThread();
    check(std::strcmp(trace,expected) == 0);
}
int main() {
    run(false,true,1,"TAt");
    run(false,true,2,"TAtQX");
    run(true,true,1,"TAt");
    run(true,true,2,"TAtCSHFtD");
    run(true,true,4,"TAtCSHFtNtNtD");
    run(true,false,3,"TAtCSHFtNtD");
    std::puts("00eea240_TEST PASS");
    return 0;
}
