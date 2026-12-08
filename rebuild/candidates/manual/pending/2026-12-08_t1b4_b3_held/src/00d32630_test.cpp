// behaviour test: CQ_EndGameBossBattleScript::JackOfBladesPhaseWatcher -- wait (one frame at a time) until Jack's boss phase is 1,
// start the movie sequence, take scripted control of the hero (retrying each frame), then run CS_JOB_BOSS_PHASE_1 with "Hero" mapped
// and release the hero; a terminate during either wait returns at once
#include <stdio.h>
static int g_frames, g_endAt, g_phaseAt, g_heroAt, g_heroTries, g_movie, g_macro, g_mapped, g_released;
struct Script {
    bool IsActiveThreadTerminating() const { return g_frames >= g_endAt; }
    void NewScriptFrame() { ++g_frames; }
    long EntityGetBossPhase() const { return g_frames >= g_phaseAt ? 1 : 0; }
    bool StartHero() { ++g_heroTries; return g_frames >= g_heroAt; }
    void JackOfBladesPhaseWatcher();
};
void Script::JackOfBladesPhaseWatcher()
{
    while (EntityGetBossPhase() != 1) { NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
    if (IsActiveThreadTerminating()) return;
    g_movie = 1;
    while (!StartHero()) { NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
    if (IsActiveThreadTerminating()) return;
    g_mapped = 1;
    g_macro = 1;
    g_released = 1;
}
static void Run(int endAt, int phaseAt, int heroAt)
{
    g_frames = 0; g_endAt = endAt; g_phaseAt = phaseAt; g_heroAt = heroAt; g_heroTries = g_movie = g_macro = g_mapped = g_released = 0;
    Script s; s.JackOfBladesPhaseWatcher();
}
int main()
{
    Run(100, 3, 6);
    if (g_movie != 1 || g_macro != 1 || g_mapped != 1 || g_released != 1 || g_heroTries != 4) { printf("00d32630_TEST FAIL\n"); return 1; }
    Run(2, 10, 0);
    if (g_movie != 0 || g_macro != 0) { printf("00d32630_TEST FAIL\n"); return 1; }
    Run(5, 1, 50);
    if (g_movie != 1 || g_macro != 0 || g_mapped != 0) { printf("00d32630_TEST FAIL\n"); return 1; }
    printf("00d32630_TEST PASS\n");
    return 0;
}
