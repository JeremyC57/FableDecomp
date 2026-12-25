// behaviour test for 0x004DE916: CInterestingToVillagersDef::Transfer hands its one member to the context, each once, in the order of the class and as its own type
// The class is a model without a class table; the context records what it gets.
#include <cstdio>
class CPersistContext { public:
    int calls;
    const void* args[8];
    int kinds[8];
    void Note(const void* value, int kind) { if (calls < 8) { args[calls] = value; kinds[calls] = kind; } ++calls; }
    void Transfer(float& value) { Note(&value, 1); }
};
class CInterestingToVillagersDef { public:
    unsigned char base[0x28];
    float Interest;
    void Transfer(CPersistContext& context);
};
void CInterestingToVillagersDef::Transfer(CPersistContext& context)
{
    context.Transfer(Interest);
}
static long Offset(const void* object, const void* member) { return (long)((const char*)member - (const char*)object); }

int main()
{
    CInterestingToVillagersDef d;
    CPersistContext context; context.calls = 0;
    if (Offset(&d, &d.Interest) != 0x28) { std::printf("004de916_TEST FAIL layout\n"); return 1; }
    d.Transfer(context);
    static const long offsets[] = { 0x28 };
    static const int kinds[] = { 1 };
    if (context.calls != 1) { std::printf("004de916_TEST FAIL calls=%d\n", context.calls); return 1; }
    for (int i = 0; i < 1; ++i)
        if (Offset(&d, context.args[i]) != offsets[i] || context.kinds[i] != kinds[i]) { std::printf("004de916_TEST FAIL member %d\n", i); return 1; }
    std::printf("004de916_TEST PASS\n");
    return 0;
}
