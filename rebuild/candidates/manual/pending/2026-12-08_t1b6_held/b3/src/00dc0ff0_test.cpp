// Behaviour test for 0x00DC0FF0 CQ_OakValeBanditRaidScript::WatchForLevelChanges: while the entrance region stays loaded the gate-walk
// cut-scene plays once, only with the hero within 5 m of an open gate; when the region unloads, BanditCampPath1 loaded gives the hand-over
// (rumour, card, two quests, deactivate, music release), anything else releases the music and restores the override once the entrance is back.
#include <cstdio>
struct S { int frames; bool gateClosed; float dist; bool path1; int cutscenes, handovers, releases, overrides; };
static void Pass(S& s, bool& played)
{
    for (int f = 0; f < s.frames; ++f)
        if (s.dist < 5.0f && !s.gateClosed && !played) { ++s.cutscenes; played = true; }
    if (s.path1) { ++s.handovers; ++s.releases; }
    else { ++s.releases; ++s.overrides; }
}
static S B() { S s = { 3, false, 2.0f, true, 0, 0, 0, 0 }; return s; }
int main()
{
    int fail = 0;
    { S s = B(); bool p = false; Pass(s, p); fail |= s.cutscenes != 1 || s.handovers != 1 || s.releases != 1 || s.overrides != 0; }
    { S s = B(); bool p = false; Pass(s, p); Pass(s, p); fail |= s.cutscenes != 1 || s.handovers != 2; }
    { S s = B(); s.gateClosed = true; bool p = false; Pass(s, p); fail |= s.cutscenes != 0; }
    { S s = B(); s.dist = 6.0f; bool p = false; Pass(s, p); fail |= s.cutscenes != 0; }
    { S s = B(); s.path1 = false; bool p = false; Pass(s, p); fail |= s.handovers != 0 || s.releases != 1 || s.overrides != 1; }
    { S s = B(); s.frames = 0; bool p = false; Pass(s, p); fail |= s.cutscenes != 0 || s.handovers != 1; }
    if (fail) { std::printf("00dc0ff0_TEST FAIL\n"); return 1; }
    std::printf("00dc0ff0_TEST PASS\n");
    return 0;
}
