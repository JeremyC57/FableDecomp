// behaviour test for 0x004DEF0F: CTeleporterDef::Transfer hands its 3 members to the context, each once, in the order of the class and as its own type
// The class is a model without a class table; the context records what it gets.
// The pass text is the PassPattern of the catalog entry.
#include <cstdio>
class CPersistContext { public:
    int calls;
    const void* args[8];
    int kinds[8];
    void Note(const void* value, int kind) { if (calls < 8) { args[calls] = value; kinds[calls] = kind; } ++calls; }
    void Transfer(bool& value) { Note(&value, 1); }
    void Transfer(float& value) { Note(&value, 2); }
    void Transfer(long& value) { Note(&value, 3); }
};
class CTeleporterDef { public:
    unsigned char base[0x28];
    float Radius;
    long ActiveEffect;
    bool ActiveByProximity;
    void Transfer(CPersistContext& context);
};
void CTeleporterDef::Transfer(CPersistContext& context)
{
    context.Transfer(Radius);
    context.Transfer(ActiveEffect);
    context.Transfer(ActiveByProximity);
}
static long Offset(const void* object, const void* member) { return (long)((const char*)member - (const char*)object); }

int main()
{
    CTeleporterDef d;
    CPersistContext context; context.calls = 0;
    if (Offset(&d, &d.Radius) != 0x28 || Offset(&d, &d.ActiveEffect) != 0x2c || Offset(&d, &d.ActiveByProximity) != 0x30) { std::printf("004def0f_TEST FAIL layout\n"); return 1; }
    d.Transfer(context);
    static const long offsets[] = { 0x28, 0x2c, 0x30 };
    static const int kinds[] = { 2, 3, 1 };
    if (context.calls != 3) { std::printf("004def0f_TEST FAIL calls=%d\n", context.calls); return 1; }
    for (int i = 0; i < 3; ++i)
        if (Offset(&d, context.args[i]) != offsets[i] || context.kinds[i] != kinds[i]) { std::printf("004def0f_TEST FAIL member %d\n", i); return 1; }
    std::printf("PASS_004def0f\n");
    return 0;
}
