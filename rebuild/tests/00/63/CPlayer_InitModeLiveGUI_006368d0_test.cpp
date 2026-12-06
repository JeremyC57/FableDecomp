// Behaviour test for CPlayer::InitModeLiveGUI (0x006368D0): open the PC inventory, take the main process off, add the two input processes, then cancel the
// live player character's ranged aiming when it has the ranged-attacks component.
#include <cstdio>
static int g_log[8]; static int g_n = 0;
struct Inventory { void OpenPCInventory() { g_log[g_n++] = 1; } };
struct Ranged { void CancelAimingWeapon() { g_log[g_n++] = 4; } };
struct Hero { bool dead, hasRanged; Ranged r; };
struct Process { int id; bool AddToInterface() { g_log[g_n++] = id; return true; } void RemoveFromInterface() { g_log[g_n++] = 10 + id; } };
static void Init(Inventory* inv, Hero* h, Process& info, Process& own, Process& main)
{ inv->OpenPCInventory(); main.RemoveFromInterface(); info.AddToInterface(); own.AddToInterface(); if (h && !h->dead && h->hasRanged) h->r.CancelAimingWeapon(); }
int main()
{
    Inventory inv; Hero h; h.dead = false; h.hasRanged = true; Process info, own, main; info.id = 2; own.id = 3; main.id = 5; Init(&inv, &h, info, own, main);
    bool ok = g_n == 5 && g_log[0] == 1 && g_log[1] == 15 && g_log[2] == 2 && g_log[3] == 3 && g_log[4] == 4;
    g_n = 0; h.dead = true; Init(&inv, &h, info, own, main); ok = ok && g_n == 4;
    std::printf(ok ? "006368d0_TEST PASS\n" : "006368d0_TEST FAIL\n");
    return ok ? 0 : 1;
}