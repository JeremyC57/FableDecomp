// behaviour test for 0x004E3C24: CBalverineBattleDef::Transfer hands its 3 members to the context, each once, in the order of the class and as its own type
// The class is a model without a class table; the context records what it gets.
// The pass text is the PassPattern of the catalog entry.
#include <cstdio>
class CPersistContext { public:
    int calls;
    const void* args[8];
    int kinds[8];
    void Note(const void* value, int kind) { if (calls < 8) { args[calls] = value; kinds[calls] = kind; } ++calls; }
    void Transfer(float& value) { Note(&value, 1); }
};
class CBalverineBattleDef { public:
    unsigned char base[0x3c];
    float SecondsBetweenLunges;
    float LungeAttackDamage;
    float TimeInTrees;
    void Transfer(CPersistContext& context);
};
void CBalverineBattleDef::Transfer(CPersistContext& context)
{
    context.Transfer(SecondsBetweenLunges);
    context.Transfer(LungeAttackDamage);
    context.Transfer(TimeInTrees);
}
static long Offset(const void* object, const void* member) { return (long)((const char*)member - (const char*)object); }

int main()
{
    CBalverineBattleDef d;
    CPersistContext context; context.calls = 0;
    if (Offset(&d, &d.SecondsBetweenLunges) != 0x3c || Offset(&d, &d.LungeAttackDamage) != 0x40 || Offset(&d, &d.TimeInTrees) != 0x44) { std::printf("004e3c24_TEST FAIL layout\n"); return 1; }
    d.Transfer(context);
    static const long offsets[] = { 0x3c, 0x40, 0x44 };
    static const int kinds[] = { 1, 1, 1 };
    if (context.calls != 3) { std::printf("004e3c24_TEST FAIL calls=%d\n", context.calls); return 1; }
    for (int i = 0; i < 3; ++i)
        if (Offset(&d, context.args[i]) != offsets[i] || context.kinds[i] != kinds[i]) { std::printf("004e3c24_TEST FAIL member %d\n", i); return 1; }
    std::printf("CVillagerInteractionsDef_004e3c24_TEST PASS\n");
    return 0;
}
