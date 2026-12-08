// Behaviour test for 0x00D26BA0 CQ_DragonBossFightScript::RunEnemySpawning: collect the spawn points, clear both spawning flags, set the
// fly-by count one below the between-spawns count, then each frame until the dragon is dead spawn minions / summoners when enabled and
// their delay timer reads zero (clearing the flag).
#include <cstdio>
#include <cstring>
enum EDragonState { DS_HEALTH_HIGH, DS_HEALTH_MEDIUM, DS_HEALTH_LOW, DS_HEALTH_VERY_LOW, DS_DEAD };
struct Script;
struct Game { int frames; Script* s; Game() : frames(0), s(0) {} void NewScriptFrame(); long GetTimer(int idx) { return idx == 0 ? (frames >= 2 ? 0 : 3) : 7; }
    long GetAllThingsWithScriptName(const char* n, int& out) { out = std::strlen(n); return out; } };
struct Script {
    Game* G; EDragonState DragonState; int MinionSpawnPoints, SummonerSpawnPoints; long NumFlyBysBetweenSummonerSpawns, NumFlyBysSinceLastSummonerSpawn;
    bool MinionSpawningEnabled, SummonerSpawningEnabled; int minions, summoners, termAfter, checks;
    Script(Game* g, int t) : G(g), DragonState(DS_HEALTH_HIGH), MinionSpawnPoints(0), SummonerSpawnPoints(0), NumFlyBysBetweenSummonerSpawns(3),
        NumFlyBysSinceLastSummonerSpawn(0), MinionSpawningEnabled(true), SummonerSpawningEnabled(true), minions(0), summoners(0), termAfter(t), checks(0) {}
    bool IsActiveThreadTerminating() { return ++checks > termAfter; }
    void Run()
    {
        G->GetAllThingsWithScriptName("DBMinionSpawn", MinionSpawnPoints);
        G->GetAllThingsWithScriptName("DBSummonerSpawn", SummonerSpawnPoints);
        MinionSpawningEnabled = false; SummonerSpawningEnabled = false;
        NumFlyBysSinceLastSummonerSpawn = NumFlyBysBetweenSummonerSpawns - 1;
        while (DragonState != DS_DEAD) {
            G->NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
            if (MinionSpawningEnabled && G->GetTimer(0) == 0) { if (IsActiveThreadTerminating()) return; ++minions; MinionSpawningEnabled = false; }
            if (SummonerSpawningEnabled && G->GetTimer(1) == 0) { if (IsActiveThreadTerminating()) return; ++summoners; SummonerSpawningEnabled = false; }
        }
        if (IsActiveThreadTerminating()) return;
    }
};
void Game::NewScriptFrame() { ++frames; if (frames == 1) s->MinionSpawningEnabled = s->SummonerSpawningEnabled = true; if (frames == 6) s->DragonState = DS_DEAD; }
int main()
{
    int fail = 0;
    { Game g; Script s(&g, 99); g.s = &s; s.Run(); fail |= s.MinionSpawnPoints != 13 || s.SummonerSpawnPoints != 15 || s.NumFlyBysSinceLastSummonerSpawn != 2
        || s.minions != 1 || s.summoners != 0 || s.MinionSpawningEnabled || !s.SummonerSpawningEnabled || g.frames != 6; }
    { Game g; Script s(&g, 0); g.s = &s; s.Run(); fail |= g.frames != 1 || s.minions != 0; }
    if (fail) { std::printf("00d26ba0_TEST FAIL\n"); return 1; }
    std::printf("00d26ba0_TEST PASS\n");
    return 0;
}