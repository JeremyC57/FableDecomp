// Behaviour test for 0x00D2D410: model plus the body verbatim from the row, callees stubbed.
// Checks the full fade (10 alpha steps: 0.1f summed in float passes 1.0 after 0.9; each followed by a 0.05 s pause), the dead-creature exit, the
// immediate-terminate exit, and that the by-value creature is released on every exit.
#include "fable_compiler.h"
#include <stdio.h>
#ifndef _MSC_VER
#define _snprintf snprintf
#endif
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail++; printf("FAIL line %d: %s\n", __LINE__, #c); } } while (0)
static int g_live = 0, g_iatt = 0, g_termAt = 1 << 30, g_sets = 0, g_pauses = 0, g_dieAfter = 1 << 30;
static float g_lastAlpha = -1.0f; static bool g_bad = false;
class CScriptThing { public:
    int Id;
    explicit CScriptThing(int id) : Id(id) { ++g_live; }
    CScriptThing(const CScriptThing& o) : Id(o.Id) { ++g_live; }
    ~CScriptThing() { --g_live; }
    bool IsAlive() const { return g_sets < g_dieAfter; }
};
class CGameScriptInterfaceBase { public:
    void EntitySetAlpha(const CScriptThing& t, float a, bool b) const { if (t.Id != 9 || !b || a < g_lastAlpha) g_bad = true; g_lastAlpha = a; ++g_sets; }
    void Pause(float s) const { if (s != 0.05f) g_bad = true; ++g_pauses; }
};
namespace NScript {
struct CQ_EndGameFocalSitesScript {
    CGameScriptInterfaceBase& Game;
    explicit CQ_EndGameFocalSitesScript(CGameScriptInterfaceBase& g) : Game(g) {}
    bool IsActiveThreadTerminating() { return ++g_iatt >= g_termAt; }
    void FadeCreatureUp(CScriptThing creature);
};
void CQ_EndGameFocalSitesScript::FadeCreatureUp(CScriptThing creature)
{
    for (float alpha = 0.0f; alpha <= 1.0f; alpha += 0.1f) {
        if (!creature.IsAlive()) {
            if (IsActiveThreadTerminating())
                return;
            return;
        }
        if (IsActiveThreadTerminating())
            return;
        Game.EntitySetAlpha(creature, alpha, true);
        Game.Pause(0.05f);
    }
}
}
static CGameScriptInterfaceBase g_game;
static void Run(int termAt, int dieAfter)
{
    g_live = 0; g_iatt = 0; g_sets = 0; g_pauses = 0; g_lastAlpha = -1.0f; g_bad = false; g_termAt = termAt; g_dieAfter = dieAfter;
    NScript::CQ_EndGameFocalSitesScript s(g_game);
    s.FadeCreatureUp(CScriptThing(9));
}
int main()
{
    Run(1 << 30, 1 << 30); CHECK(g_sets == 10 && g_pauses == 10 && g_lastAlpha > 0.89f && g_lastAlpha < 0.91f && g_live == 0 && !g_bad);
    Run(1 << 30, 4);       CHECK(g_sets == 4 && g_pauses == 4 && g_live == 0 && g_iatt == 5);
    Run(1, 1 << 30);       CHECK(g_sets == 0 && g_pauses == 0 && g_live == 0);
    Run(3, 1 << 30);       CHECK(g_sets == 2 && g_live == 0);
    char line[64];
    _snprintf(line, sizeof(line), "00d2d410_TEST %s", g_fail ? "FAIL" : "PASS");
    puts(line);
    return g_fail ? 1 : 0;
}
