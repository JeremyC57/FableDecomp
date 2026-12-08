// Behaviour test for 0x00F0EE90 CQ_AmbushTradersScript::WatchForHeroProximity: wait until the hero is within the script def's
// AmbushTradersSpyHeroProximity of the spy, then set SpyHeroProximity unless the thread is terminating.
#include <cstdio>
#include <cmath>
struct Thing { float x; };
static bool IsDistanceBetweenThingsUnder(const Thing& a, const Thing& b, float d) { return std::fabs(a.x - b.x) < d; }
struct Def { float AmbushTradersSpyHeroProximity; };
struct Game { int frames; Thing hero; Game() : frames(0) { hero.x = 100.0f; } void NewScriptFrame() { ++frames; hero.x -= 10.0f; } Thing& GetHero() { return hero; } };
struct Script {
    Game* G; const Def* def; bool SpyHeroProximity; int termAfter, checks;
    Script(Game* g, const Def* d, int t) : G(g), def(d), SpyHeroProximity(false), termAfter(t), checks(0) {}
    bool IsActiveThreadTerminating() { return ++checks > termAfter; }
    void Run(Thing spy)
    {
        while (!IsDistanceBetweenThingsUnder(spy, G->GetHero(), def->AmbushTradersSpyHeroProximity)) { G->NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
        if (IsActiveThreadTerminating()) return;
        SpyHeroProximity = true;
    }
};
int main()
{
    int fail = 0;
    Def d = { 15.0f };
    { Game g; Thing spy = { 0.0f }; Script s(&g, &d, 20); s.Run(spy); fail |= !s.SpyHeroProximity || g.frames != 9; }
    { Game g; Thing spy = { 0.0f }; Script s(&g, &d, 3); s.Run(spy); fail |= s.SpyHeroProximity || g.frames != 4; }
    { Game g; Thing spy = { 100.0f }; Script s(&g, &d, 9); s.Run(spy); fail |= !s.SpyHeroProximity || g.frames != 0; }
    if (fail) { std::printf("00f0ee90_TEST FAIL\n"); return 1; }
    std::printf("00f0ee90_TEST PASS\n");
    return 0;
}