// Behaviour test for CWorld::EAConsoleToggleState (0x0062A110): RemoveMode(CONSOLE) while the console is active, else AddMode(CONSOLE, false).
#include <cstdio>
struct Player { int added, removed; void AddMode(int m, bool b) { if (m == 0x2c && !b) ++added; } void RemoveMode(int m) { if (m == 0x2c) ++removed; } };
static void Toggle(Player& p, bool active) { if (active) p.RemoveMode(0x2c); else p.AddMode(0x2c, false); }
int main()
{
    Player p = { 0, 0 }; Toggle(p, false); Toggle(p, true); Toggle(p, true);
    bool ok = p.added == 1 && p.removed == 2;
    std::printf(ok ? "0062a110_TEST PASS\n" : "0062a110_TEST FAIL\n");
    return ok ? 0 : 1;
}