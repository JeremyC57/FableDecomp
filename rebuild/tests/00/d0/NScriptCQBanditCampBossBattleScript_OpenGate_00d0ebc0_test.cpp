// Behaviour test for 0x00D0EBC0 CQ_BanditCampBossBattleScript::OpenGate(float, CCharString): pause for the delay, then open the door
// found by the gate's script name.
#include <cstdio>
#include <cstring>
struct Thing { const char* name; };
struct Game {
    float paused; char opened[32]; int order;
    Game() : paused(-1.0f), order(0) { opened[0] = 0; }
    void Pause(float d) { paused = d; order = order * 10 + 1; }
    Thing GetThingWithScriptName(const char* n) { Thing t = { n }; order = order * 10 + 2; return t; }
    void OpenDoor(Thing t) { std::strcpy(opened, t.name); order = order * 10 + 3; }
};
struct Script {
    Game* G;
    void OpenGate(float delay, const char* gate) { G->Pause(delay); G->OpenDoor(G->GetThingWithScriptName(gate)); }
};
int main()
{
    int fail = 0;
    { Game g; Script s = { &g }; s.OpenGate(2.5f, "BanditGate2"); fail |= g.paused != 2.5f || std::strcmp(g.opened, "BanditGate2") != 0 || g.order != 123; }
    { Game g; Script s = { &g }; s.OpenGate(0.0f, "G"); fail |= g.paused != 0.0f || std::strcmp(g.opened, "G") != 0; }
    if (fail) { std::printf("00d0ebc0_TEST FAIL\n"); return 1; }
    std::printf("00d0ebc0_TEST PASS\n");
    return 0;
}