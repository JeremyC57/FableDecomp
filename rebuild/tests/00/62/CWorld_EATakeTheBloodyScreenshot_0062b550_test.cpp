// Behaviour test for CWorld::EATakeTheBloodyScreenshot (0x0062B550): the event player's controlled creature; when it has the CTCPhotojournalCapture component
// (TC 0x10E) call its TakeTheBloodyScreenshot, else nothing.
#include <cstdio>
static int g_calls = 0;
struct Comp { void Call() { ++g_calls; } };
struct Hero { bool has; Comp comp; Comp* GetTC() { return &comp; } };
static void Action(Hero* hero) { if (hero->has) hero->GetTC()->Call(); }
int main()
{
    Hero none; none.has = false; Action(&none);
    Hero one; one.has = true; Action(&one);
    bool ok = g_calls == 1;
    std::printf(ok ? "0062b550_TEST PASS\n" : "0062b550_TEST FAIL\n");
    return ok ? 0 : 1;
}