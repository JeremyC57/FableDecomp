// behaviour test for 0x004E38E4: CThunderBattleDef::Transfer hands its 4 members to the context, each once, in the order of the class and as its own type
// The class is a model without a class table; the context records what it gets.
// The pass text is the PassPattern of the catalog entry.
#include <cstdio>
class CPersistContext { public:
    int calls;
    const void* args[8];
    int kinds[8];
    void Note(const void* value, int kind) { if (calls < 8) { args[calls] = value; kinds[calls] = kind; } ++calls; }
    void Transfer(float& value) { Note(&value, 1); }
    void Transfer(long& value) { Note(&value, 2); }
};
class CThunderBattleDef { public:
    unsigned char base[0x3c];
    long NumGetHitsBeforeStormAttack;
    long NumMissesBeforeStormAttack;
    float LightningDamage;
    long BattleChargeLevel;
    void Transfer(CPersistContext& context);
};
void CThunderBattleDef::Transfer(CPersistContext& context)
{
    context.Transfer(NumGetHitsBeforeStormAttack);
    context.Transfer(NumMissesBeforeStormAttack);
    context.Transfer(LightningDamage);
    context.Transfer(BattleChargeLevel);
}
static long Offset(const void* object, const void* member) { return (long)((const char*)member - (const char*)object); }

int main()
{
    CThunderBattleDef d;
    CPersistContext context; context.calls = 0;
    if (Offset(&d, &d.NumGetHitsBeforeStormAttack) != 0x3c || Offset(&d, &d.NumMissesBeforeStormAttack) != 0x40 || Offset(&d, &d.LightningDamage) != 0x44 || Offset(&d, &d.BattleChargeLevel) != 0x48) { std::printf("004e38e4_TEST FAIL layout\n"); return 1; }
    d.Transfer(context);
    static const long offsets[] = { 0x3c, 0x40, 0x44, 0x48 };
    static const int kinds[] = { 2, 2, 1, 2 };
    if (context.calls != 4) { std::printf("004e38e4_TEST FAIL calls=%d\n", context.calls); return 1; }
    for (int i = 0; i < 4; ++i)
        if (Offset(&d, context.args[i]) != offsets[i] || context.kinds[i] != kinds[i]) { std::printf("004e38e4_TEST FAIL member %d\n", i); return 1; }
    std::printf("CCameraManagerSetDef_004e38e4_TEST PASS\n");
    return 0;
}
