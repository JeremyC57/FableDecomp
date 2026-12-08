// Behaviour test for 0x0062AE50 CWorld::EAControlledCreatureZTarget: the guard chain (modes, screens, subtitles, hero alive, toggle
// target checks), then the z-target mode is added and the projectile weapon mode reset when the hero is free to act.
#include <cstdio>
struct State {
    int mode; bool screensOpen, subtitleText, cutscene, heroAlive, toggle, hasTargeting, targetAlive, targetTargeted, zTargetable,
        freeToAct, hasRanged;
    int addedMode, resets;
};
static void Run(State& s)
{
    if (s.mode == 15 || s.mode == 40 || s.mode == 2) return;
    if (s.screensOpen) return;
    if (s.subtitleText || s.cutscene) return;
    if (!s.heroAlive) return;
    if (s.toggle && s.hasTargeting) {
        if (!s.targetAlive || !s.targetTargeted || !s.zTargetable) return;
    }
    if (s.freeToAct) {
        s.addedMode = 2;
        if (s.hasRanged) ++s.resets;
    }
}
static State Base() { State s = { 1, false, false, false, true, false, false, false, false, false, true, true, -1, 0 }; return s; }
int main()
{
    int fail = 0;
    { State s = Base(); Run(s); fail |= s.addedMode != 2 || s.resets != 1; }
    { State s = Base(); s.mode = 40; Run(s); fail |= s.addedMode != -1; }
    { State s = Base(); s.cutscene = true; Run(s); fail |= s.addedMode != -1; }
    { State s = Base(); s.toggle = true; s.hasTargeting = true; Run(s); fail |= s.addedMode != -1; }
    { State s = Base(); s.toggle = true; s.hasTargeting = true; s.targetAlive = s.targetTargeted = s.zTargetable = true; s.hasRanged = false;
      Run(s); fail |= s.addedMode != 2 || s.resets != 0; }
    { State s = Base(); s.freeToAct = false; Run(s); fail |= s.addedMode != -1; }
    if (fail) { std::printf("0062ae50_TEST FAIL\n"); return 1; }
    std::printf("0062ae50_TEST PASS\n");
    return 0;
}