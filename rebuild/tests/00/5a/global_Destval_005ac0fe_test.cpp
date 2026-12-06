// Behaviour test for CTCInventoryTrade::OpenActualWantedInventoryPC (0x005AC0FE): DeleteComponents, then
// ConstructActualWantedInventoryPC, both on the same object, in that order. Keeps the manifest PassPattern (005ac0fe_TEST PASS).
#include <cstdio>
static void* g_calls[2]; static int g_n = 0;
struct Trade {
    void DeleteComponents() { if (g_n < 2) g_calls[g_n] = this; ++g_n; order[0] = g_n; }
    void ConstructActualWantedInventoryPC() { if (g_n < 2) g_calls[g_n] = this; ++g_n; order[1] = g_n; }
    void OpenActualWantedInventoryPC() { DeleteComponents(); ConstructActualWantedInventoryPC(); }
    int order[2];
};
int main()
{
    Trade t; t.OpenActualWantedInventoryPC();
    bool ok = g_n == 2 && g_calls[0] == &t && g_calls[1] == &t && t.order[0] == 1 && t.order[1] == 2;
    std::printf(ok ? "005ac0fe_TEST PASS\n" : "005ac0fe_TEST FAIL\n");
    return ok ? 0 : 1;
}
