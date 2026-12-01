// Behaviour test for CTCCombat::ResetBlockPercentageChance (0x00734320): the four member-template instances, Unarmed / LightWeapon /
// HeavyWeapon / ProjectileWeapon, in that order, each on the same `this`. Self-contained model (the row object is not linked).
#include <cstdio>
static int g_order[8]; static int g_n = 0; static const void* g_this[8];
class CCombatAbilityBlockUnarmedAttackDef { public: enum { ID = 1 }; };
class CCombatAbilityBlockLightWeaponAttackDef { public: enum { ID = 2 }; };
class CCombatAbilityBlockHeavyWeaponAttackDef { public: enum { ID = 3 }; };
class CCombatAbilityBlockProjectileWeaponAttackDef { public: enum { ID = 4 }; };
class CTCCombat { public:
    int tag;
    template<class T> void ResetBlockPercentageChance() { g_this[g_n] = this; g_order[g_n++] = T::ID; }
    void ResetBlockPercentageChance()
    {
        ResetBlockPercentageChance<CCombatAbilityBlockUnarmedAttackDef>();
        ResetBlockPercentageChance<CCombatAbilityBlockLightWeaponAttackDef>();
        ResetBlockPercentageChance<CCombatAbilityBlockHeavyWeaponAttackDef>();
        ResetBlockPercentageChance<CCombatAbilityBlockProjectileWeaponAttackDef>();
    }
};
int main()
{
    CTCCombat c; c.tag = 99;
    c.ResetBlockPercentageChance();
    int ok = (g_n == 4) && g_order[0] == 1 && g_order[1] == 2 && g_order[2] == 3 && g_order[3] == 4;
    for (int i = 0; i < 4; ++i) if (g_this[i] != &c) ok = 0;
    std::printf(ok ? "DESTVAL_OK\n" : "DESTVAL_FAIL\n");
    return ok ? 0 : 1;
}
