// Behaviour test for NHitLocationCodelets::HLCDragon (0x008F5E00): every hit bumps the boss component's generic counter; only a melee
// strike queries the mode manager (mode 78).
#include <cstdio>
struct Boss { long counter; long GetGenericCounter() const { return counter; } void SetGenericCounter(long c) { counter = c; } };
struct Modes { int queries; unsigned long last; bool IsModeActive(unsigned long m) const { const_cast<Modes*>(this)->queries++; const_cast<Modes*>(this)->last = m; return false; } };
struct Thing { Boss* boss; Modes* modes; };
struct Hit { bool melee; bool IsMeleeStrike() const { return melee; } };
static void HLCDragon(Thing& t, const Hit& h)
{
    Boss* b = t.boss; b->SetGenericCounter(b->GetGenericCounter() + 1);
    if (h.IsMeleeStrike()) { Modes* m = t.modes; m->IsModeActive(78); }
}
int main()
{
    Boss b = { 5 }; Modes m = { 0, 0 }; Thing t = { &b, &m };
    Hit melee = { true }, ranged = { false };
    HLCDragon(t, ranged); bool ok = b.counter == 6 && m.queries == 0;
    HLCDragon(t, melee); ok = ok && b.counter == 7 && m.queries == 1 && m.last == 78;
    std::printf(ok ? "008f5e00_TEST PASS\n" : "008f5e00_TEST FAIL\n");
    return ok ? 0 : 1;
}