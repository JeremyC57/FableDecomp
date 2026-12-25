// behaviour test for 0x004DD9DD: CSmokeGeneratorDef::Transfer hands its 2 members to the context, each once, in the order of the class and as its own type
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
class CSmokeGeneratorDef { public:
    unsigned char base[0x28];
    float GenerationDistance;
    long ParticleEmitter;
    void Transfer(CPersistContext& context);
};
void CSmokeGeneratorDef::Transfer(CPersistContext& context)
{
    context.Transfer(GenerationDistance);
    context.Transfer(ParticleEmitter);
}
static long Offset(const void* object, const void* member) { return (long)((const char*)member - (const char*)object); }

int main()
{
    CSmokeGeneratorDef d;
    CPersistContext context; context.calls = 0;
    if (Offset(&d, &d.GenerationDistance) != 0x28 || Offset(&d, &d.ParticleEmitter) != 0x2c) { std::printf("004dd9dd_TEST FAIL layout\n"); return 1; }
    d.Transfer(context);
    static const long offsets[] = { 0x28, 0x2c };
    static const int kinds[] = { 1, 2 };
    if (context.calls != 2) { std::printf("004dd9dd_TEST FAIL calls=%d\n", context.calls); return 1; }
    for (int i = 0; i < 2; ++i)
        if (Offset(&d, context.args[i]) != offsets[i] || context.kinds[i] != kinds[i]) { std::printf("004dd9dd_TEST FAIL member %d\n", i); return 1; }
    std::printf("CGuildMasterDef_004dd9dd_TEST PASS\n");
    return 0;
}
