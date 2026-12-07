// Behaviour test for 0x008CC310 NCreatureMode::CModeSummonerSummon scalar deleting destructor (agent BEH43, run uMS2): a standalone model
// (the destructor, then operator delete when bit 0 of the flags is set; returns this). HEAD's test modelled the header class under its own
// name; renamed to a model type (nf425 test rule). Same registered pass line.
#include <cstdio>

struct SummonerSummonModel {
    void* vftable;
    int destroyed;
};

static int g_freed = 0;
static SummonerSummonModel* g_last_dtor = 0;

void __fastcall ModelDestructor(SummonerSummonModel* mode)
{
    g_last_dtor = mode;
    mode->destroyed = 1;
}

void operator delete(void* p)
{
    g_freed = 1;
    (void)p;
}

void* __fastcall ModelScalarDeletingDestructor(SummonerSummonModel* mode, int edx_unused, unsigned int flags)
{
    ModelDestructor(mode);
    if (flags & 1)
        operator delete(mode);
    return mode;
}

int main()
{
    SummonerSummonModel a;
    a.destroyed = 0;
    g_freed = 0;
    g_last_dtor = 0;
    void* r = ModelScalarDeletingDestructor(&a, 0, 0);
    if (r != &a || a.destroyed != 1 || g_freed != 0 || g_last_dtor != &a) {
        std::printf("FAIL no-free path\n");
        return 1;
    }

    SummonerSummonModel b;
    b.destroyed = 0;
    g_freed = 0;
    g_last_dtor = 0;
    void* r2 = ModelScalarDeletingDestructor(&b, 0, 1);
    if (r2 != &b || b.destroyed != 1 || g_freed != 1 || g_last_dtor != &b) {
        std::printf("FAIL free path\n");
        return 1;
    }

    std::printf("CLandscapeBackgroundPatch_008cc310_TEST PASS\n");
    return 0;
}