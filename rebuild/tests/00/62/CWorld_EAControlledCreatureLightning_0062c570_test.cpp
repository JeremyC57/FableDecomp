// Behaviour test for CWorld::EAControlledCreatureLightning (0x0062C570): a living hero resets its ranged mode (if it has the component) and the
// player enters lightning mode (40); the guards stop it.
#include <cstdio>
struct Ranged { int resets; void ResetProjectileWeaponMode() { resets++; } };
struct Hero { bool alive; Ranged* ranged; };
struct Player { int mode; Hero* hero; int adds; void AddMode(int m) { mode = m; adds++; } };
struct Gui { bool infoOpen, text, cutscene; };
static void EAControlledCreatureLightning(Player& p, const Gui& g)
{
    if (p.mode == 15 || p.mode == 37 || p.mode == 40) return;
    if (g.infoOpen || g.text || g.cutscene) return;
    if (p.hero && p.hero->alive) {
        if (p.hero->ranged) p.hero->ranged->ResetProjectileWeaponMode();
        p.AddMode(40);
    }
}
int main()
{
    Ranged r = { 0 }; Hero h = { true, &r }, bare = { true, 0 }; Gui g = { false, false, false };
    Player p = { 0, &h, 0 }; EAControlledCreatureLightning(p, g); bool ok = p.mode == 40 && r.resets == 1;
    EAControlledCreatureLightning(p, g); ok = ok && p.adds == 1 && r.resets == 1;
    Player q = { 0, &bare, 0 }; EAControlledCreatureLightning(q, g); ok = ok && q.adds == 1;
    Gui t = { true, false, false }; Player s = { 0, &h, 0 }; EAControlledCreatureLightning(s, t); ok = ok && s.adds == 0;
    std::printf(ok ? "0062c570_TEST PASS\n" : "0062c570_TEST FAIL\n");
    return ok ? 0 : 1;
}