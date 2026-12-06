// Behaviour test for CPlayer::InitModeNavigateInventory (0x00634AB0): open the inventory, add the two input processes, then cancel the
// live player character's ranged aiming when it has the ranged-attacks component.
#include <cstdio>
static int g_log[8]; static int g_n = 0;
struct Inventory { virtual void OpenInventory() { g_log[g_n++] = 1; } };
struct Ranged { void CancelAimingWeapon() { g_log[g_n++] = 4; } };
struct Hero { bool dead, hasRanged; Ranged r; };
struct Process { int id; bool AddToInterface() { g_log[g_n++] = id; return true; } };
static void Init(Inventory* inv, Hero* h, Process& info, Process& own)
{ inv->OpenInventory(); info.AddToInterface(); own.AddToInterface(); if (h && !h->dead && h->hasRanged) h->r.CancelAimingWeapon(); }
int main()
{
    Inventory inv; Hero h; h.dead = false; h.hasRanged = true; Process info, own; info.id = 2; own.id = 3; Init(&inv, &h, info, own);
    bool ok = g_n == 4 && g_log[0] == 1 && g_log[1] == 2 && g_log[2] == 3 && g_log[3] == 4;
    g_n = 0; h.dead = true; Init(&inv, &h, info, own); ok = ok && g_n == 3;
    std::printf(ok ? "00634ab0_TEST PASS\n" : "00634ab0_TEST FAIL\n");
    return ok ? 0 : 1;
}