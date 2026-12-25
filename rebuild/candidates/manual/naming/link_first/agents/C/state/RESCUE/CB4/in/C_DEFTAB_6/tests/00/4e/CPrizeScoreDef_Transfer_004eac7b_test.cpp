// behaviour test for 0x004EAC7B: CPrizeScoreDef::Transfer hands Score (+0x28, float) and then Mult (+0x2c, long) to the context
// The class is a model that is never constructed (no class table); the context records what it gets.
// The pass text is the PassPattern of the catalog entry.
#include <cstdio>

class CPersistContext { public:
    int calls;
    const void* args[4];
    int kinds[4];
    void Note(const void* value, int kind) { if (calls < 4) { args[calls] = value; kinds[calls] = kind; } ++calls; }
    void Transfer(float& value) { Note(&value, 1); }
    void Transfer(int& value) { Note(&value, 2); }
};
class CPrizeScoreDef { public:
    unsigned char base[0x28];
    float Score;
    int   Mult;
    void Transfer(CPersistContext& context);
};
void CPrizeScoreDef::Transfer(CPersistContext& context)
{
    context.Transfer(Score);
    context.Transfer(Mult);
}

int main()
{
    CPrizeScoreDef d;
    CPersistContext context; context.calls = 0;
    d.Transfer(context);
    const unsigned char* base = (const unsigned char*)&d;
    if (context.calls == 2 && context.args[0] == (const void*)(base + 0x28) && context.kinds[0] == 1
        && context.args[1] == (const void*)(base + 0x2c) && context.kinds[1] == 2) {
        std::printf("CGuildMasterDef_004eac7b_TEST PASS\n");
        return 0;
    }
    std::printf("004eac7b_TEST FAIL calls=%d\n", context.calls);
    return 1;
}
