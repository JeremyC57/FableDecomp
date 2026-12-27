// behaviour test for 0x004DEF3D: CHeroSpecialMovementDef::Transfer hands its 4 members to the context, each once, in the order of the class and as its own type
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
class CHeroSpecialMovementDef { public:
    unsigned char base[0x28];
    float TotalTimeToSprintSeconds;
    float MinimumNumberOfSecondsLeftToBeAllowedToSprint;
    float TotalTimeToFullyRestoreSprintBarSeconds;
    float NoSecondsToRunBeforeSprintStarts;
    void Transfer(CPersistContext& context);
};
void CHeroSpecialMovementDef::Transfer(CPersistContext& context)
{
    context.Transfer(TotalTimeToSprintSeconds);
    context.Transfer(MinimumNumberOfSecondsLeftToBeAllowedToSprint);
    context.Transfer(TotalTimeToFullyRestoreSprintBarSeconds);
    context.Transfer(NoSecondsToRunBeforeSprintStarts);
}
static long Offset(const void* object, const void* member) { return (long)((const char*)member - (const char*)object); }

int main()
{
    CHeroSpecialMovementDef d;
    CPersistContext context; context.calls = 0;
    if (Offset(&d, &d.TotalTimeToSprintSeconds) != 0x28 || Offset(&d, &d.MinimumNumberOfSecondsLeftToBeAllowedToSprint) != 0x2c || Offset(&d, &d.TotalTimeToFullyRestoreSprintBarSeconds) != 0x30 || Offset(&d, &d.NoSecondsToRunBeforeSprintStarts) != 0x34) { std::printf("004def3d_TEST FAIL layout\n"); return 1; }
    d.Transfer(context);
    static const long offsets[] = { 0x28, 0x2c, 0x30, 0x34 };
    static const int kinds[] = { 1, 1, 1, 1 };
    if (context.calls != 4) { std::printf("004def3d_TEST FAIL calls=%d\n", context.calls); return 1; }
    for (int i = 0; i < 4; ++i)
        if (Offset(&d, context.args[i]) != offsets[i] || context.kinds[i] != kinds[i]) { std::printf("004def3d_TEST FAIL member %d\n", i); return 1; }
    std::printf("CCarrySlotDef_004def3d_TEST PASS\n");
    return 0;
}
