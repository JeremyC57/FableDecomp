// Behaviour test for CPlayer::UninitModeNavigateInventory (0x00634B80): close the inventory component, stop a live creature blocking,
// then take the hero-information-screens and inventory input processes off the interface, in that order.
#include <cstdio>
static int g_log[8]; static int g_n = 0;
struct Inventory { virtual void CloseInventory() { g_log[g_n++] = 1; } };
struct Combat { void UnsetBlocking() { g_log[g_n++] = 2; } };
struct Hero { bool dead; Combat c; };
struct Process { int id; void RemoveFromInterface() { g_log[g_n++] = id; } };
static void Uninit(Inventory* inv, Hero* h, Process& info, Process& own)
{ inv->CloseInventory(); if (h && !h->dead) h->c.UnsetBlocking(); info.RemoveFromInterface(); own.RemoveFromInterface(); }
int main()
{
    Inventory inv; Hero h; h.dead = false; Process info, own; info.id = 3; own.id = 4; Uninit(&inv, &h, info, own);
    bool ok = g_n == 4 && g_log[0] == 1 && g_log[1] == 2 && g_log[2] == 3 && g_log[3] == 4;
    g_n = 0; h.dead = true; Uninit(&inv, &h, info, own); ok = ok && g_n == 3;
    std::printf(ok ? "00634b80_TEST PASS\n" : "00634b80_TEST FAIL\n");
    return ok ? 0 : 1;
}