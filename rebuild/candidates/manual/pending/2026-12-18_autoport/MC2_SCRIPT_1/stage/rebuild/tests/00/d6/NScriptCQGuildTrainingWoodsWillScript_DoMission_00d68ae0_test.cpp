// Behaviour test for 0x00D68AE0: model plus the body verbatim from the row, callees stubbed.
// Checks the objective call, the level-load wait (one frame per poll), the WatchForLeaving spawn (name, owner, member),
// the frame after the spawn, EndMission only when the mission has not failed, and the terminate exits at each point.
#include <stdio.h>
#include <string.h>
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail++; printf("FAIL line %d: %s\n", __LINE__, #c); } } while (0)
static int g_iatt = 0, g_termAt = 1 << 30, g_frames = 0, g_loadedAfter = 0, g_objectives = 0, g_spawns = 0, g_ends = 0;
static bool g_bad = false;
class CCharString { public:
    const char* Text;
    CCharString(const char* t) : Text(t) {}
};
struct TRetVoid { void Return() {} };
class CGameScriptInterfaceBase { public:
    void GiveHeroNewQuestObjective(const CCharString& s, unsigned long n) const { if (strcmp(s.Text, "first objective") || n != 1) g_bad = true; ++g_objectives; }
    bool IsLevelLoaded(const CCharString& s) const { if (strcmp(s.Text, "GuildWoods")) g_bad = true; return g_frames >= g_loadedAfter; }
    void NewScriptFrame() const { ++g_frames; }
};
namespace NScript { class CQ_GuildTrainingWoodsWillScript; }
template <class T> struct CSpawnedFunc {
    CCharString Name; T* Owner; void (T::*Fn)();
    CSpawnedFunc(const CCharString& n, int z, T* o, void (T::*f)()) : Name(n), Owner(o), Fn(f) { if (z != 0) g_bad = true; }
};
namespace NScript {
class CQ_GuildTrainingWoodsWillScript { public:
    CGameScriptInterfaceBase& Game;
    bool MissionFailed;
    CSpawnedFunc<CQ_GuildTrainingWoodsWillScript>* Spawned;
    explicit CQ_GuildTrainingWoodsWillScript(CGameScriptInterfaceBase& g) : Game(g), MissionFailed(false), Spawned(0) {}
    bool IsActiveThreadTerminating() { return ++g_iatt >= g_termAt; }
    void AddSpawnedFunction(CSpawnedFunc<CQ_GuildTrainingWoodsWillScript>* f, const CCharString& s)
    { ++g_spawns; if (strcmp(s.Text, "") || strcmp(f->Name.Text, "WatchForLeaving") || f->Owner != this || f->Fn != &CQ_GuildTrainingWoodsWillScript::WatchForLeaving) g_bad = true; delete Spawned; Spawned = f; }
    void WatchForLeaving() {}
    void EndMission() { ++g_ends; }
    void DoMission();
};
}
void NScript::CQ_GuildTrainingWoodsWillScript::DoMission()
{
    TRetVoid _Fail_Val;
    Game.GiveHeroNewQuestObjective("first objective", 1);
    while (!Game.IsLevelLoaded("GuildWoods")) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    AddSpawnedFunction(new CSpawnedFunc<CQ_GuildTrainingWoodsWillScript>("WatchForLeaving", 0, this, &CQ_GuildTrainingWoodsWillScript::WatchForLeaving), CCharString(""));
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    if (!MissionFailed)
        EndMission();
}
static CGameScriptInterfaceBase g_game;
static void Run(bool failed, int loadedAfter, int termAt)
{
    g_iatt = 0; g_termAt = termAt; g_frames = 0; g_loadedAfter = loadedAfter; g_objectives = 0; g_spawns = 0; g_ends = 0; g_bad = false;
    NScript::CQ_GuildTrainingWoodsWillScript s(g_game); s.MissionFailed = failed;
    s.DoMission();
    delete s.Spawned;
}
int main()
{
    Run(false, 0, 1 << 30); CHECK(g_objectives == 1 && g_spawns == 1 && g_frames == 1 && g_ends == 1 && !g_bad);
    Run(false, 3, 1 << 30); CHECK(g_spawns == 1 && g_frames == 4 && g_ends == 1 && !g_bad);
    Run(true, 0, 1 << 30);  CHECK(g_spawns == 1 && g_ends == 0);
    Run(false, 3, 2);       CHECK(g_objectives == 1 && g_spawns == 0 && g_frames == 2 && g_ends == 0);  // terminated in the load wait
    Run(false, 0, 1);       CHECK(g_spawns == 0 && g_ends == 0);                                       // before the spawn
    Run(false, 0, 2);       CHECK(g_spawns == 1 && g_frames == 1 && g_ends == 0);                      // after the spawn frame
    puts(g_fail ? "00d68ae0_TEST FAIL" : "00d68ae0_TEST PASS");
    return g_fail ? 1 : 0;
}
