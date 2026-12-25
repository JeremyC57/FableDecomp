// behaviour test for 0x004DE891: CSummonableCreatureDef::Transfer hands its 2 members to the context, each once, in the order of the class and as its own type
// The class is a model without a class table; the context records what it gets.
// The pass text is the PassPattern of the catalog entry.
#include <cstdio>
class CDefString { public: long TablePos; };
class CPersistContext { public:
    int calls;
    const void* args[8];
    int kinds[8];
    void Note(const void* value, int kind) { if (calls < 8) { args[calls] = value; kinds[calls] = kind; } ++calls; }
    void Transfer(CDefString& value) { Note(&value, 1); }
    void Transfer(float& value) { Note(&value, 2); }
};
class CSummonableCreatureDef { public:
    unsigned char base[0x28];
    float Rank;
    CDefString SummonedBrain;
    void Transfer(CPersistContext& context);
};
void CSummonableCreatureDef::Transfer(CPersistContext& context)
{
    context.Transfer(Rank);
    context.Transfer(SummonedBrain);
}
static long Offset(const void* object, const void* member) { return (long)((const char*)member - (const char*)object); }

int main()
{
    CSummonableCreatureDef d;
    CPersistContext context; context.calls = 0;
    if (Offset(&d, &d.Rank) != 0x28 || Offset(&d, &d.SummonedBrain) != 0x2c) { std::printf("004de891_TEST FAIL layout\n"); return 1; }
    d.Transfer(context);
    static const long offsets[] = { 0x28, 0x2c };
    static const int kinds[] = { 2, 1 };
    if (context.calls != 2) { std::printf("004de891_TEST FAIL calls=%d\n", context.calls); return 1; }
    for (int i = 0; i < 2; ++i)
        if (Offset(&d, context.args[i]) != offsets[i] || context.kinds[i] != kinds[i]) { std::printf("004de891_TEST FAIL member %d\n", i); return 1; }
    std::printf("CGuildMasterDef_004de891_TEST PASS\n");
    return 0;
}
