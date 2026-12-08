// behaviour test: CV_RandomPopulationSimScript::HighDetailPopulationSim -- with the sim active and both marker kinds present, spawn
// each population's level at spawn markers (villagers, guards, bandits in that order); then until the region unloads, every time the
// 9-tick timer runs out top up the first population below its level at an exit marker; no markers -> no initial spawn
#include <stdio.h>
#include <string.h>
static int g_frame, g_endAt, g_unloadAt, g_exits, g_spawns, g_level[3], g_alive[3], g_timer;
static int g_spawnedAtSpawn[3], g_spawnedAtExit[3], g_log[64], g_nlog;
struct Sim {
    bool active;
    bool Term() const { return g_frame >= g_endAt; }
    void Frame() { ++g_frame; if (g_timer > 0) --g_timer; }
    bool Unloaded() const { return g_frame >= g_unloadAt; }
    void Create(int type, bool atExit)
    {
        if (atExit) ++g_spawnedAtExit[type]; else ++g_spawnedAtSpawn[type];
        if (g_nlog < 64) g_log[g_nlog++] = type * 2 + (atExit ? 1 : 0);
        if (atExit) ++g_alive[type];
    }
    void Run()
    {
        while (!Term()) {
            while (!active) { Frame(); if (Term()) return; }
            if (Term()) return;
            {
                if (g_exits != 0 && g_spawns != 0) {
                    for (int t = 0; t < 3; ++t) {
                        if (Term()) return;
                        for (int i = 0; i < g_level[t]; ++i) { if (Term()) return; Create(t, false); }
                    }
                    if (Term()) return;
                }
                while (Unloaded() && g_frame < g_unloadAt) { Frame(); if (Term()) return; }
                if (Term()) return;
                g_timer = 0;
                while (!Unloaded()) {
                    if (Term()) return;
                    if (g_timer == 0) {
                        if (Term()) return;
                        g_timer = 9;
                        if (g_alive[0] < g_level[0]) { if (Term()) return; Create(0, true); }
                        else if (g_alive[1] < g_level[1]) { if (Term()) return; Create(1, true); }
                        else if (g_alive[2] < g_level[2]) { if (Term()) return; Create(2, true); }
                    }
                    Frame();
                    if (Term()) return;
                }
                if (Term()) return;
            }
            Frame();
            active = false;
        }
    }
};
static void Reset(int endAt, int unloadAt, int exits, int spawns)
{
    g_frame = 0; g_endAt = endAt; g_unloadAt = unloadAt; g_exits = exits; g_spawns = spawns; g_timer = 0; g_nlog = 0;
    memset(g_spawnedAtSpawn, 0, sizeof g_spawnedAtSpawn); memset(g_spawnedAtExit, 0, sizeof g_spawnedAtExit);
    g_level[0] = 2; g_level[1] = 1; g_level[2] = 1; g_alive[0] = 0; g_alive[1] = 0; g_alive[2] = 0;
}
int main()
{
    int ok = 1;
    Reset(100, 40, 2, 3);
    Sim a; a.active = true; a.Run();
    ok &= g_spawnedAtSpawn[0] == 2 && g_spawnedAtSpawn[1] == 1 && g_spawnedAtSpawn[2] == 1;
    ok &= g_log[0] == 0 && g_log[2] == 2 && g_log[3] == 4;
    ok &= g_spawnedAtExit[0] == 2 && g_spawnedAtExit[1] == 1 && g_spawnedAtExit[2] == 1;   // frames 0, 9, 18, 27
    Reset(100, 40, 0, 3);
    Sim b; b.active = true; b.Run();
    ok &= g_spawnedAtSpawn[0] == 0 && g_spawnedAtExit[0] == 2;
    Reset(5, 40, 2, 3);
    Sim c; c.active = true; c.Run();
    ok &= g_frame == 5 && g_spawnedAtExit[1] == 0;
    Reset(3, 40, 2, 3);
    Sim d; d.active = false; d.Run();
    ok &= g_nlog == 0 && g_frame == 3;
    if (ok) printf("00ec29f0_TEST PASS\n"); else printf("00ec29f0_TEST FAIL\n");
    return ok ? 0 : 1;
}