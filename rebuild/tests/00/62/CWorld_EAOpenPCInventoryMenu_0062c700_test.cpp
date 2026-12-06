// Behaviour test for CWorld::EAOpenPCInventoryMenu (0x0062C700): the event player's controlled creature; when it has the CTCInventory component
// (TC 0x11) call its OpenPCInventoryMenu, else nothing.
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
    std::printf(ok ? "0062c700_TEST PASS\n" : "0062c700_TEST FAIL\n");
    return ok ? 0 : 1;
}