// behaviour test for 0x004E3F7B: CAreaOfEffectAttackDef::Transfer hands its 4 members to the context, each once, in the order of the class and as its own type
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
class CAreaOfEffectAttackDef { public:
    unsigned char base[0x3c];
    long TrapIndex;
    long ExplosionIndex;
    float ObstructionRadius;
    float ObstructionLifeTime;
    void Transfer(CPersistContext& context);
};
void CAreaOfEffectAttackDef::Transfer(CPersistContext& context)
{
    context.Transfer(TrapIndex);
    context.Transfer(ExplosionIndex);
    context.Transfer(ObstructionRadius);
    context.Transfer(ObstructionLifeTime);
}
static long Offset(const void* object, const void* member) { return (long)((const char*)member - (const char*)object); }

int main()
{
    CAreaOfEffectAttackDef d;
    CPersistContext context; context.calls = 0;
    if (Offset(&d, &d.TrapIndex) != 0x3c || Offset(&d, &d.ExplosionIndex) != 0x40 || Offset(&d, &d.ObstructionRadius) != 0x44 || Offset(&d, &d.ObstructionLifeTime) != 0x48) { std::printf("004e3f7b_TEST FAIL layout\n"); return 1; }
    d.Transfer(context);
    static const long offsets[] = { 0x3c, 0x40, 0x44, 0x48 };
    static const int kinds[] = { 2, 2, 1, 1 };
    if (context.calls != 4) { std::printf("004e3f7b_TEST FAIL calls=%d\n", context.calls); return 1; }
    for (int i = 0; i < 4; ++i)
        if (Offset(&d, context.args[i]) != offsets[i] || context.kinds[i] != kinds[i]) { std::printf("004e3f7b_TEST FAIL member %d\n", i); return 1; }
    std::printf("CCameraManagerSetDef_004e3f7b_TEST PASS\n");
    return 0;
}
