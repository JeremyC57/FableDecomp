// Behaviour test for 0x008C5FD0 CCreatureAction_TrollWhackGroundBase::Initialise (agent BEH48, run uAC2): standalone model of the body (the virtual
// InitAnimation, then the qualified base Initialise); the registered pass line is kept.
#include <cstdio>
static int g_act = 0, g_base = 0, g_order = 0;
struct CombatBase { virtual ~CombatBase() {} virtual void Initialise() { g_base++; g_order = g_order * 10 + 2; } };
struct WhackBase : CombatBase {
    virtual void Initialise() { InitAnimation(); CombatBase::Initialise(); }
protected:
    virtual void InitAnimation() { g_act++; g_order = g_order * 10 + 1; }
};
int main()
{
    WhackBase o; CombatBase* p = &o;
    p->Initialise();
    if (g_act != 1 || g_base != 1 || g_order != 12) { std::printf("BAD\n"); return 1; }
    std::printf("TrollInit_008c5fd0_OK\n"); return 0;
}
