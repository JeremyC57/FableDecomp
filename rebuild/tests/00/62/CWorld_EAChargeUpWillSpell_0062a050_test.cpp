// Behaviour test for CWorld::EAChargeUpWillSpell (0x0062A050): the mode is added only when every guard passes.
#include <cstdio>
struct Hero { bool alive, blocking; };
struct Player { bool viewHero; int mode; Hero* hero; int adds; void AddMode(int m) { mode = m; adds++; } };
struct Gui { bool infoOpen, text, cutscene; };
static void EAChargeUpWillSpell(Player& p, const Gui& g)
{
    if (p.viewHero || g.infoOpen) return;
    if (p.mode == 15 || p.mode == 37) return;
    if (g.text || g.cutscene) return;
    if (!p.hero || !p.hero->alive || p.hero->blocking) return;
    if (p.mode != 35) p.AddMode(35);
}
int main()
{
    Hero h = { true, false }; Gui g = { false, false, false };
    Player p = { false, 0, &h, 0 };
    EAChargeUpWillSpell(p, g); bool ok = p.mode == 35 && p.adds == 1;
    EAChargeUpWillSpell(p, g); ok = ok && p.adds == 1;                       // already charging
    Player q = { false, 15, &h, 0 }; EAChargeUpWillSpell(q, g); ok = ok && q.adds == 0;
    Gui t = { false, false, true }; Player r = { false, 0, &h, 0 }; EAChargeUpWillSpell(r, t); ok = ok && r.adds == 0;
    h.blocking = true; Player s = { false, 0, &h, 0 }; EAChargeUpWillSpell(s, g); ok = ok && s.adds == 0;
    std::printf(ok ? "0062a050_TEST PASS\n" : "0062a050_TEST FAIL\n");
    return ok ? 0 : 1;
}