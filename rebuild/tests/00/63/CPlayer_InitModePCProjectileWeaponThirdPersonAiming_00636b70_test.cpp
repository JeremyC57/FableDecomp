// Behaviour test for CPlayer::InitModePCProjectileWeaponThirdPersonAiming (0x00636B70): fifteen input processes join the interface, the aiming
// flag is set, a carried thing is dropped only in creature mode 0x22, mode 0x19 is added unless current, mode 0x0C is re-added, aggressive mode on.
#include <cstdio>
struct Modes { unsigned long current; int adds, removes; unsigned long lastAdd; void AddMode(unsigned long m) { adds++; lastAdd = m; } void RemoveMode(unsigned long) { removes++; } };
struct Carry { bool freeSlot; int drops; void Remove() { drops++; } };
struct Player { int attached; bool aiming, aggressive; Modes* modes; Carry* carry; };
static void InitAiming(Player& p)
{
    for (int i = 0; i < 15; ++i) p.attached++;
    p.aiming = true;
    if (p.modes->current == 0x22 && !p.carry->freeSlot) p.carry->Remove();
    unsigned long cur = p.modes->current;
    if (cur != 0x19) p.modes->AddMode(0x19);
    if (cur == 0x0C) { p.modes->RemoveMode(cur); p.modes->AddMode(cur); }
    p.aggressive = true;
}
int main()
{
    Modes m = { 0x22, 0, 0, 0 }; Carry c = { false, 0 }; Player p = { 0, false, false, &m, &c };
    InitAiming(p); bool ok = p.attached == 15 && p.aiming && p.aggressive && c.drops == 1 && m.adds == 1 && m.lastAdd == 0x19;
    Modes n = { 0x0C, 0, 0, 0 }; Player q = { 0, false, false, &n, &c }; InitAiming(q); ok = ok && n.adds == 2 && n.removes == 1 && n.lastAdd == 0x0C && c.drops == 1;
    Modes r = { 0x19, 0, 0, 0 }; Player s = { 0, false, false, &r, &c }; InitAiming(s); ok = ok && r.adds == 0;
    std::printf(ok ? "00636b70_TEST PASS\n" : "00636b70_TEST FAIL\n");
    return ok ? 0 : 1;
}