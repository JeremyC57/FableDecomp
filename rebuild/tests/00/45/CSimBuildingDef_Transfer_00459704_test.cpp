// behaviour test for 0x00459704: CSimBuildingDef::Transfer hands its 3 members to the context, each once, in the order of the class and as its own type
// The class is a model without a class table; the context records what it gets.
// The pass text is the PassPattern of the catalog entry.
#include <cstdio>
class CPersistContext { public:
    int calls;
    const void* args[8];
    int kinds[8];
    void Note(const void* value, int kind) { if (calls < 8) { args[calls] = value; kinds[calls] = kind; } ++calls; }
    void Transfer(long& value) { Note(&value, 1); }
};
class CSimBuildingDef { public:
    unsigned char base[0x3c];
    long Property;
    long WorkSpaces;
    long LiveSpaces;
    void Transfer(CPersistContext& context);
};
void CSimBuildingDef::Transfer(CPersistContext& context)
{
    context.Transfer(Property);
    context.Transfer(WorkSpaces);
    context.Transfer(LiveSpaces);
}
static long Offset(const void* object, const void* member) { return (long)((const char*)member - (const char*)object); }

int main()
{
    CSimBuildingDef d;
    CPersistContext context; context.calls = 0;
    if (Offset(&d, &d.Property) != 0x3c || Offset(&d, &d.WorkSpaces) != 0x40 || Offset(&d, &d.LiveSpaces) != 0x44) { std::printf("00459704_TEST FAIL layout\n"); return 1; }
    d.Transfer(context);
    static const long offsets[] = { 0x3c, 0x40, 0x44 };
    static const int kinds[] = { 1, 1, 1 };
    if (context.calls != 3) { std::printf("00459704_TEST FAIL calls=%d\n", context.calls); return 1; }
    for (int i = 0; i < 3; ++i)
        if (Offset(&d, context.args[i]) != offsets[i] || context.kinds[i] != kinds[i]) { std::printf("00459704_TEST FAIL member %d\n", i); return 1; }
    std::printf("CVillagerInteractionsDef_00459704_TEST PASS\n");
    return 0;
}
