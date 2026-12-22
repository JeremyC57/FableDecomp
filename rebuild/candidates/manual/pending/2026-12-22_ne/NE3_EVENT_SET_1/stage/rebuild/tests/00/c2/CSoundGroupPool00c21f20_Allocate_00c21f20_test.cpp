// Behaviour test for 0x00C21F20: the group comes from slot 1 (Take) of the pool at set +0x318: a free element while any is left, 0 when the pool is empty. The row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include "../src/compiled/00/c2/CSoundGroupPool00c21f20_Allocate_00c21f20.cpp"

static int g_other = 0; static void* g_pool = 0; static void* g_items[2]; static int g_count = 2;
struct CPoolStandIn {
    virtual void Return(void*) { ++g_other; }
    virtual void* Take() { g_pool = this; if (!g_count) return 0; --g_count; return g_items[g_count]; }
};
int main()
{
    int ok = 1;
    CPoolStandIn pool; int a, b; g_items[0] = &a; g_items[1] = &b;
    CSoundEventSet* set = (CSoundEventSet*)std::calloc(1, 0x1000);
    *(void**)((char*)set + 0x318) = *(void**)&pool;
    if (set->AllocateGroup() != (CSoundEventGroup*)&b || set->AllocateGroup() != (CSoundEventGroup*)&a) ok = 0;
    if (set->AllocateGroup() != 0 || set->AllocateGroup() != 0) ok = 0;
    if (g_other != 0 || g_pool != (char*)set + 0x318) ok = 0;
    std::printf(ok ? "00c21f20_TEST PASS\n" : "00c21f20_TEST FAIL\n");
    return ok ? 0 : 1;
}
