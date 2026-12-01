// Behaviour test for CTCCombat::ResetBlockPercentageChance (0x00734320): the four member-template instances, Unarmed / LightWeapon /
// HeavyWeapon / ProjectileWeapon, in that order, each on the same `this`. Self-contained model (the row object is not linked); the model's
// classes carry test-only names (no engine header declares them), so the test redefines no shared-header class (name_gate, WH3D).
#include <cstdio>
static int g_order[8]; static int g_n = 0; static const void* g_this[8];
struct UnarmedBlockTag { enum { ID = 1 }; };
struct LightWeaponBlockTag { enum { ID = 2 }; };
struct HeavyWeaponBlockTag { enum { ID = 3 }; };
struct ProjectileWeaponBlockTag { enum { ID = 4 }; };
class CombatModel { public:
    int tag;
    template<class T> void ResetBlockPercentageChance() { g_this[g_n] = this; g_order[g_n++] = T::ID; }
    void ResetBlockPercentageChance()
    {
        ResetBlockPercentageChance<UnarmedBlockTag>();
        ResetBlockPercentageChance<LightWeaponBlockTag>();
        ResetBlockPercentageChance<HeavyWeaponBlockTag>();
        ResetBlockPercentageChance<ProjectileWeaponBlockTag>();
    }
};
int main()
{
    CombatModel c; c.tag = 99;
    c.ResetBlockPercentageChance();
    int ok = (g_n == 4) && g_order[0] == 1 && g_order[1] == 2 && g_order[2] == 3 && g_order[3] == 4;
    for (int i = 0; i < 4; ++i) if (g_this[i] != &c) ok = 0;
    std::printf(ok ? "DESTVAL_OK\n" : "DESTVAL_FAIL\n");
    return ok ? 0 : 1;
}
