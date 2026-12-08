// Behaviour test for 0x00F032C0 CQ_AmbushTradersScript::WatchForHeroDeath: set HeroDead once the hero reports being killed.
#include <cstdio>
#include <cstring>
struct Hero { int killedAt; int* frames; bool MsgIsKilledBy(const char* by) const { return std::strcmp(by, "") == 0 && *frames >= killedAt; } };
struct Game {
    int frames; Hero hero;
    Game(int k) : frames(0) { hero.killedAt = k; hero.frames = &frames; }
    Hero& GetHero() { return hero; }
    void NewScriptFrame() { ++frames; }
};
struct Script {
    Game* G; bool HeroDead; int termAfter, checks;
    Script(Game* g, int t) : G(g), HeroDead(false), termAfter(t), checks(0) {}
    bool IsActiveThreadTerminating() { return ++checks > termAfter; }
    void Run()
    {
        while (!IsActiveThreadTerminating()) {
            if (G->GetHero().MsgIsKilledBy("")) { if (IsActiveThreadTerminating()) return; HeroDead = true; }
            G->NewScriptFrame();
        }
    }
};
int main()
{
    int fail = 0;
    { Game g(2); Script s(&g, 8); s.Run(); fail |= !s.HeroDead; }
    { Game g(50); Script s(&g, 5); s.Run(); fail |= s.HeroDead || g.frames != 5; }
    { Game g(0); Script s(&g, 1); s.Run(); fail |= s.HeroDead; }
    if (fail) { std::printf("00f032c0_TEST FAIL\n"); return 1; }
    std::printf("00f032c0_TEST PASS\n");
    return 0;
}