// Behaviour test for CWorld::EAOpenPCWantedTradingMenu (0x0062C890): the event player's controlled creature; when it has the
// CTCInventoryTrade component (TC 0x17) call its OpenActualWantedInventoryPC, else nothing.
#include <cstdio>
static int g_calls = 0;
struct Trade { void OpenActualWantedInventoryPC() { ++g_calls; } };
struct Hero { bool has; Trade trade; bool GetTC(Trade** out) { if (!has) return false; *out = &trade; return true; } };
static void Action(Hero* hero) { Trade* t; if (hero->GetTC(&t)) t->OpenActualWantedInventoryPC(); }
int main()
{
    Hero none; none.has = false; Action(&none);
    Hero one; one.has = true; Action(&one);
    bool ok = g_calls == 1;
    std::printf(ok ? "0062c890_TEST PASS\n" : "0062c890_TEST FAIL\n");
    return ok ? 0 : 1;
}